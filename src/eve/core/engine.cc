#include <exception>
#include <optional>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include "GLFW/glfw3.h"
#include "core/engine.hh"

#include "VkBootstrap.h"
#include "utils/logger.hh"
#include "vulkan/vulkan.hpp"

namespace eve {
constexpr bool bUseValidationLayers = true;

void Engine::init() {
  glfwInitHint(GLFW_WAYLAND_LIBDECOR, GLFW_WAYLAND_DISABLE_LIBDECOR);
  glfwInit();

  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  window = glfwCreateWindow(window_extent.width, window_extent.height,
                            "Vulkan Engine", nullptr, nullptr);

  init_vulkan();
  init_swapchain();
  init_commands();
}

void Engine::init_vulkan() {
  try {
    LOG_DEBUG_MSG("Initializing Vulkan");
    vkb::InstanceBuilder builder;
    auto build_result = builder.set_app_name("Vulkan Application")
                            .set_engine_name("Vulkan Engine")
                            .request_validation_layers(bUseValidationLayers)
                            .use_default_debug_messenger()
                            .require_api_version(1, 4, 0)
                            .build();

    auto vkb_instance = build_result.value();
    auto vkb_debug = vkb_instance.debug_messenger;

    instance.emplace(context, vkb_instance.instance);

    dbg_messenger.emplace(*instance, vkb_debug);

    VkSurfaceKHR c_surface{};
    auto glfw_result =
        glfwCreateWindowSurface(vkb_instance, window, nullptr, &c_surface);

    surface.emplace(*instance, c_surface);

    vk::PhysicalDeviceVulkan13Features features13{};
    features13.setSynchronization2(true);
    features13.setDynamicRendering(true);

    vk::PhysicalDeviceVulkan12Features features12{};
    features12.setDescriptorIndexing(true);
    features12.setBufferDeviceAddress(true);

    auto c_features13 =
        implicit_cast<VkPhysicalDeviceVulkan13Features>(features13);
    auto c_features12 =
        implicit_cast<VkPhysicalDeviceVulkan12Features>(features12);

    vkb::PhysicalDeviceSelector selector{vkb_instance};
    vkb::PhysicalDevice phys_dev = selector.set_minimum_version(1, 4)
                                       .set_required_features_13(c_features13)
                                       .set_required_features_12(c_features12)
                                       .set_surface(c_surface)
                                       .select()
                                       .value();

    vkb::DeviceBuilder dev_builder{phys_dev};
    vkb::Device vkb_dev = dev_builder.build().value();

    phys_device.emplace(*instance, vkb_dev.physical_device);
    device.emplace(*phys_device, vkb_dev.device);

    graphics_queue.emplace(*device,
                           vkb_dev.get_queue(vkb::QueueType::graphics).value());
    graphics_queue_family =
        vkb_dev.get_queue_index(vkb::QueueType::graphics).value();

    LOG_DEBUG_MSG("Vulkan Initialized successfully");

    LOG_DEBUG_MSG("Creating VMA allocator");

    VmaAllocatorCreateInfo vma_info{
        .flags = VMA_ALLOCATOR_CREATE_BUFFER_DEVICE_ADDRESS_BIT,
        .physicalDevice = vkb_dev.physical_device,
        .device = vkb_dev.device,
        .instance = vkb_instance,
    };

    vmaCreateAllocator(&vma_info, &vma);
    LOG_DEBUG_MSG("VMA allocator created");

  } catch (vk::SystemError &err) {
    LOG_ERROR_MSG("vk::SystemError {}: {}", err.code().value(), err.what());
    std::exit(-1);
  } catch (std::exception &ex) {
    LOG_ERROR_MSG("std::exception: {}", ex.what());
    std::exit(-1);
  } catch (...) {
    LOG_ERROR_MSG("unknown error");
    std::exit(-1);
  }
}

void Engine::create_swapchain(u32 width, u32 height) {
  try {
    vkb::SwapchainBuilder builder{**phys_device, **device, **surface};
    swapchain_fmt.emplace(vk::Format::eB8G8R8A8Unorm);

    auto build_result =
        builder
            .set_desired_format(implicit_cast<VkSurfaceFormatKHR>(
                vk::SurfaceFormatKHR{*swapchain_fmt}))
            .set_desired_present_mode(VK_PRESENT_MODE_FIFO_KHR)
            .set_desired_min_image_count(2)
            .set_desired_extent(width, height)
            .add_image_usage_flags(VK_IMAGE_USAGE_TRANSFER_DST_BIT)
            .build();

    auto vkb_swapchain = build_result.value();

    swapchain_extent = vk::Extent2D{vkb_swapchain.extent};
    swapchain.emplace(*device, vkb_swapchain.swapchain);

    auto c_images = vkb_swapchain.get_images().value();
    swapchain_images.clear();
    swapchain_images.reserve(c_images.size());

    for (auto img : c_images)
      swapchain_images.emplace_back(*device, img);

    auto c_views = vkb_swapchain.get_image_views().value();
    swapchain_image_views.clear();
    swapchain_image_views.reserve(c_views.size());

    for (auto view : c_views)
      swapchain_image_views.emplace_back(*device, view);

  } catch (vk::SystemError &err) {
    LOG_ERROR_MSG("vk::SystemError {}: {}", err.code().value(), err.what());
    std::exit(-1);
  } catch (std::exception &ex) {
    LOG_ERROR_MSG("std::exception: {}", ex.what());
    std::exit(-1);
  } catch (...) {
    LOG_ERROR_MSG("unknown error");
    std::exit(-1);
  }
}

void Engine::init_swapchain() {
  create_swapchain(window_extent.width, window_extent.height);
  vk::Extent3D draw_img_extent{window_extent.width, window_extent.width, 1};

  draw_img.img_fmt = vk::Format::eR16G16B16A16Sfloat;
  draw_img.img_extent = draw_img_extent;

  vk::ImageUsageFlags draw_img_use_flags =
      vk::ImageUsageFlagBits::eTransferSrc |
      vk::ImageUsageFlagBits::eTransferDst | vk::ImageUsageFlagBits::eStorage |
      vk::ImageUsageFlagBits::eColorAttachment;

  vk::ImageCreateInfo rimg_info{};
  rimg_info.setImageType(vk::ImageType::e2D);
  rimg_info.setFormat(draw_img.img_fmt);
  rimg_info.setExtent(draw_img_extent);
  rimg_info.setMipLevels(1);
  rimg_info.setArrayLayers(1);
  rimg_info.setSamples(vk::SampleCountFlagBits::e1);
  rimg_info.setTiling(vk::ImageTiling::eOptimal);
  rimg_info.setUsage(draw_img_use_flags);

  VmaAllocationCreateInfo rimg_allocinfo = {};
  rimg_allocinfo.usage = VMA_MEMORY_USAGE_GPU_ONLY;
  rimg_allocinfo.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;

  auto c_img_info = implicit_cast<VkImageCreateInfo>(rimg_info);
  VkImage c_image;

  vmaCreateImage(vma, &c_img_info, &rimg_allocinfo, &c_image,
                 &draw_img.allocation, nullptr);
  draw_img.img.emplace(*device, c_image);

  vk::ImageViewCreateInfo rview_info{};
  rview_info.setViewType(vk::ImageViewType::e2D);
  rview_info.setImage(*draw_img.img);
  rview_info.setFormat(draw_img.img_fmt);

  vk::ImageSubresourceRange subresource_range{};
  subresource_range.setAspectMask(vk::ImageAspectFlagBits::eColor);
  subresource_range.setBaseMipLevel(0);
  subresource_range.setLevelCount(1);
  subresource_range.setBaseArrayLayer(0);
  subresource_range.setLayerCount(1);
  rview_info.setSubresourceRange(subresource_range);

  draw_img.img_view.emplace(device->createImageView(rview_info));
}
}; // namespace eve

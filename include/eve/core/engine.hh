#pragma once

#include <glm/vec4.hpp>
#include <optional>
#include <vector>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan_core.h>
#include <vulkan/vulkan_raii.hpp>

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include "GLFW/glfw3.h"

#include "common/types.hh"
#include "vulkan/vulkan.hpp"

namespace eve {
constexpr i32 kFrameOverlap = 2;

struct FrameData {
  std::optional<vk::raii::CommandPool> cmd_pool;
  std::optional<vk::raii::CommandBuffer> cmd_buf;
  std::optional<vk::raii::Semaphore> swapchain_semaphore;
  std::optional<vk::raii::Semaphore> render_semaphore;
  std::optional<vk::raii::Fence> render_fence;
  VmaAllocation allocation;
}; // struct FrameData

struct AllocatedImage {
  std::optional<vk::raii::Image> img;
  std::optional<vk::raii::ImageView> img_view;
  vk::Extent3D img_extent;
  vk::Format img_fmt;
  VmaAllocation allocation;
}; // struct AllocatedImage

struct ComputePushConstants {
  glm::vec4 data1;
  glm::vec4 data2;
  glm::vec4 data3;
  glm::vec4 data4;
}; // ComputePushConstants

struct Engine {
  u64 frame_count = 0U;
  vk::Extent2D window_extent{};

  void init();
  void cleanup();
  void run();

  FrameData &get_current_frame() {
    return frames[frame_number % kFrameOverlap];
  }

  Engine(u32 width, u32 height) : window_extent(width, height) {}
  ~Engine() {
    vmaDestroyImage(vma, **draw_img.img, draw_img.allocation);
    vmaDestroyAllocator(vma);
    glfwDestroyWindow(window);
    glfwTerminate();
  }

private:
  GLFWwindow *window;

  vk::ApplicationInfo app_info;
  vk::raii::Context context;
  std::optional<vk::raii::Instance> instance;
  std::optional<vk::raii::DebugUtilsMessengerEXT> dbg_messenger;
  std::optional<vk::raii::PhysicalDevice> phys_device;
  std::optional<vk::raii::Device> device;
  std::optional<vk::raii::SurfaceKHR> surface;
  std::optional<vk::raii::SwapchainKHR> swapchain;
  std::optional<vk::Format> swapchain_fmt;
  std::vector<vk::raii::Image> swapchain_images;
  std::vector<vk::raii::ImageView> swapchain_image_views;
  vk::Extent2D swapchain_extent;

  AllocatedImage draw_img;
  vk::Extent2D draw_extent;

  std::optional<vk::raii::Queue> graphics_queue;
  u32 graphics_queue_family;

  u32 frame_number;
  std::array<FrameData, kFrameOverlap> frames;

  VmaAllocator vma;

  std::optional<vk::raii::DescriptorSet> draw_img_descriptors;
  std::optional<vk::raii::DescriptorSetLayout> draw_img_desc_set_layout;

  std::optional<vk::raii::Pipeline> pipeline;
  std::optional<vk::raii::PipelineLayout> pipeline_layout;

  // imgui
  std::optional<vk::raii::Fence> imm_fence;
  std::optional<vk::raii::CommandBuffer> imm_cmd_buf;
  std::optional<vk::raii::CommandPool> imm_cmd_pool;
  std::optional<vk::raii::DescriptorPool> imgui_pool;

  void init_vulkan();
  void init_swapchain();
  void init_commands();
  void init_sync_structures();
  void init_descriptors();
  void init_pipelines();
  void init_imgui();
  void init_background_pipelines();
  void create_swapchain(u32 width, u32 height);
  void rebuild_swapchain();
  void draw_background(vk::raii::CommandBuffer &cmd);
  void destroy_swapchain();

  void imm_submit(std::function<void(vk::raii::CommandBuffer)> &&func);
  void draw_imgui(vk::raii::CommandBuffer cmd,
                  vk::raii::ImageView target_img_view);
}; // struct Engine
}; // namespace eve

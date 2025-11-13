#pragma once

#include "common/types.hh"
#include "vulkan/vulkan.hpp"
#include <vulkan/vulkan_raii.hpp>

namespace eve {

namespace vkinit {
vk::CommandPoolCreateInfo
command_pool_create_info(u32 queue_family_index,
                         vk::CommandPoolCreateFlags flags);

vk::CommandBufferAllocateInfo
command_buffer_allocate_info(vk::raii::CommandPool &pool, u32 count = 1);

vk::CommandBufferBeginInfo
command_buffer_begin_info(vk::CommandBufferUsageFlags flags);
vk::CommandBufferSubmitInfo
command_buffer_submit_info(vk::raii::CommandBuffer &cmd);
} // namespace vkinit
} // namespace eve

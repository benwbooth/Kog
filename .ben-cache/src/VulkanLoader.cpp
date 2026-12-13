#include "ben_common.hpp"

bool VulkanLoader__is_ready(const VulkanLoader& self) {
  BEN_TRACE_FN("VulkanLoader__is_ready", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2568);
  BEN_TRACE_LINE(2569);
  return self.ready;
}

ben::String VulkanLoader__query_gpu_name(const VulkanLoader& self) {
  BEN_TRACE_FN("VulkanLoader__query_gpu_name", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2571);
  BEN_TRACE_LINE(2572);
  return vulkan__gpu_device_name();
}


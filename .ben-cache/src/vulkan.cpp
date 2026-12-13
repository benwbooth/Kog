#include "ben_common.hpp"

int64_t vulkan__r64(int64_t p, int64_t idx) {
  BEN_TRACE_FN("vulkan__r64", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 7);
  BEN_TRACE_LINE(8);
  return ben::ffi_read_i64(p, (idx * static_cast<int64_t>(8LL)));
}

void vulkan__w64(int64_t p, int64_t idx, int64_t v) {
  BEN_TRACE_FN("vulkan__w64", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 11);
  BEN_TRACE_LINE(12);
  {
    ben::ffi_write_i64(p, (idx * static_cast<int64_t>(8LL)), v);
  }
}

int64_t vulkan__vk_state() {
  BEN_TRACE_FN("vulkan__vk_state", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 28);
  BEN_TRACE_LINE(29);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(30);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(4LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(160LL) * static_cast<int64_t>(8LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(160LL) * static_cast<int64_t>(8LL)));
      vulkan__w64(p, static_cast<int64_t>(44LL), static_cast<int64_t>(1LL));
      vulkan__w64(p, static_cast<int64_t>(45LL), static_cast<int64_t>(1LL));
      vulkan__w64(p, static_cast<int64_t>(137LL), static_cast<int64_t>(1LL));
      vulkan__w64(p, static_cast<int64_t>(138LL), static_cast<int64_t>(1LL));
      vulkan__w64(p, static_cast<int64_t>(49LL), ben::ffi_alloc(static_cast<int64_t>(1024LL)));
      vulkan__w64(p, static_cast<int64_t>(50LL), ben::ffi_alloc(static_cast<int64_t>(256LL)));
      ben::ffi_memset(vulkan__r64(p, static_cast<int64_t>(50LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(256LL));
      vulkan__w64(p, static_cast<int64_t>(51LL), ben::ffi_alloc((static_cast<int64_t>(64LL) * static_cast<int64_t>(32LL))));
      ben::ffi_memset(vulkan__r64(p, static_cast<int64_t>(51LL)), static_cast<int64_t>(0LL), (static_cast<int64_t>(64LL) * static_cast<int64_t>(32LL)));
      vulkan__w64(p, static_cast<int64_t>(56LL), ben::ffi_alloc((static_cast<int64_t>(32LL) * static_cast<int64_t>(40LL))));
      ben::ffi_memset(vulkan__r64(p, static_cast<int64_t>(56LL)), static_cast<int64_t>(0LL), (static_cast<int64_t>(32LL) * static_cast<int64_t>(40LL)));
      vulkan__w64(p, static_cast<int64_t>(57LL), static_cast<int64_t>(0LL));
      auto mu = ben::ffi_alloc(static_cast<int64_t>(64LL));
      ben::ffi_memset(mu, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
      vulkan__w64(p, static_cast<int64_t>(53LL), mu);
      auto libc = ben::ffi_dlopen(ben::String("libc.so.6"));
      if ((libc == static_cast<int64_t>(0LL))) {
        libc = ben::ffi_dlopen(ben::String(""));
      }
      if ((libc != static_cast<int64_t>(0LL))) {
        vulkan__w64(p, static_cast<int64_t>(54LL), ben::ffi_dlsym(libc, ben::String("pthread_mutex_lock")));
        vulkan__w64(p, static_cast<int64_t>(55LL), ben::ffi_dlsym(libc, ben::String("pthread_mutex_unlock")));
      }
      ben::ffi_global_set(static_cast<int64_t>(4LL), p);
    }
  }
  BEN_TRACE_LINE(57);
  return p;
}

void vulkan__vk_lock(int64_t st) {
  BEN_TRACE_FN("vulkan__vk_lock", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 59);
  BEN_TRACE_LINE(60);
  {
    auto fn_l = vulkan__r64(st, static_cast<int64_t>(54LL));
    if ((fn_l != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call1(fn_l, vulkan__r64(st, static_cast<int64_t>(53LL))));
    }
  }
}

void vulkan__vk_unlock(int64_t st) {
  BEN_TRACE_FN("vulkan__vk_unlock", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 65);
  BEN_TRACE_LINE(66);
  {
    auto fn_u = vulkan__r64(st, static_cast<int64_t>(55LL));
    if ((fn_u != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call1(fn_u, vulkan__r64(st, static_cast<int64_t>(53LL))));
    }
  }
}

int64_t vulkan__vk_find_mem_type(int64_t st, int64_t bits, int64_t flags) {
  BEN_TRACE_FN("vulkan__vk_find_mem_type", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 71);
  BEN_TRACE_LINE(72);
  auto mp = vulkan__r64(st, static_cast<int64_t>(49LL));
  BEN_TRACE_LINE(73);
  int64_t res = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(74);
  {
    auto cnt = ben::ffi_read_u32(mp, static_cast<int64_t>(0LL));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < cnt)) {
      auto bit_ok = true;
      auto b = bits;
      int64_t k = static_cast<int64_t>(0LL);
      while ((k < i)) {
        b = (b / static_cast<int64_t>(2LL));
        k += static_cast<int64_t>(1LL);
      }
      if (((b % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL))) {
        bit_ok = false;
      }
      if (bit_ok) {
        auto pf = ben::ffi_read_u32(mp, (static_cast<int64_t>(4LL) + (i * static_cast<int64_t>(8LL))));
        auto ok = true;
        if ((((flags % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)) && ((pf % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL)))) {
          ok = false;
        }
        if (((((flags / static_cast<int64_t>(2LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)) && (((pf / static_cast<int64_t>(2LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL)))) {
          ok = false;
        }
        if (((((flags / static_cast<int64_t>(4LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)) && (((pf / static_cast<int64_t>(4LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL)))) {
          ok = false;
        }
        if (((((flags / static_cast<int64_t>(8LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)) && (((pf / static_cast<int64_t>(8LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL)))) {
          ok = false;
        }
        if (ok) {
          res = i;
          break;
        }
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(103);
  return res;
}

int64_t vulkan__vk_find_readback_mem(int64_t st, int64_t bits) {
  BEN_TRACE_FN("vulkan__vk_find_readback_mem", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 105);
  BEN_TRACE_LINE(107);
  auto mp = vulkan__r64(st, static_cast<int64_t>(49LL));
  BEN_TRACE_LINE(108);
  int64_t found = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(109);
  {
    auto cnt = ben::ffi_read_u32(mp, static_cast<int64_t>(0LL));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < cnt)) {
      auto b = bits;
      int64_t k = static_cast<int64_t>(0LL);
      while ((k < i)) {
        b = (b / static_cast<int64_t>(2LL));
        k += static_cast<int64_t>(1LL);
      }
      if (((b % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL))) {
        auto pf = ben::ffi_read_u32(mp, (static_cast<int64_t>(4LL) + (i * static_cast<int64_t>(8LL))));
        if ((((((pf / static_cast<int64_t>(2LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)) && (((pf / static_cast<int64_t>(4LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL))) && (((pf / static_cast<int64_t>(8LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL)))) {
          found = i;
          break;
        }
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(124);
  if ((found >= static_cast<int64_t>(0LL))) {
    return found;
  }
  BEN_TRACE_LINE(126);
  return vulkan__vk_find_mem_type(st, bits, static_cast<int64_t>(6LL));
}

int64_t vulkan__vk_create_shader_mod(int64_t st, int64_t code_ptr, int64_t code_bytes) {
  BEN_TRACE_FN("vulkan__vk_create_shader_mod", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 128);
  BEN_TRACE_LINE(129);
  int64_t sm = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(130);
  {
    auto ci = ben::ffi_alloc(static_cast<int64_t>(40LL));
    ben::ffi_memset(ci, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
    ben::ffi_write_i32(ci, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
    ben::ffi_write_i64(ci, static_cast<int64_t>(24LL), code_bytes);
    ben::ffi_write_i64(ci, static_cast<int64_t>(32LL), code_ptr);
    auto out = ben::ffi_alloc(static_cast<int64_t>(8LL));
    ben::ffi_write_i64(out, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto rc = ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(85LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), ci, static_cast<int64_t>(0LL), out);
    if ((rc == static_cast<int64_t>(0LL))) {
      sm = ben::ffi_read_i64(out, static_cast<int64_t>(0LL));
    }
    ben::ffi_free(out);
    ben::ffi_free(ci);
  }
  BEN_TRACE_LINE(143);
  return sm;
}

bool vulkan__vk_create_buf_mem(int64_t st, int64_t bytes, int64_t usage, int64_t mem_flags, bool readback, int64_t out_buf_slot, int64_t out_mem_slot, int64_t out_map_slot) {
  BEN_TRACE_FN("vulkan__vk_create_buf_mem", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 145);
  BEN_TRACE_LINE(146);
  auto ok = false;
  BEN_TRACE_LINE(147);
  {
    auto bci = ben::ffi_alloc(static_cast<int64_t>(56LL));
    ben::ffi_memset(bci, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
    ben::ffi_write_i32(bci, static_cast<int64_t>(0LL), static_cast<int64_t>(12LL));
    ben::ffi_write_i64(bci, static_cast<int64_t>(24LL), bytes);
    ben::ffi_write_i32(bci, static_cast<int64_t>(32LL), usage);
    auto obuf = ben::ffi_alloc(static_cast<int64_t>(8LL));
    ben::ffi_write_i64(obuf, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(63LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), bci, static_cast<int64_t>(0LL), obuf) == static_cast<int64_t>(0LL))) {
      auto buf = ben::ffi_read_i64(obuf, static_cast<int64_t>(0LL));
      auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(65LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), buf, req));
      auto rsz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
      auto rbits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
      ben::ffi_free(req);
      auto mtype = vulkan__vk_find_mem_type(st, rbits, mem_flags);
      if (readback) {
        mtype = vulkan__vk_find_readback_mem(st, rbits);
      }
      auto mai = ben::ffi_alloc(static_cast<int64_t>(32LL));
      ben::ffi_memset(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
      ben::ffi_write_i32(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
      ben::ffi_write_i64(mai, static_cast<int64_t>(16LL), rsz);
      ben::ffi_write_i32(mai, static_cast<int64_t>(24LL), mtype);
      auto omem = ben::ffi_alloc(static_cast<int64_t>(8LL));
      ben::ffi_write_i64(omem, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), mai, static_cast<int64_t>(0LL), omem) == static_cast<int64_t>(0LL))) {
        auto mem = ben::ffi_read_i64(omem, static_cast<int64_t>(0LL));
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(66LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), buf, mem, static_cast<int64_t>(0LL)));
        vulkan__w64(st, out_buf_slot, buf);
        vulkan__w64(st, out_mem_slot, mem);
        if ((out_map_slot > static_cast<int64_t>(0LL))) {
          auto omap = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(omap, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
          (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(62LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), mem, static_cast<int64_t>(0LL), rsz, static_cast<int64_t>(0LL), omap));
          vulkan__w64(st, out_map_slot, ben::ffi_read_i64(omap, static_cast<int64_t>(0LL)));
          ben::ffi_free(omap);
        }
        ok = true;
      }
      ben::ffi_free(omem);
      ben::ffi_free(mai);
    }
    ben::ffi_free(obuf);
    ben::ffi_free(bci);
  }
  BEN_TRACE_LINE(188);
  return ok;
}

bool vulkan__vk_ensure_ready_locked(int64_t st) {
  BEN_TRACE_FN("vulkan__vk_ensure_ready_locked", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 190);
  BEN_TRACE_LINE(191);
  if ((vulkan__r64(st, static_cast<int64_t>(0LL)) != static_cast<int64_t>(0LL))) {
    return (vulkan__r64(st, static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(193);
  vulkan__w64(st, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(194);
  auto ok = false;
  BEN_TRACE_LINE(195);
  {
    auto lib = ben::ffi_dlopen(ben::String("libvulkan.so.1"));
    if ((lib == static_cast<int64_t>(0LL))) {
      lib = ben::ffi_dlopen(ben::String("libvulkan.1.dylib"));
    }
    if ((lib == static_cast<int64_t>(0LL))) {
      lib = ben::ffi_dlopen(ben::String("libMoltenVK.dylib"));
    }
    if ((lib == static_cast<int64_t>(0LL))) {
      lib = ben::ffi_dlopen(ben::String("/opt/homebrew/lib/libvulkan.1.dylib"));
    }
    if ((lib == static_cast<int64_t>(0LL))) {
      lib = ben::ffi_dlopen(ben::String("/usr/local/lib/libvulkan.1.dylib"));
    }
    if ((lib != static_cast<int64_t>(0LL))) {
      auto fn_ci = ben::ffi_dlsym(lib, ben::String("vkCreateInstance"));
      auto fn_ep = ben::ffi_dlsym(lib, ben::String("vkEnumeratePhysicalDevices"));
      auto fn_gp = ben::ffi_dlsym(lib, ben::String("vkGetPhysicalDeviceProperties"));
      auto fn_gmp = ben::ffi_dlsym(lib, ben::String("vkGetPhysicalDeviceMemoryProperties"));
      auto fn_cd = ben::ffi_dlsym(lib, ben::String("vkCreateDevice"));
      auto fn_gq = ben::ffi_dlsym(lib, ben::String("vkGetDeviceQueue"));
      auto fn_cp = ben::ffi_dlsym(lib, ben::String("vkCreateCommandPool"));
      auto fn_ac = ben::ffi_dlsym(lib, ben::String("vkAllocateCommandBuffers"));
      auto fn_crp = ben::ffi_dlsym(lib, ben::String("vkCreateRenderPass"));
      auto fn_cgp = ben::ffi_dlsym(lib, ben::String("vkCreateGraphicsPipelines"));
      vulkan__w64(st, static_cast<int64_t>(58LL), ben::ffi_dlsym(lib, ben::String("vkUnmapMemory")));
      vulkan__w64(st, static_cast<int64_t>(60LL), ben::ffi_dlsym(lib, ben::String("vkAllocateMemory")));
      vulkan__w64(st, static_cast<int64_t>(61LL), ben::ffi_dlsym(lib, ben::String("vkFreeMemory")));
      vulkan__w64(st, static_cast<int64_t>(62LL), ben::ffi_dlsym(lib, ben::String("vkMapMemory")));
      vulkan__w64(st, static_cast<int64_t>(63LL), ben::ffi_dlsym(lib, ben::String("vkCreateBuffer")));
      vulkan__w64(st, static_cast<int64_t>(64LL), ben::ffi_dlsym(lib, ben::String("vkDestroyBuffer")));
      vulkan__w64(st, static_cast<int64_t>(65LL), ben::ffi_dlsym(lib, ben::String("vkGetBufferMemoryRequirements")));
      vulkan__w64(st, static_cast<int64_t>(66LL), ben::ffi_dlsym(lib, ben::String("vkBindBufferMemory")));
      vulkan__w64(st, static_cast<int64_t>(67LL), ben::ffi_dlsym(lib, ben::String("vkCreateImage")));
      vulkan__w64(st, static_cast<int64_t>(68LL), ben::ffi_dlsym(lib, ben::String("vkDestroyImage")));
      vulkan__w64(st, static_cast<int64_t>(69LL), ben::ffi_dlsym(lib, ben::String("vkGetImageMemoryRequirements")));
      vulkan__w64(st, static_cast<int64_t>(70LL), ben::ffi_dlsym(lib, ben::String("vkBindImageMemory")));
      vulkan__w64(st, static_cast<int64_t>(71LL), ben::ffi_dlsym(lib, ben::String("vkCreateImageView")));
      vulkan__w64(st, static_cast<int64_t>(72LL), ben::ffi_dlsym(lib, ben::String("vkDestroyImageView")));
      vulkan__w64(st, static_cast<int64_t>(73LL), ben::ffi_dlsym(lib, ben::String("vkCreateFramebuffer")));
      vulkan__w64(st, static_cast<int64_t>(74LL), ben::ffi_dlsym(lib, ben::String("vkDestroyFramebuffer")));
      vulkan__w64(st, static_cast<int64_t>(75LL), ben::ffi_dlsym(lib, ben::String("vkResetCommandBuffer")));
      vulkan__w64(st, static_cast<int64_t>(76LL), ben::ffi_dlsym(lib, ben::String("vkBeginCommandBuffer")));
      vulkan__w64(st, static_cast<int64_t>(77LL), ben::ffi_dlsym(lib, ben::String("vkEndCommandBuffer")));
      vulkan__w64(st, static_cast<int64_t>(78LL), ben::ffi_dlsym(lib, ben::String("vkCmdBeginRenderPass")));
      vulkan__w64(st, static_cast<int64_t>(79LL), ben::ffi_dlsym(lib, ben::String("vkCmdEndRenderPass")));
      vulkan__w64(st, static_cast<int64_t>(80LL), ben::ffi_dlsym(lib, ben::String("vkCmdBindPipeline")));
      vulkan__w64(st, static_cast<int64_t>(81LL), ben::ffi_dlsym(lib, ben::String("vkCmdSetViewport")));
      vulkan__w64(st, static_cast<int64_t>(82LL), ben::ffi_dlsym(lib, ben::String("vkCmdSetScissor")));
      vulkan__w64(st, static_cast<int64_t>(83LL), ben::ffi_dlsym(lib, ben::String("vkCmdPushConstants")));
      vulkan__w64(st, static_cast<int64_t>(84LL), ben::ffi_dlsym(lib, ben::String("vkCmdBindVertexBuffers")));
      vulkan__w64(st, static_cast<int64_t>(85LL), ben::ffi_dlsym(lib, ben::String("vkCreateShaderModule")));
      vulkan__w64(st, static_cast<int64_t>(86LL), ben::ffi_dlsym(lib, ben::String("vkDestroyShaderModule")));
      vulkan__w64(st, static_cast<int64_t>(87LL), ben::ffi_dlsym(lib, ben::String("vkCreatePipelineLayout")));
      vulkan__w64(st, static_cast<int64_t>(88LL), ben::ffi_dlsym(lib, ben::String("vkDestroyPipelineLayout")));
      vulkan__w64(st, static_cast<int64_t>(89LL), ben::ffi_dlsym(lib, ben::String("vkCreateDescriptorSetLayout")));
      vulkan__w64(st, static_cast<int64_t>(90LL), ben::ffi_dlsym(lib, ben::String("vkDestroyDescriptorSetLayout")));
      vulkan__w64(st, static_cast<int64_t>(91LL), ben::ffi_dlsym(lib, ben::String("vkCreateDescriptorPool")));
      vulkan__w64(st, static_cast<int64_t>(92LL), ben::ffi_dlsym(lib, ben::String("vkDestroyDescriptorPool")));
      vulkan__w64(st, static_cast<int64_t>(93LL), ben::ffi_dlsym(lib, ben::String("vkAllocateDescriptorSets")));
      vulkan__w64(st, static_cast<int64_t>(94LL), ben::ffi_dlsym(lib, ben::String("vkUpdateDescriptorSets")));
      vulkan__w64(st, static_cast<int64_t>(95LL), ben::ffi_dlsym(lib, ben::String("vkCreateComputePipelines")));
      vulkan__w64(st, static_cast<int64_t>(96LL), ben::ffi_dlsym(lib, ben::String("vkDestroyPipeline")));
      vulkan__w64(st, static_cast<int64_t>(97LL), ben::ffi_dlsym(lib, ben::String("vkCmdBindDescriptorSets")));
      vulkan__w64(st, static_cast<int64_t>(98LL), ben::ffi_dlsym(lib, ben::String("vkCmdDispatch")));
      vulkan__w64(st, static_cast<int64_t>(99LL), ben::ffi_dlsym(lib, ben::String("vkCreateFence")));
      vulkan__w64(st, static_cast<int64_t>(100LL), ben::ffi_dlsym(lib, ben::String("vkDestroyFence")));
      vulkan__w64(st, static_cast<int64_t>(101LL), ben::ffi_dlsym(lib, ben::String("vkWaitForFences")));
      vulkan__w64(st, static_cast<int64_t>(102LL), ben::ffi_dlsym(lib, ben::String("vkCmdDraw")));
      vulkan__w64(st, static_cast<int64_t>(103LL), ben::ffi_dlsym(lib, ben::String("vkCmdCopyImageToBuffer")));
      vulkan__w64(st, static_cast<int64_t>(104LL), ben::ffi_dlsym(lib, ben::String("vkCmdCopyBufferToImage")));
      vulkan__w64(st, static_cast<int64_t>(105LL), ben::ffi_dlsym(lib, ben::String("vkCmdPipelineBarrier")));
      vulkan__w64(st, static_cast<int64_t>(106LL), ben::ffi_dlsym(lib, ben::String("vkCreateSampler")));
      vulkan__w64(st, static_cast<int64_t>(107LL), ben::ffi_dlsym(lib, ben::String("vkQueueSubmit")));
      vulkan__w64(st, static_cast<int64_t>(108LL), ben::ffi_dlsym(lib, ben::String("vkQueueWaitIdle")));
      vulkan__w64(st, static_cast<int64_t>(110LL), ben::ffi_dlsym(lib, ben::String("vkGetImageSubresourceLayout")));
      vulkan__w64(st, static_cast<int64_t>(142LL), ben::ffi_dlsym(lib, ben::String("vkCmdBlitImage")));
      auto fn_gdpa = ben::ffi_dlsym(lib, ben::String("vkGetDeviceProcAddr"));
      auto libc_h = ben::ffi_dlopen(ben::String(""));
      if ((libc_h != static_cast<int64_t>(0LL))) {
        vulkan__w64(st, static_cast<int64_t>(122LL), ben::ffi_dlsym(libc_h, ben::String("close")));
      }
      if (((((fn_ci != static_cast<int64_t>(0LL)) && (fn_ep != static_cast<int64_t>(0LL))) && (fn_cd != static_cast<int64_t>(0LL))) && (fn_cgp != static_cast<int64_t>(0LL)))) {
        auto s_app = ben::String("BenUI");
        auto s_eng = ben::String("BenUI-Vulkan");
        auto app = ben::ffi_alloc(static_cast<int64_t>(48LL));
        ben::ffi_memset(app, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
        ben::ffi_write_i64(app, static_cast<int64_t>(16LL), ben::ffi_cstr(s_app));
        ben::ffi_write_i32(app, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i64(app, static_cast<int64_t>(32LL), ben::ffi_cstr(s_eng));
        ben::ffi_write_i32(app, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(app, static_cast<int64_t>(44LL), static_cast<int64_t>(4198400LL));
        auto ici = ben::ffi_alloc(static_cast<int64_t>(64LL));
        ben::ffi_memset(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
        ben::ffi_write_i32(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i64(ici, static_cast<int64_t>(24LL), app);
        auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(obox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
        auto rc_ci = ben::ffi_call3(fn_ci, ici, static_cast<int64_t>(0LL), obox);
        if ((rc_ci != static_cast<int64_t>(0LL))) {
          auto s_port = ben::String("VK_KHR_portability_enumeration");
          auto ext_arr = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(ext_arr, static_cast<int64_t>(0LL), ben::ffi_cstr(s_port));
          ben::ffi_write_i32(ici, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
          ben::ffi_write_i32(ici, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
          ben::ffi_write_i64(ici, static_cast<int64_t>(56LL), ext_arr);
          rc_ci = ben::ffi_call3(fn_ci, ici, static_cast<int64_t>(0LL), obox);
          ben::ffi_free(ext_arr);
        }
        if ((rc_ci == static_cast<int64_t>(0LL))) {
          auto inst = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
          vulkan__w64(st, static_cast<int64_t>(4LL), inst);
          auto cbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i32(cbox, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL));
          auto devs = ben::ffi_alloc(static_cast<int64_t>(64LL));
          if ((ben::ffi_call3(fn_ep, inst, cbox, devs) == static_cast<int64_t>(0LL))) {
            auto cnt = ben::ffi_read_u32(cbox, static_cast<int64_t>(0LL));
            if ((cnt > static_cast<int64_t>(0LL))) {
              int64_t best = static_cast<int64_t>(0LL);
              auto props = ben::ffi_alloc(static_cast<int64_t>(1024LL));
              int64_t di = static_cast<int64_t>(0LL);
              while ((di < cnt)) {
                (void)(ben::ffi_call2(fn_gp, ben::ffi_read_i64(devs, (di * static_cast<int64_t>(8LL))), props));
                auto dt = ben::ffi_read_u32(props, static_cast<int64_t>(16LL));
                if (((dt == static_cast<int64_t>(2LL)) || (dt == static_cast<int64_t>(1LL)))) {
                  best = di;
                  break;
                }
                di += static_cast<int64_t>(1LL);
              }
              auto pdev = ben::ffi_read_i64(devs, (best * static_cast<int64_t>(8LL)));
              vulkan__w64(st, static_cast<int64_t>(5LL), pdev);
              (void)(ben::ffi_call2(fn_gp, pdev, props));
              ben::ffi_memcpy(vulkan__r64(st, static_cast<int64_t>(50LL)), (props + static_cast<int64_t>(20LL)), static_cast<int64_t>(255LL));
              ben::ffi_free(props);
              (void)(ben::ffi_call2(fn_gmp, pdev, vulkan__r64(st, static_cast<int64_t>(49LL))));
              auto prio = ben::ffi_alloc(static_cast<int64_t>(4LL));
              ben::ffi_write_f32(prio, static_cast<int64_t>(0LL), 1.0);
              auto qci = ben::ffi_alloc(static_cast<int64_t>(40LL));
              ben::ffi_memset(qci, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
              ben::ffi_write_i32(qci, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
              ben::ffi_write_i32(qci, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
              ben::ffi_write_i64(qci, static_cast<int64_t>(32LL), prio);
              auto dci = ben::ffi_alloc(static_cast<int64_t>(72LL));
              ben::ffi_memset(dci, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
              ben::ffi_write_i32(dci, static_cast<int64_t>(0LL), static_cast<int64_t>(3LL));
              ben::ffi_write_i32(dci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
              ben::ffi_write_i64(dci, static_cast<int64_t>(24LL), qci);
              auto exts = ben::ffi_alloc(static_cast<int64_t>(16LL));
              ben::ffi_write_i64(exts, static_cast<int64_t>(0LL), ben::ffi_cstr(ben::String("VK_KHR_external_memory")));
              ben::ffi_write_i64(exts, static_cast<int64_t>(8LL), ben::ffi_cstr(ben::String("VK_KHR_external_memory_fd")));
              ben::ffi_write_i32(dci, static_cast<int64_t>(48LL), static_cast<int64_t>(2LL));
              ben::ffi_write_i64(dci, static_cast<int64_t>(56LL), exts);
              ben::ffi_write_i64(obox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
              auto dev_rc = ben::ffi_call4(fn_cd, pdev, dci, static_cast<int64_t>(0LL), obox);
              if ((dev_rc != static_cast<int64_t>(0LL))) {
                ben::ffi_write_i32(dci, static_cast<int64_t>(48LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i64(dci, static_cast<int64_t>(56LL), static_cast<int64_t>(0LL));
                dev_rc = ben::ffi_call4(fn_cd, pdev, dci, static_cast<int64_t>(0LL), obox);
              }
              ben::ffi_free(exts);
              if ((dev_rc == static_cast<int64_t>(0LL))) {
                auto dev = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                vulkan__w64(st, static_cast<int64_t>(6LL), dev);
                if ((fn_gdpa != static_cast<int64_t>(0LL))) {
                  vulkan__w64(st, static_cast<int64_t>(109LL), ben::ffi_call2(fn_gdpa, dev, ben::ffi_cstr(ben::String("vkGetMemoryFdKHR"))));
                }
                (void)(ben::ffi_call4(fn_gq, dev, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), obox));
                vulkan__w64(st, static_cast<int64_t>(7LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                vulkan__w64(st, static_cast<int64_t>(1LL), static_cast<int64_t>(1LL));
                ok = true;
                auto cpci = ben::ffi_alloc(static_cast<int64_t>(24LL));
                ben::ffi_memset(cpci, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
                ben::ffi_write_i32(cpci, static_cast<int64_t>(0LL), static_cast<int64_t>(39LL));
                ben::ffi_write_i32(cpci, static_cast<int64_t>(16LL), static_cast<int64_t>(2LL));
                if ((ben::ffi_call4(fn_cp, dev, cpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                  auto cpool = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                  vulkan__w64(st, static_cast<int64_t>(8LL), cpool);
                  auto cbai = ben::ffi_alloc(static_cast<int64_t>(32LL));
                  ben::ffi_memset(cbai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                  ben::ffi_write_i32(cbai, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
                  ben::ffi_write_i64(cbai, static_cast<int64_t>(16LL), cpool);
                  ben::ffi_write_i32(cbai, static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
                  (void)(ben::ffi_call3(fn_ac, dev, cbai, obox));
                  vulkan__w64(st, static_cast<int64_t>(9LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                  ben::ffi_free(cbai);
                }
                ben::ffi_free(cpci);
                auto att = ben::ffi_alloc(static_cast<int64_t>(36LL));
                ben::ffi_memset(att, static_cast<int64_t>(0LL), static_cast<int64_t>(36LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(4LL), static_cast<int64_t>(44LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(12LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(20LL), static_cast<int64_t>(2LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(32LL), static_cast<int64_t>(6LL));
                auto aref = ben::ffi_alloc(static_cast<int64_t>(8LL));
                ben::ffi_write_i32(aref, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(aref, static_cast<int64_t>(4LL), static_cast<int64_t>(2LL));
                auto sub = ben::ffi_alloc(static_cast<int64_t>(72LL));
                ben::ffi_memset(sub, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
                ben::ffi_write_i32(sub, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(sub, static_cast<int64_t>(32LL), aref);
                auto rpci = ben::ffi_alloc(static_cast<int64_t>(64LL));
                ben::ffi_memset(rpci, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
                ben::ffi_write_i32(rpci, static_cast<int64_t>(0LL), static_cast<int64_t>(38LL));
                ben::ffi_write_i32(rpci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(rpci, static_cast<int64_t>(24LL), att);
                ben::ffi_write_i32(rpci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(rpci, static_cast<int64_t>(40LL), sub);
                if ((ben::ffi_call4(fn_crp, dev, rpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                  vulkan__w64(st, static_cast<int64_t>(10LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                }
                ben::ffi_write_i32(att, static_cast<int64_t>(12LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(att, static_cast<int64_t>(28LL), static_cast<int64_t>(6LL));
                if ((ben::ffi_call4(fn_crp, dev, rpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                  vulkan__w64(st, static_cast<int64_t>(143LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                }
                ben::ffi_free(rpci);
                ben::ffi_free(sub);
                ben::ffi_free(aref);
                ben::ffi_free(att);
                auto qv_p = vulkan_shaders__spv_quad_vert_alloc();
                auto qf_p = vulkan_shaders__spv_quad_frag_alloc();
                auto qv = vulkan__vk_create_shader_mod(st, qv_p, vulkan_shaders__spv_quad_vert_len());
                auto qf = vulkan__vk_create_shader_mod(st, qf_p, vulkan_shaders__spv_quad_frag_len());
                ben::ffi_free(qv_p);
                ben::ffi_free(qf_p);
                vulkan__w64(st, static_cast<int64_t>(13LL), qv);
                vulkan__w64(st, static_cast<int64_t>(14LL), qf);
                auto pcr = ben::ffi_alloc(static_cast<int64_t>(12LL));
                ben::ffi_write_i32(pcr, static_cast<int64_t>(0LL), static_cast<int64_t>(17LL));
                ben::ffi_write_i32(pcr, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(pcr, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL));
                auto plci = ben::ffi_alloc(static_cast<int64_t>(48LL));
                ben::ffi_memset(plci, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                ben::ffi_write_i32(plci, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL));
                ben::ffi_write_i32(plci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(plci, static_cast<int64_t>(40LL), pcr);
                if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(87LL)), dev, plci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                  vulkan__w64(st, static_cast<int64_t>(11LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                }
                ben::ffi_free(plci);
                auto ias = ben::ffi_alloc(static_cast<int64_t>(32LL));
                ben::ffi_memset(ias, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                ben::ffi_write_i32(ias, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL));
                ben::ffi_write_i32(ias, static_cast<int64_t>(20LL), static_cast<int64_t>(3LL));
                auto vps = ben::ffi_alloc(static_cast<int64_t>(48LL));
                ben::ffi_memset(vps, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                ben::ffi_write_i32(vps, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL));
                ben::ffi_write_i32(vps, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(vps, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                auto ras = ben::ffi_alloc(static_cast<int64_t>(64LL));
                ben::ffi_memset(ras, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
                ben::ffi_write_i32(ras, static_cast<int64_t>(0LL), static_cast<int64_t>(23LL));
                ben::ffi_write_f32(ras, static_cast<int64_t>(60LL), 1.0);
                auto ms = ben::ffi_alloc(static_cast<int64_t>(48LL));
                ben::ffi_memset(ms, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                ben::ffi_write_i32(ms, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
                ben::ffi_write_i32(ms, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                auto cba = ben::ffi_alloc(static_cast<int64_t>(32LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(4LL), static_cast<int64_t>(6LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(8LL), static_cast<int64_t>(7LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(12LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(20LL), static_cast<int64_t>(7LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(cba, static_cast<int64_t>(28LL), static_cast<int64_t>(15LL));
                auto cbs = ben::ffi_alloc(static_cast<int64_t>(56LL));
                ben::ffi_memset(cbs, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
                ben::ffi_write_i32(cbs, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL));
                ben::ffi_write_i32(cbs, static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(cbs, static_cast<int64_t>(32LL), cba);
                auto dyn_arr = ben::ffi_alloc(static_cast<int64_t>(8LL));
                ben::ffi_write_i32(dyn_arr, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(dyn_arr, static_cast<int64_t>(4LL), static_cast<int64_t>(1LL));
                auto ds_st = ben::ffi_alloc(static_cast<int64_t>(32LL));
                ben::ffi_memset(ds_st, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                ben::ffi_write_i32(ds_st, static_cast<int64_t>(0LL), static_cast<int64_t>(27LL));
                ben::ffi_write_i32(ds_st, static_cast<int64_t>(20LL), static_cast<int64_t>(2LL));
                ben::ffi_write_i64(ds_st, static_cast<int64_t>(24LL), dyn_arr);
                auto s_main_g = ben::String("main");
                auto main_s = ben::ffi_cstr(s_main_g);
                auto qst = ben::ffi_alloc(static_cast<int64_t>(96LL));
                ben::ffi_memset(qst, static_cast<int64_t>(0LL), static_cast<int64_t>(96LL));
                ben::ffi_write_i32(qst, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL));
                ben::ffi_write_i32(qst, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(qst, static_cast<int64_t>(24LL), qv);
                ben::ffi_write_i64(qst, static_cast<int64_t>(32LL), main_s);
                ben::ffi_write_i32(qst, static_cast<int64_t>(48LL), static_cast<int64_t>(18LL));
                ben::ffi_write_i32(qst, static_cast<int64_t>(68LL), static_cast<int64_t>(16LL));
                ben::ffi_write_i64(qst, static_cast<int64_t>(72LL), qf);
                ben::ffi_write_i64(qst, static_cast<int64_t>(80LL), main_s);
                auto qbind = ben::ffi_alloc(static_cast<int64_t>(12LL));
                ben::ffi_write_i32(qbind, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                ben::ffi_write_i32(qbind, static_cast<int64_t>(4LL), static_cast<int64_t>(80LL));
                ben::ffi_write_i32(qbind, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
                auto qattr = ben::ffi_alloc(static_cast<int64_t>(80LL));
                int64_t ai = static_cast<int64_t>(0LL);
                while ((ai < static_cast<int64_t>(5LL))) {
                  ben::ffi_write_i32(qattr, (ai * static_cast<int64_t>(16LL)), ai);
                  ben::ffi_write_i32(qattr, ((ai * static_cast<int64_t>(16LL)) + static_cast<int64_t>(4LL)), static_cast<int64_t>(0LL));
                  ben::ffi_write_i32(qattr, ((ai * static_cast<int64_t>(16LL)) + static_cast<int64_t>(8LL)), static_cast<int64_t>(109LL));
                  ben::ffi_write_i32(qattr, ((ai * static_cast<int64_t>(16LL)) + static_cast<int64_t>(12LL)), (ai * static_cast<int64_t>(16LL)));
                  ai += static_cast<int64_t>(1LL);
                }
                auto qvis = ben::ffi_alloc(static_cast<int64_t>(48LL));
                ben::ffi_memset(qvis, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                ben::ffi_write_i32(qvis, static_cast<int64_t>(0LL), static_cast<int64_t>(19LL));
                ben::ffi_write_i32(qvis, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                ben::ffi_write_i64(qvis, static_cast<int64_t>(24LL), qbind);
                ben::ffi_write_i32(qvis, static_cast<int64_t>(32LL), static_cast<int64_t>(5LL));
                ben::ffi_write_i64(qvis, static_cast<int64_t>(40LL), qattr);
                auto gpci = ben::ffi_alloc(static_cast<int64_t>(144LL));
                ben::ffi_memset(gpci, static_cast<int64_t>(0LL), static_cast<int64_t>(144LL));
                ben::ffi_write_i32(gpci, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL));
                ben::ffi_write_i32(gpci, static_cast<int64_t>(20LL), static_cast<int64_t>(2LL));
                ben::ffi_write_i64(gpci, static_cast<int64_t>(24LL), qst);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(32LL), qvis);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(40LL), ias);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(56LL), vps);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(64LL), ras);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(72LL), ms);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(88LL), cbs);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(96LL), ds_st);
                ben::ffi_write_i64(gpci, static_cast<int64_t>(104LL), vulkan__r64(st, static_cast<int64_t>(11LL)));
                ben::ffi_write_i64(gpci, static_cast<int64_t>(112LL), vulkan__r64(st, static_cast<int64_t>(10LL)));
                ben::ffi_write_i32(gpci, static_cast<int64_t>(136LL), (-static_cast<int64_t>(1LL)));
                if ((ben::ffi_call6(fn_cgp, dev, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), gpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                  vulkan__w64(st, static_cast<int64_t>(12LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                  if (vulkan__vk_create_buf_mem(st, (static_cast<int64_t>(4096LL) * static_cast<int64_t>(80LL)), static_cast<int64_t>(128LL), static_cast<int64_t>(6LL), false, static_cast<int64_t>(15LL), static_cast<int64_t>(16LL), static_cast<int64_t>(17LL))) {
                    vulkan__w64(st, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
                  }
                }
                if ((vulkan__r64(st, static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL))) {
                  auto gv_p = vulkan_shaders__spv_glyph_vert_alloc();
                  auto gf_p = vulkan_shaders__spv_glyph_frag_alloc();
                  auto gv = vulkan__vk_create_shader_mod(st, gv_p, vulkan_shaders__spv_glyph_vert_len());
                  auto gf = vulkan__vk_create_shader_mod(st, gf_p, vulkan_shaders__spv_glyph_frag_len());
                  ben::ffi_free(gv_p);
                  ben::ffi_free(gf_p);
                  vulkan__w64(st, static_cast<int64_t>(27LL), gv);
                  vulkan__w64(st, static_cast<int64_t>(28LL), gf);
                  if (((gv != static_cast<int64_t>(0LL)) && (gf != static_cast<int64_t>(0LL)))) {
                    auto aici = ben::ffi_alloc(static_cast<int64_t>(88LL));
                    ben::ffi_memset(aici, static_cast<int64_t>(0LL), static_cast<int64_t>(88LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(24LL), static_cast<int64_t>(9LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(28LL), static_cast<int64_t>(2048LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(32LL), static_cast<int64_t>(2048LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(44LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(aici, static_cast<int64_t>(56LL), static_cast<int64_t>(6LL));
                    if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(67LL)), dev, aici, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                      auto aimg = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(29LL), aimg);
                      auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
                      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(69LL)), dev, aimg, req));
                      auto asz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
                      auto abits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
                      ben::ffi_free(req);
                      auto amai = ben::ffi_alloc(static_cast<int64_t>(32LL));
                      ben::ffi_memset(amai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                      ben::ffi_write_i32(amai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
                      ben::ffi_write_i64(amai, static_cast<int64_t>(16LL), asz);
                      ben::ffi_write_i32(amai, static_cast<int64_t>(24LL), vulkan__vk_find_mem_type(st, abits, static_cast<int64_t>(1LL)));
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), dev, amai, static_cast<int64_t>(0LL), obox));
                      auto amem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(30LL), amem);
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(70LL)), dev, aimg, amem, static_cast<int64_t>(0LL)));
                      ben::ffi_free(amai);
                      auto avci = ben::ffi_alloc(static_cast<int64_t>(80LL));
                      ben::ffi_memset(avci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
                      ben::ffi_write_i32(avci, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL));
                      ben::ffi_write_i64(avci, static_cast<int64_t>(24LL), aimg);
                      ben::ffi_write_i32(avci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(avci, static_cast<int64_t>(36LL), static_cast<int64_t>(9LL));
                      ben::ffi_write_i32(avci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(avci, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(avci, static_cast<int64_t>(72LL), static_cast<int64_t>(1LL));
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(71LL)), dev, avci, static_cast<int64_t>(0LL), obox));
                      auto aview = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(31LL), aview);
                      ben::ffi_free(avci);
                      auto sci = ben::ffi_alloc(static_cast<int64_t>(80LL));
                      ben::ffi_memset(sci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
                      ben::ffi_write_i32(sci, static_cast<int64_t>(0LL), static_cast<int64_t>(31LL));
                      ben::ffi_write_i32(sci, static_cast<int64_t>(32LL), static_cast<int64_t>(2LL));
                      ben::ffi_write_i32(sci, static_cast<int64_t>(36LL), static_cast<int64_t>(2LL));
                      ben::ffi_write_i32(sci, static_cast<int64_t>(40LL), static_cast<int64_t>(2LL));
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(106LL)), dev, sci, static_cast<int64_t>(0LL), obox));
                      auto asamp = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(32LL), asamp);
                      ben::ffi_free(sci);
                      (void)(vulkan__vk_create_buf_mem(st, (static_cast<int64_t>(2048LL) * static_cast<int64_t>(2048LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(6LL), false, static_cast<int64_t>(33LL), static_cast<int64_t>(34LL), static_cast<int64_t>(35LL)));
                      if ((vulkan__r64(st, static_cast<int64_t>(35LL)) != static_cast<int64_t>(0LL))) {
                        ben::ffi_memset(vulkan__r64(st, static_cast<int64_t>(35LL)), static_cast<int64_t>(0LL), (static_cast<int64_t>(2048LL) * static_cast<int64_t>(2048LL)));
                      }
                      auto abind = ben::ffi_alloc(static_cast<int64_t>(24LL));
                      ben::ffi_memset(abind, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
                      ben::ffi_write_i32(abind, static_cast<int64_t>(4LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(abind, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(abind, static_cast<int64_t>(12LL), static_cast<int64_t>(16LL));
                      auto adslci = ben::ffi_alloc(static_cast<int64_t>(32LL));
                      ben::ffi_memset(adslci, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                      ben::ffi_write_i32(adslci, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                      ben::ffi_write_i32(adslci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(adslci, static_cast<int64_t>(24LL), abind);
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(89LL)), dev, adslci, static_cast<int64_t>(0LL), obox));
                      auto adsl = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(36LL), adsl);
                      auto adps = ben::ffi_alloc(static_cast<int64_t>(8LL));
                      ben::ffi_write_i32(adps, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(adps, static_cast<int64_t>(4LL), static_cast<int64_t>(4LL));
                      auto adpci = ben::ffi_alloc(static_cast<int64_t>(40LL));
                      ben::ffi_memset(adpci, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
                      ben::ffi_write_i32(adpci, static_cast<int64_t>(0LL), static_cast<int64_t>(33LL));
                      ben::ffi_write_i32(adpci, static_cast<int64_t>(20LL), static_cast<int64_t>(4LL));
                      ben::ffi_write_i32(adpci, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(adpci, static_cast<int64_t>(32LL), adps);
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(91LL)), dev, adpci, static_cast<int64_t>(0LL), obox));
                      auto adp = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(37LL), adp);
                      auto dsl_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
                      ben::ffi_write_i64(dsl_box, static_cast<int64_t>(0LL), adsl);
                      auto adsai = ben::ffi_alloc(static_cast<int64_t>(40LL));
                      ben::ffi_memset(adsai, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
                      ben::ffi_write_i32(adsai, static_cast<int64_t>(0LL), static_cast<int64_t>(34LL));
                      ben::ffi_write_i64(adsai, static_cast<int64_t>(16LL), adp);
                      ben::ffi_write_i32(adsai, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(adsai, static_cast<int64_t>(32LL), dsl_box);
                      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(93LL)), dev, adsai, obox));
                      auto ads = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(38LL), ads);
                      auto adii = ben::ffi_alloc(static_cast<int64_t>(24LL));
                      ben::ffi_write_i64(adii, static_cast<int64_t>(0LL), asamp);
                      ben::ffi_write_i64(adii, static_cast<int64_t>(8LL), aview);
                      ben::ffi_write_i32(adii, static_cast<int64_t>(16LL), static_cast<int64_t>(5LL));
                      auto awds = ben::ffi_alloc(static_cast<int64_t>(64LL));
                      ben::ffi_memset(awds, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
                      ben::ffi_write_i32(awds, static_cast<int64_t>(0LL), static_cast<int64_t>(35LL));
                      ben::ffi_write_i64(awds, static_cast<int64_t>(16LL), ads);
                      ben::ffi_write_i32(awds, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i32(awds, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(awds, static_cast<int64_t>(40LL), adii);
                      (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(94LL)), dev, static_cast<int64_t>(1LL), awds, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                      auto gplci = ben::ffi_alloc(static_cast<int64_t>(48LL));
                      ben::ffi_memset(gplci, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                      ben::ffi_write_i32(gplci, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL));
                      ben::ffi_write_i32(gplci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(gplci, static_cast<int64_t>(24LL), dsl_box);
                      ben::ffi_write_i32(gplci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(gplci, static_cast<int64_t>(40LL), pcr);
                      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(87LL)), dev, gplci, static_cast<int64_t>(0LL), obox));
                      auto gpl = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                      vulkan__w64(st, static_cast<int64_t>(39LL), gpl);
                      auto gst = ben::ffi_alloc(static_cast<int64_t>(96LL));
                      ben::ffi_memset(gst, static_cast<int64_t>(0LL), static_cast<int64_t>(96LL));
                      ben::ffi_write_i32(gst, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL));
                      ben::ffi_write_i32(gst, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(gst, static_cast<int64_t>(24LL), gv);
                      ben::ffi_write_i64(gst, static_cast<int64_t>(32LL), main_s);
                      ben::ffi_write_i32(gst, static_cast<int64_t>(48LL), static_cast<int64_t>(18LL));
                      ben::ffi_write_i32(gst, static_cast<int64_t>(68LL), static_cast<int64_t>(16LL));
                      ben::ffi_write_i64(gst, static_cast<int64_t>(72LL), gf);
                      ben::ffi_write_i64(gst, static_cast<int64_t>(80LL), main_s);
                      auto gbind = ben::ffi_alloc(static_cast<int64_t>(12LL));
                      ben::ffi_write_i32(gbind, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                      ben::ffi_write_i32(gbind, static_cast<int64_t>(4LL), static_cast<int64_t>(64LL));
                      ben::ffi_write_i32(gbind, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
                      auto gattr = ben::ffi_alloc(static_cast<int64_t>(64LL));
                      int64_t gi = static_cast<int64_t>(0LL);
                      while ((gi < static_cast<int64_t>(4LL))) {
                        ben::ffi_write_i32(gattr, (gi * static_cast<int64_t>(16LL)), gi);
                        ben::ffi_write_i32(gattr, ((gi * static_cast<int64_t>(16LL)) + static_cast<int64_t>(4LL)), static_cast<int64_t>(0LL));
                        ben::ffi_write_i32(gattr, ((gi * static_cast<int64_t>(16LL)) + static_cast<int64_t>(8LL)), static_cast<int64_t>(109LL));
                        ben::ffi_write_i32(gattr, ((gi * static_cast<int64_t>(16LL)) + static_cast<int64_t>(12LL)), (gi * static_cast<int64_t>(16LL)));
                        gi += static_cast<int64_t>(1LL);
                      }
                      auto gvis = ben::ffi_alloc(static_cast<int64_t>(48LL));
                      ben::ffi_memset(gvis, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
                      ben::ffi_write_i32(gvis, static_cast<int64_t>(0LL), static_cast<int64_t>(19LL));
                      ben::ffi_write_i32(gvis, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                      ben::ffi_write_i64(gvis, static_cast<int64_t>(24LL), gbind);
                      ben::ffi_write_i32(gvis, static_cast<int64_t>(32LL), static_cast<int64_t>(4LL));
                      ben::ffi_write_i64(gvis, static_cast<int64_t>(40LL), gattr);
                      ben::ffi_write_i64(gpci, static_cast<int64_t>(24LL), gst);
                      ben::ffi_write_i64(gpci, static_cast<int64_t>(32LL), gvis);
                      ben::ffi_write_i64(gpci, static_cast<int64_t>(104LL), gpl);
                      if ((ben::ffi_call6(fn_cgp, dev, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), gpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                        vulkan__w64(st, static_cast<int64_t>(40LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                        if (vulkan__vk_create_buf_mem(st, (static_cast<int64_t>(16384LL) * static_cast<int64_t>(64LL)), static_cast<int64_t>(128LL), static_cast<int64_t>(6LL), false, static_cast<int64_t>(41LL), static_cast<int64_t>(42LL), static_cast<int64_t>(43LL))) {
                          vulkan__w64(st, static_cast<int64_t>(3LL), static_cast<int64_t>(1LL));
                          auto if_p = vulkan_shaders__spv_icon_frag_alloc();
                          auto if_mod = vulkan__vk_create_shader_mod(st, if_p, vulkan_shaders__spv_icon_frag_len());
                          ben::ffi_free(if_p);
                          if ((if_mod != static_cast<int64_t>(0LL))) {
                            ben::ffi_write_i32(aici, static_cast<int64_t>(24LL), static_cast<int64_t>(44LL));
                            ben::ffi_write_i32(aici, static_cast<int64_t>(28LL), static_cast<int64_t>(1024LL));
                            ben::ffi_write_i32(aici, static_cast<int64_t>(32LL), static_cast<int64_t>(1024LL));
                            if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(67LL)), dev, aici, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                              auto iimg = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                              vulkan__w64(st, static_cast<int64_t>(130LL), iimg);
                              auto ireq = ben::ffi_alloc(static_cast<int64_t>(24LL));
                              (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(69LL)), dev, iimg, ireq));
                              auto isz = ben::ffi_read_i64(ireq, static_cast<int64_t>(0LL));
                              auto ibits = ben::ffi_read_u32(ireq, static_cast<int64_t>(16LL));
                              ben::ffi_free(ireq);
                              auto imai = ben::ffi_alloc(static_cast<int64_t>(32LL));
                              ben::ffi_memset(imai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
                              ben::ffi_write_i32(imai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
                              ben::ffi_write_i64(imai, static_cast<int64_t>(16LL), isz);
                              ben::ffi_write_i32(imai, static_cast<int64_t>(24LL), vulkan__vk_find_mem_type(st, ibits, static_cast<int64_t>(1LL)));
                              (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), dev, imai, static_cast<int64_t>(0LL), obox));
                              auto imem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                              vulkan__w64(st, static_cast<int64_t>(131LL), imem);
                              ben::ffi_free(imai);
                              (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(70LL)), dev, iimg, imem, static_cast<int64_t>(0LL)));
                              auto ivci = ben::ffi_alloc(static_cast<int64_t>(80LL));
                              ben::ffi_memset(ivci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL));
                              ben::ffi_write_i64(ivci, static_cast<int64_t>(24LL), iimg);
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(36LL), static_cast<int64_t>(44LL));
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
                              ben::ffi_write_i32(ivci, static_cast<int64_t>(72LL), static_cast<int64_t>(1LL));
                              (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(71LL)), dev, ivci, static_cast<int64_t>(0LL), obox));
                              auto iview = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                              vulkan__w64(st, static_cast<int64_t>(132LL), iview);
                              ben::ffi_free(ivci);
                              if (vulkan__vk_create_buf_mem(st, ((static_cast<int64_t>(1024LL) * static_cast<int64_t>(1024LL)) * static_cast<int64_t>(4LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(6LL), false, static_cast<int64_t>(133LL), static_cast<int64_t>(134LL), static_cast<int64_t>(135LL))) {
                                (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(93LL)), dev, adsai, obox));
                                auto ids_h = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                                vulkan__w64(st, static_cast<int64_t>(136LL), ids_h);
                                ben::ffi_write_i64(adii, static_cast<int64_t>(0LL), asamp);
                                ben::ffi_write_i64(adii, static_cast<int64_t>(8LL), iview);
                                ben::ffi_write_i32(adii, static_cast<int64_t>(16LL), static_cast<int64_t>(5LL));
                                ben::ffi_write_i64(awds, static_cast<int64_t>(16LL), ids_h);
                                (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(94LL)), dev, static_cast<int64_t>(1LL), awds, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                                ben::ffi_write_i64(gst, static_cast<int64_t>(72LL), if_mod);
                                if ((ben::ffi_call6(fn_cgp, dev, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), gpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                                  vulkan__w64(st, static_cast<int64_t>(129LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                                  vulkan__w64(st, static_cast<int64_t>(128LL), static_cast<int64_t>(1LL));
                                }
                              }
                            }
                          }
                          auto bsci = ben::ffi_alloc(static_cast<int64_t>(80LL));
                          ben::ffi_memset(bsci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(0LL), static_cast<int64_t>(31LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(32LL), static_cast<int64_t>(2LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(36LL), static_cast<int64_t>(2LL));
                          ben::ffi_write_i32(bsci, static_cast<int64_t>(40LL), static_cast<int64_t>(2LL));
                          (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(106LL)), dev, bsci, static_cast<int64_t>(0LL), obox));
                          vulkan__w64(st, static_cast<int64_t>(151LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                          ben::ffi_free(bsci);
                          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(93LL)), dev, adsai, obox));
                          vulkan__w64(st, static_cast<int64_t>(150LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                          auto glf_p = vulkan_shaders__spv_glass_frag_alloc();
                          auto glf = vulkan__vk_create_shader_mod(st, glf_p, vulkan_shaders__spv_glass_frag_len());
                          ben::ffi_free(glf_p);
                          vulkan__w64(st, static_cast<int64_t>(146LL), glf);
                          if ((((((glf != static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(143LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(142LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(150LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(151LL)) != static_cast<int64_t>(0LL)))) {
                            ben::ffi_write_i64(qst, static_cast<int64_t>(72LL), glf);
                            ben::ffi_write_i64(gpci, static_cast<int64_t>(24LL), qst);
                            ben::ffi_write_i64(gpci, static_cast<int64_t>(32LL), qvis);
                            ben::ffi_write_i64(gpci, static_cast<int64_t>(104LL), gpl);
                            if ((ben::ffi_call6(fn_cgp, dev, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), gpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                              vulkan__w64(st, static_cast<int64_t>(145LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                              vulkan__w64(st, static_cast<int64_t>(144LL), static_cast<int64_t>(1LL));
                            }
                          }
                        }
                      }
                      ben::ffi_free(gvis);
                      ben::ffi_free(gattr);
                      ben::ffi_free(gbind);
                      ben::ffi_free(gst);
                      ben::ffi_free(gplci);
                      ben::ffi_free(awds);
                      ben::ffi_free(adii);
                      ben::ffi_free(adsai);
                      ben::ffi_free(dsl_box);
                      ben::ffi_free(adpci);
                      ben::ffi_free(adps);
                      ben::ffi_free(adslci);
                      ben::ffi_free(abind);
                    }
                    ben::ffi_free(aici);
                  }
                }
                ben::ffi_free(qvis);
                ben::ffi_free(qattr);
                ben::ffi_free(qbind);
                ben::ffi_free(qst);
                ben::ffi_free(gpci);
                ben::ffi_free(ds_st);
                ben::ffi_free(dyn_arr);
                ben::ffi_free(cbs);
                ben::ffi_free(cba);
                ben::ffi_free(ms);
                ben::ffi_free(ras);
                ben::ffi_free(vps);
                ben::ffi_free(ias);
                ben::ffi_free(pcr);
              }
              ben::ffi_free(dci);
              ben::ffi_free(qci);
              ben::ffi_free(prio);
            }
          }
          ben::ffi_free(devs);
          ben::ffi_free(cbox);
        }
        ben::ffi_free(obox);
        ben::ffi_free(ici);
        ben::ffi_free(app);
      }
    }
  }
  BEN_TRACE_LINE(805);
  return ok;
}

void vulkan___vk_destroy_dmabuf_slot(int64_t st, int64_t dev, int64_t img_s, int64_t mem_s, int64_t view_s, int64_t fb_s, int64_t fd_s, int64_t map_s) {
  BEN_TRACE_FN("vulkan___vk_destroy_dmabuf_slot", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 807);
  BEN_TRACE_LINE(808);
  {
    if ((vulkan__r64(st, fb_s) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(74LL)), dev, vulkan__r64(st, fb_s), static_cast<int64_t>(0LL)));
      vulkan__w64(st, fb_s, static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, view_s) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(72LL)), dev, vulkan__r64(st, view_s), static_cast<int64_t>(0LL)));
      vulkan__w64(st, view_s, static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, img_s) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(68LL)), dev, vulkan__r64(st, img_s), static_cast<int64_t>(0LL)));
      vulkan__w64(st, img_s, static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, mem_s) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(61LL)), dev, vulkan__r64(st, mem_s), static_cast<int64_t>(0LL)));
      vulkan__w64(st, mem_s, static_cast<int64_t>(0LL));
    }
    if (((vulkan__r64(st, fd_s) > static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(122LL)) != static_cast<int64_t>(0LL)))) {
      (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(122LL)), vulkan__r64(st, fd_s)));
    }
    vulkan__w64(st, fd_s, static_cast<int64_t>(0LL));
    vulkan__w64(st, map_s, static_cast<int64_t>(0LL));
  }
}

int64_t vulkan___vk_create_dmabuf_slot(int64_t st, int64_t dev, int64_t w, int64_t h, int64_t img_s, int64_t mem_s, int64_t view_s, int64_t fb_s, int64_t fd_s, int64_t map_s) {
  BEN_TRACE_FN("vulkan___vk_create_dmabuf_slot", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 826);
  BEN_TRACE_LINE(827);
  int64_t stride = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(828);
  {
    auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
    auto emici = ben::ffi_alloc(static_cast<int64_t>(24LL));
    ben::ffi_memset(emici, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
    ben::ffi_write_i32(emici, static_cast<int64_t>(0LL), static_cast<int64_t>(1000072001LL));
    ben::ffi_write_i32(emici, static_cast<int64_t>(16LL), static_cast<int64_t>(512LL));
    auto ici = ben::ffi_alloc(static_cast<int64_t>(88LL));
    ben::ffi_memset(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(88LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
    ben::ffi_write_i64(ici, static_cast<int64_t>(8LL), emici);
    ben::ffi_write_i32(ici, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(24LL), static_cast<int64_t>(44LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(28LL), w);
    ben::ffi_write_i32(ici, static_cast<int64_t>(32LL), h);
    ben::ffi_write_i32(ici, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(44LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(52LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(56LL), static_cast<int64_t>(17LL));
    if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(67LL)), dev, ici, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
      auto img = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
      vulkan__w64(st, img_s, img);
      auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(69LL)), dev, img, req));
      auto sz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
      auto bits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
      ben::ffi_free(req);
      auto emai = ben::ffi_alloc(static_cast<int64_t>(24LL));
      ben::ffi_memset(emai, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
      ben::ffi_write_i32(emai, static_cast<int64_t>(0LL), static_cast<int64_t>(1000072002LL));
      ben::ffi_write_i32(emai, static_cast<int64_t>(16LL), static_cast<int64_t>(512LL));
      auto mai = ben::ffi_alloc(static_cast<int64_t>(32LL));
      ben::ffi_memset(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
      ben::ffi_write_i32(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
      ben::ffi_write_i64(mai, static_cast<int64_t>(8LL), emai);
      ben::ffi_write_i64(mai, static_cast<int64_t>(16LL), sz);
      auto dm_type = vulkan__vk_find_mem_type(st, bits, static_cast<int64_t>(7LL));
      if (((dm_type == static_cast<int64_t>(0LL)) && (vulkan__vk_find_mem_type(st, bits, static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL)))) {
        dm_type = vulkan__vk_find_readback_mem(st, bits);
      }
      ben::ffi_write_i32(mai, static_cast<int64_t>(24LL), dm_type);
      if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), dev, mai, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
        auto mem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
        vulkan__w64(st, mem_s, mem);
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(70LL)), dev, img, mem, static_cast<int64_t>(0LL)));
        auto gfi = ben::ffi_alloc(static_cast<int64_t>(32LL));
        ben::ffi_memset(gfi, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
        ben::ffi_write_i32(gfi, static_cast<int64_t>(0LL), static_cast<int64_t>(1000074002LL));
        ben::ffi_write_i64(gfi, static_cast<int64_t>(16LL), mem);
        ben::ffi_write_i32(gfi, static_cast<int64_t>(24LL), static_cast<int64_t>(512LL));
        auto fdbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i32(fdbox, static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
        if ((ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(109LL)), dev, gfi, fdbox) == static_cast<int64_t>(0LL))) {
          auto fd = ben::ffi_read_i32(fdbox, static_cast<int64_t>(0LL));
          if ((fd >= static_cast<int64_t>(0LL))) {
            vulkan__w64(st, fd_s, fd);
            auto sub = ben::ffi_alloc(static_cast<int64_t>(16LL));
            ben::ffi_memset(sub, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
            ben::ffi_write_i32(sub, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
            auto lay = ben::ffi_alloc(static_cast<int64_t>(40LL));
            ben::ffi_memset(lay, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
            (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(110LL)), dev, img, sub, lay));
            auto rp = ben::ffi_read_i64(lay, static_cast<int64_t>(16LL));
            ben::ffi_free(lay);
            ben::ffi_free(sub);
            auto mbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
            ben::ffi_write_i64(mbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
            if ((ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(62LL)), dev, mem, static_cast<int64_t>(0LL), sz, static_cast<int64_t>(0LL), mbox) == static_cast<int64_t>(0LL))) {
              vulkan__w64(st, map_s, ben::ffi_read_i64(mbox, static_cast<int64_t>(0LL)));
            }
            ben::ffi_free(mbox);
            auto vci = ben::ffi_alloc(static_cast<int64_t>(80LL));
            ben::ffi_memset(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
            ben::ffi_write_i32(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL));
            ben::ffi_write_i64(vci, static_cast<int64_t>(24LL), img);
            ben::ffi_write_i32(vci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
            ben::ffi_write_i32(vci, static_cast<int64_t>(36LL), static_cast<int64_t>(44LL));
            ben::ffi_write_i32(vci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
            ben::ffi_write_i32(vci, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
            ben::ffi_write_i32(vci, static_cast<int64_t>(72LL), static_cast<int64_t>(1LL));
            if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(71LL)), dev, vci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
              auto view = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
              vulkan__w64(st, view_s, view);
              auto att_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
              ben::ffi_write_i64(att_box, static_cast<int64_t>(0LL), view);
              auto fci = ben::ffi_alloc(static_cast<int64_t>(64LL));
              ben::ffi_memset(fci, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
              ben::ffi_write_i32(fci, static_cast<int64_t>(0LL), static_cast<int64_t>(37LL));
              ben::ffi_write_i64(fci, static_cast<int64_t>(24LL), vulkan__r64(st, static_cast<int64_t>(10LL)));
              ben::ffi_write_i32(fci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
              ben::ffi_write_i64(fci, static_cast<int64_t>(40LL), att_box);
              ben::ffi_write_i32(fci, static_cast<int64_t>(48LL), w);
              ben::ffi_write_i32(fci, static_cast<int64_t>(52LL), h);
              ben::ffi_write_i32(fci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
              if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(73LL)), dev, fci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                vulkan__w64(st, fb_s, ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
                stride = rp;
              }
              ben::ffi_free(fci);
              ben::ffi_free(att_box);
            }
            ben::ffi_free(vci);
          }
        }
        ben::ffi_free(fdbox);
        ben::ffi_free(gfi);
      }
      ben::ffi_free(mai);
      ben::ffi_free(emai);
    }
    ben::ffi_free(ici);
    ben::ffi_free(emici);
    ben::ffi_free(obox);
  }
  BEN_TRACE_LINE(935);
  return stride;
}

void vulkan___vk_ensure_backdrop(int64_t st, int64_t dev, int64_t w, int64_t h) {
  BEN_TRACE_FN("vulkan___vk_ensure_backdrop", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 937);
  BEN_TRACE_LINE(938);
  {
    if ((vulkan__r64(st, static_cast<int64_t>(149LL)) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(72LL)), dev, vulkan__r64(st, static_cast<int64_t>(149LL)), static_cast<int64_t>(0LL)));
      vulkan__w64(st, static_cast<int64_t>(149LL), static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, static_cast<int64_t>(147LL)) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(68LL)), dev, vulkan__r64(st, static_cast<int64_t>(147LL)), static_cast<int64_t>(0LL)));
      vulkan__w64(st, static_cast<int64_t>(147LL), static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, static_cast<int64_t>(148LL)) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(61LL)), dev, vulkan__r64(st, static_cast<int64_t>(148LL)), static_cast<int64_t>(0LL)));
      vulkan__w64(st, static_cast<int64_t>(148LL), static_cast<int64_t>(0LL));
    }
    vulkan__w64(st, static_cast<int64_t>(152LL), static_cast<int64_t>(0LL));
    if ((((vulkan__r64(st, static_cast<int64_t>(144LL)) == static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(150LL)) == static_cast<int64_t>(0LL))) || (vulkan__r64(st, static_cast<int64_t>(151LL)) == static_cast<int64_t>(0LL)))) {
      return;
    }
    auto bw = (w / static_cast<int64_t>(2LL));
    if ((bw < static_cast<int64_t>(1LL))) {
      bw = static_cast<int64_t>(1LL);
    }
    auto bh = (h / static_cast<int64_t>(2LL));
    if ((bh < static_cast<int64_t>(1LL))) {
      bh = static_cast<int64_t>(1LL);
    }
    auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
    auto ici = ben::ffi_alloc(static_cast<int64_t>(88LL));
    ben::ffi_memset(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(88LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(24LL), static_cast<int64_t>(44LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(28LL), bw);
    ben::ffi_write_i32(ici, static_cast<int64_t>(32LL), bh);
    ben::ffi_write_i32(ici, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(44LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(56LL), static_cast<int64_t>(6LL));
    if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(67LL)), dev, ici, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
      auto bimg = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
      vulkan__w64(st, static_cast<int64_t>(147LL), bimg);
      auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(69LL)), dev, bimg, req));
      auto bsz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
      auto bbits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
      ben::ffi_free(req);
      auto mai = ben::ffi_alloc(static_cast<int64_t>(32LL));
      ben::ffi_memset(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
      ben::ffi_write_i32(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
      ben::ffi_write_i64(mai, static_cast<int64_t>(16LL), bsz);
      ben::ffi_write_i32(mai, static_cast<int64_t>(24LL), vulkan__vk_find_mem_type(st, bbits, static_cast<int64_t>(1LL)));
      if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), dev, mai, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
        auto bmem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
        vulkan__w64(st, static_cast<int64_t>(148LL), bmem);
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(70LL)), dev, bimg, bmem, static_cast<int64_t>(0LL)));
        auto vci = ben::ffi_alloc(static_cast<int64_t>(80LL));
        ben::ffi_memset(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL));
        ben::ffi_write_i64(vci, static_cast<int64_t>(24LL), bimg);
        ben::ffi_write_i32(vci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(36LL), static_cast<int64_t>(44LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(72LL), static_cast<int64_t>(1LL));
        if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(71LL)), dev, vci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
          auto bview = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
          vulkan__w64(st, static_cast<int64_t>(149LL), bview);
          auto bii = ben::ffi_alloc(static_cast<int64_t>(24LL));
          ben::ffi_write_i64(bii, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(151LL)));
          ben::ffi_write_i64(bii, static_cast<int64_t>(8LL), bview);
          ben::ffi_write_i32(bii, static_cast<int64_t>(16LL), static_cast<int64_t>(5LL));
          auto bwds = ben::ffi_alloc(static_cast<int64_t>(64LL));
          ben::ffi_memset(bwds, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
          ben::ffi_write_i32(bwds, static_cast<int64_t>(0LL), static_cast<int64_t>(35LL));
          ben::ffi_write_i64(bwds, static_cast<int64_t>(16LL), vulkan__r64(st, static_cast<int64_t>(150LL)));
          ben::ffi_write_i32(bwds, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
          ben::ffi_write_i32(bwds, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
          ben::ffi_write_i64(bwds, static_cast<int64_t>(40LL), bii);
          (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(94LL)), dev, static_cast<int64_t>(1LL), bwds, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
          ben::ffi_free(bwds);
          ben::ffi_free(bii);
        }
        ben::ffi_free(vci);
      }
      ben::ffi_free(mai);
    }
    ben::ffi_free(ici);
    ben::ffi_free(obox);
  }
}

bool vulkan__vk_ensure_target(int64_t st, int64_t w, int64_t h) {
  BEN_TRACE_FN("vulkan__vk_ensure_target", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1018);
  BEN_TRACE_LINE(1019);
  if ((((vulkan__r64(st, static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL)) || (w <= static_cast<int64_t>(0LL))) || (h <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(1021);
  if ((((vulkan__r64(st, static_cast<int64_t>(22LL)) == w) && (vulkan__r64(st, static_cast<int64_t>(23LL)) == h)) && (vulkan__r64(st, static_cast<int64_t>(21LL)) != static_cast<int64_t>(0LL)))) {
    return true;
  }
  BEN_TRACE_LINE(1023);
  auto dev = vulkan__r64(st, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(1024);
  auto ok = false;
  BEN_TRACE_LINE(1025);
  vulkan__w64(st, static_cast<int64_t>(111LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1026);
  vulkan__w64(st, static_cast<int64_t>(113LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1027);
  vulkan___vk_destroy_dmabuf_slot(st, dev, static_cast<int64_t>(18LL), static_cast<int64_t>(19LL), static_cast<int64_t>(20LL), static_cast<int64_t>(21LL), static_cast<int64_t>(112LL), static_cast<int64_t>(114LL));
  BEN_TRACE_LINE(1028);
  vulkan___vk_destroy_dmabuf_slot(st, dev, static_cast<int64_t>(115LL), static_cast<int64_t>(116LL), static_cast<int64_t>(117LL), static_cast<int64_t>(118LL), static_cast<int64_t>(119LL), static_cast<int64_t>(120LL));
  BEN_TRACE_LINE(1029);
  {
    if ((vulkan__r64(st, static_cast<int64_t>(24LL)) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(64LL)), dev, vulkan__r64(st, static_cast<int64_t>(24LL)), static_cast<int64_t>(0LL)));
      vulkan__w64(st, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
    }
    if ((vulkan__r64(st, static_cast<int64_t>(25LL)) != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(61LL)), dev, vulkan__r64(st, static_cast<int64_t>(25LL)), static_cast<int64_t>(0LL)));
      vulkan__w64(st, static_cast<int64_t>(25LL), static_cast<int64_t>(0LL));
      vulkan__w64(st, static_cast<int64_t>(26LL), static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(1038);
  if (((vulkan__r64(st, static_cast<int64_t>(109LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(110LL)) != static_cast<int64_t>(0LL)))) {
    auto s0 = vulkan___vk_create_dmabuf_slot(st, dev, w, h, static_cast<int64_t>(18LL), static_cast<int64_t>(19LL), static_cast<int64_t>(20LL), static_cast<int64_t>(21LL), static_cast<int64_t>(112LL), static_cast<int64_t>(114LL));
    auto s1 = vulkan___vk_create_dmabuf_slot(st, dev, w, h, static_cast<int64_t>(115LL), static_cast<int64_t>(116LL), static_cast<int64_t>(117LL), static_cast<int64_t>(118LL), static_cast<int64_t>(119LL), static_cast<int64_t>(120LL));
    if (((((s0 > static_cast<int64_t>(0LL)) && (s0 == s1)) && (vulkan__r64(st, static_cast<int64_t>(21LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(118LL)) != static_cast<int64_t>(0LL)))) {
      vulkan__w64(st, static_cast<int64_t>(111LL), static_cast<int64_t>(1LL));
      vulkan__w64(st, static_cast<int64_t>(113LL), s0);
      vulkan__w64(st, static_cast<int64_t>(121LL), static_cast<int64_t>(0LL));
      vulkan__w64(st, static_cast<int64_t>(22LL), w);
      vulkan__w64(st, static_cast<int64_t>(23LL), h);
      vulkan___vk_ensure_backdrop(st, dev, w, h);
      return true;
    }
    vulkan___vk_destroy_dmabuf_slot(st, dev, static_cast<int64_t>(18LL), static_cast<int64_t>(19LL), static_cast<int64_t>(20LL), static_cast<int64_t>(21LL), static_cast<int64_t>(112LL), static_cast<int64_t>(114LL));
    vulkan___vk_destroy_dmabuf_slot(st, dev, static_cast<int64_t>(115LL), static_cast<int64_t>(116LL), static_cast<int64_t>(117LL), static_cast<int64_t>(118LL), static_cast<int64_t>(119LL), static_cast<int64_t>(120LL));
  }
  BEN_TRACE_LINE(1051);
  {
    auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
    auto ici = ben::ffi_alloc(static_cast<int64_t>(88LL));
    ben::ffi_memset(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(88LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(24LL), static_cast<int64_t>(44LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(28LL), w);
    ben::ffi_write_i32(ici, static_cast<int64_t>(32LL), h);
    ben::ffi_write_i32(ici, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(44LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(ici, static_cast<int64_t>(56LL), static_cast<int64_t>(17LL));
    if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(67LL)), dev, ici, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
      auto img = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
      vulkan__w64(st, static_cast<int64_t>(18LL), img);
      auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(69LL)), dev, img, req));
      auto sz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
      auto bits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
      ben::ffi_free(req);
      auto mai = ben::ffi_alloc(static_cast<int64_t>(32LL));
      ben::ffi_memset(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
      ben::ffi_write_i32(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
      ben::ffi_write_i64(mai, static_cast<int64_t>(16LL), sz);
      ben::ffi_write_i32(mai, static_cast<int64_t>(24LL), vulkan__vk_find_mem_type(st, bits, static_cast<int64_t>(1LL)));
      if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), dev, mai, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
        auto mem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
        vulkan__w64(st, static_cast<int64_t>(19LL), mem);
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(70LL)), dev, img, mem, static_cast<int64_t>(0LL)));
        auto vci = ben::ffi_alloc(static_cast<int64_t>(80LL));
        ben::ffi_memset(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL));
        ben::ffi_write_i64(vci, static_cast<int64_t>(24LL), img);
        ben::ffi_write_i32(vci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(36LL), static_cast<int64_t>(44LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(vci, static_cast<int64_t>(72LL), static_cast<int64_t>(1LL));
        if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(71LL)), dev, vci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
          auto view = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
          vulkan__w64(st, static_cast<int64_t>(20LL), view);
          auto att_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
          ben::ffi_write_i64(att_box, static_cast<int64_t>(0LL), view);
          auto fci = ben::ffi_alloc(static_cast<int64_t>(64LL));
          ben::ffi_memset(fci, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
          ben::ffi_write_i32(fci, static_cast<int64_t>(0LL), static_cast<int64_t>(37LL));
          ben::ffi_write_i64(fci, static_cast<int64_t>(24LL), vulkan__r64(st, static_cast<int64_t>(10LL)));
          ben::ffi_write_i32(fci, static_cast<int64_t>(32LL), static_cast<int64_t>(1LL));
          ben::ffi_write_i64(fci, static_cast<int64_t>(40LL), att_box);
          ben::ffi_write_i32(fci, static_cast<int64_t>(48LL), w);
          ben::ffi_write_i32(fci, static_cast<int64_t>(52LL), h);
          ben::ffi_write_i32(fci, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
          if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(73LL)), dev, fci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
            vulkan__w64(st, static_cast<int64_t>(21LL), ben::ffi_read_i64(obox, static_cast<int64_t>(0LL)));
            if (vulkan__vk_create_buf_mem(st, ((w * h) * static_cast<int64_t>(4LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(6LL), true, static_cast<int64_t>(24LL), static_cast<int64_t>(25LL), static_cast<int64_t>(26LL))) {
              vulkan__w64(st, static_cast<int64_t>(22LL), w);
              vulkan__w64(st, static_cast<int64_t>(23LL), h);
              vulkan___vk_ensure_backdrop(st, dev, w, h);
              ok = true;
            }
          }
          ben::ffi_free(fci);
          ben::ffi_free(att_box);
        }
        ben::ffi_free(vci);
      }
      ben::ffi_free(mai);
    }
    ben::ffi_free(ici);
    ben::ffi_free(obox);
  }
  BEN_TRACE_LINE(1118);
  return ok;
}

int64_t vulkan__vk_pack_glyph(int64_t st, int64_t cg) {
  BEN_TRACE_FN("vulkan__vk_pack_glyph", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1120);
  BEN_TRACE_LINE(1121);
  if (((cg == static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(35LL)) == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1123);
  auto bw = vulkan__r64(cg, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1124);
  auto rows = vulkan__r64(cg, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1125);
  auto ap = vulkan__r64(cg, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(1126);
  if ((((bw <= static_cast<int64_t>(0LL)) || (rows <= static_cast<int64_t>(0LL))) || (ap == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1128);
  auto axy = vulkan__r64(cg, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(1129);
  if ((axy < static_cast<int64_t>(0LL))) {
    auto px = vulkan__r64(st, static_cast<int64_t>(44LL));
    auto py = vulkan__r64(st, static_cast<int64_t>(45LL));
    auto rh = vulkan__r64(st, static_cast<int64_t>(46LL));
    if ((((px + bw) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(2048LL))) {
      px = static_cast<int64_t>(1LL);
      py += (rh + static_cast<int64_t>(1LL));
      rh = static_cast<int64_t>(0LL);
    }
    if ((((py + rows) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(2048LL))) {
      return (-static_cast<int64_t>(1LL));
    }
    auto ax = px;
    auto ay = py;
    vulkan__w64(st, static_cast<int64_t>(44LL), ((px + bw) + static_cast<int64_t>(1LL)));
    vulkan__w64(st, static_cast<int64_t>(45LL), py);
    if ((rows > rh)) {
      vulkan__w64(st, static_cast<int64_t>(46LL), rows);
    }
    auto stage = vulkan__r64(st, static_cast<int64_t>(35LL));
    {
      int64_t r = static_cast<int64_t>(0LL);
      while ((r < rows)) {
        ben::ffi_memcpy(((stage + ((ay + r) * static_cast<int64_t>(2048LL))) + ax), (ap + (r * bw)), bw);
        r += static_cast<int64_t>(1LL);
      }
    }
    axy = ((ax * static_cast<int64_t>(65536LL)) + ay);
    vulkan__w64(cg, static_cast<int64_t>(7LL), axy);
    vulkan__w64(st, static_cast<int64_t>(47LL), static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1154);
  return axy;
}

int64_t vulkan__vk_pack_icon(int64_t st, int64_t slot) {
  BEN_TRACE_FN("vulkan__vk_pack_icon", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1156);
  BEN_TRACE_LINE(1157);
  if ((((slot == static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(135LL)) == static_cast<int64_t>(0LL))) || (vulkan__r64(st, static_cast<int64_t>(128LL)) == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1159);
  auto axy = vulkan__r64(slot, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(1160);
  if ((axy >= static_cast<int64_t>(0LL))) {
    return axy;
  }
  BEN_TRACE_LINE(1162);
  auto px = vulkan__r64(slot, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1163);
  auto is_sym = (vulkan__r64(slot, static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1164);
  auto buf = vulkan__r64(slot, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1165);
  if (((((px <= static_cast<int64_t>(0LL)) || (px > static_cast<int64_t>(256LL))) || (buf == static_cast<int64_t>(0LL))) || (buf == (-static_cast<int64_t>(1LL))))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1167);
  auto pen_x = vulkan__r64(st, static_cast<int64_t>(137LL));
  BEN_TRACE_LINE(1168);
  auto pen_y = vulkan__r64(st, static_cast<int64_t>(138LL));
  BEN_TRACE_LINE(1169);
  auto rh = vulkan__r64(st, static_cast<int64_t>(139LL));
  BEN_TRACE_LINE(1170);
  if ((((pen_x + px) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(1024LL))) {
    pen_x = static_cast<int64_t>(1LL);
    pen_y += (rh + static_cast<int64_t>(1LL));
    rh = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1174);
  if ((((pen_y + px) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(1024LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1176);
  auto ax = pen_x;
  BEN_TRACE_LINE(1177);
  auto ay = pen_y;
  BEN_TRACE_LINE(1178);
  vulkan__w64(st, static_cast<int64_t>(137LL), ((pen_x + px) + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(1179);
  vulkan__w64(st, static_cast<int64_t>(138LL), pen_y);
  BEN_TRACE_LINE(1180);
  if ((px > rh)) {
    vulkan__w64(st, static_cast<int64_t>(139LL), px);
  }
  BEN_TRACE_LINE(1182);
  auto stage = vulkan__r64(st, static_cast<int64_t>(135LL));
  BEN_TRACE_LINE(1183);
  {
    int64_t y = static_cast<int64_t>(0LL);
    while ((y < px)) {
      int64_t x = static_cast<int64_t>(0LL);
      auto dst_row = (stage + ((((ay + y) * static_cast<int64_t>(1024LL)) + ax) * static_cast<int64_t>(4LL)));
      while ((x < px)) {
        auto sp = ben::ffi_read_u32(buf, (((y * px) + x) * static_cast<int64_t>(4LL)));
        auto sa = ((sp / static_cast<int64_t>(16777216LL)) % static_cast<int64_t>(256LL));
        int64_t out_px = static_cast<int64_t>(0LL);
        if ((sa > static_cast<int64_t>(0LL))) {
          if (is_sym) {
            out_px = ((sa * static_cast<int64_t>(16777216LL)) + static_cast<int64_t>(16777215LL));
          } else {
            auto sr = ((sp / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL));
            auto sg = ((sp / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL));
            auto sb = (sp % static_cast<int64_t>(256LL));
            if ((sa < static_cast<int64_t>(255LL))) {
              sr = ((sr * static_cast<int64_t>(255LL)) / sa);
              sg = ((sg * static_cast<int64_t>(255LL)) / sa);
              sb = ((sb * static_cast<int64_t>(255LL)) / sa);
              if ((sr > static_cast<int64_t>(255LL))) {
                sr = static_cast<int64_t>(255LL);
              }
              if ((sg > static_cast<int64_t>(255LL))) {
                sg = static_cast<int64_t>(255LL);
              }
              if ((sb > static_cast<int64_t>(255LL))) {
                sb = static_cast<int64_t>(255LL);
              }
            }
            out_px = ((((sa * static_cast<int64_t>(16777216LL)) + (sr * static_cast<int64_t>(65536LL))) + (sg * static_cast<int64_t>(256LL))) + sb);
          }
        }
        ben::ffi_write_i32(dst_row, (x * static_cast<int64_t>(4LL)), out_px);
        x += static_cast<int64_t>(1LL);
      }
      y += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(1213);
  axy = ((ax * static_cast<int64_t>(65536LL)) + ay);
  BEN_TRACE_LINE(1214);
  vulkan__w64(slot, static_cast<int64_t>(4LL), axy);
  BEN_TRACE_LINE(1215);
  vulkan__w64(st, static_cast<int64_t>(140LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1216);
  return axy;
}

int64_t vulkan__vk_pack_image(int64_t st, int64_t slot) {
  BEN_TRACE_FN("vulkan__vk_pack_image", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1218);
  BEN_TRACE_LINE(1219);
  if ((((slot == static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(135LL)) == static_cast<int64_t>(0LL))) || (vulkan__r64(st, static_cast<int64_t>(128LL)) == static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1221);
  auto axy = vulkan__r64(slot, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(1222);
  if ((axy >= static_cast<int64_t>(0LL))) {
    return axy;
  }
  BEN_TRACE_LINE(1224);
  auto iw = vulkan__r64(slot, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1225);
  auto ih = vulkan__r64(slot, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1226);
  auto buf = vulkan__r64(slot, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1227);
  if (((((((iw <= static_cast<int64_t>(0LL)) || (ih <= static_cast<int64_t>(0LL))) || (iw > static_cast<int64_t>(256LL))) || (ih > static_cast<int64_t>(256LL))) || (buf == static_cast<int64_t>(0LL))) || (buf == (-static_cast<int64_t>(1LL))))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1229);
  auto pen_x = vulkan__r64(st, static_cast<int64_t>(137LL));
  BEN_TRACE_LINE(1230);
  auto pen_y = vulkan__r64(st, static_cast<int64_t>(138LL));
  BEN_TRACE_LINE(1231);
  auto rh = vulkan__r64(st, static_cast<int64_t>(139LL));
  BEN_TRACE_LINE(1232);
  if ((((pen_x + iw) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(1024LL))) {
    pen_x = static_cast<int64_t>(1LL);
    pen_y += (rh + static_cast<int64_t>(1LL));
    rh = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1236);
  if ((((pen_y + ih) + static_cast<int64_t>(1LL)) >= static_cast<int64_t>(1024LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(1238);
  auto ax = pen_x;
  BEN_TRACE_LINE(1239);
  auto ay = pen_y;
  BEN_TRACE_LINE(1240);
  vulkan__w64(st, static_cast<int64_t>(137LL), ((pen_x + iw) + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(1241);
  vulkan__w64(st, static_cast<int64_t>(138LL), pen_y);
  BEN_TRACE_LINE(1242);
  if ((ih > rh)) {
    vulkan__w64(st, static_cast<int64_t>(139LL), ih);
  }
  BEN_TRACE_LINE(1244);
  auto stage = vulkan__r64(st, static_cast<int64_t>(135LL));
  BEN_TRACE_LINE(1245);
  {
    int64_t y = static_cast<int64_t>(0LL);
    while ((y < ih)) {
      ben::ffi_memcpy((stage + ((((ay + y) * static_cast<int64_t>(1024LL)) + ax) * static_cast<int64_t>(4LL))), (buf + ((y * iw) * static_cast<int64_t>(4LL))), (iw * static_cast<int64_t>(4LL)));
      y += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(1250);
  axy = ((ax * static_cast<int64_t>(65536LL)) + ay);
  BEN_TRACE_LINE(1251);
  vulkan__w64(slot, static_cast<int64_t>(4LL), axy);
  BEN_TRACE_LINE(1252);
  vulkan__w64(st, static_cast<int64_t>(140LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1253);
  return axy;
}

bool vulkan__vk_render_scene(int64_t w, int64_t h, int64_t quads_ptr, int64_t nq, int64_t glyphs_ptr, int64_t ng, int64_t runs_ptr, int64_t nr, int64_t dst_pixels) {
  BEN_TRACE_FN("vulkan__vk_render_scene", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1255);
  BEN_TRACE_LINE(1256);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1257);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1258);
  auto ok = false;
  BEN_TRACE_LINE(1259);
  if (((((vulkan__vk_ensure_ready_locked(st) && (vulkan__r64(st, static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) && vulkan__vk_ensure_target(st, w, h)) && ((dst_pixels != static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(111LL)) != static_cast<int64_t>(0LL))))) {
    auto cmd = vulkan__r64(st, static_cast<int64_t>(9LL));
    {
      if (((nq > static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(17LL)) != static_cast<int64_t>(0LL)))) {
        ben::ffi_memcpy(vulkan__r64(st, static_cast<int64_t>(17LL)), quads_ptr, (nq * static_cast<int64_t>(80LL)));
      }
      if (((ng > static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(43LL)) != static_cast<int64_t>(0LL)))) {
        ben::ffi_memcpy(vulkan__r64(st, static_cast<int64_t>(43LL)), glyphs_ptr, (ng * static_cast<int64_t>(64LL)));
      }
      (void)(ben::ffi_call2(vulkan__r64(st, static_cast<int64_t>(75LL)), cmd, static_cast<int64_t>(0LL)));
      auto bi = ben::ffi_alloc(static_cast<int64_t>(32LL));
      ben::ffi_memset(bi, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
      ben::ffi_write_i32(bi, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL));
      ben::ffi_write_i32(bi, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
      (void)(ben::ffi_call2(vulkan__r64(st, static_cast<int64_t>(76LL)), cmd, bi));
      ben::ffi_free(bi);
      if (((vulkan__r64(st, static_cast<int64_t>(47LL)) != static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(48LL)) == static_cast<int64_t>(0LL)))) {
        int64_t old_lay = static_cast<int64_t>(0LL);
        int64_t src_st = static_cast<int64_t>(1LL);
        int64_t src_acc = static_cast<int64_t>(0LL);
        if ((vulkan__r64(st, static_cast<int64_t>(48LL)) != static_cast<int64_t>(0LL))) {
          old_lay = static_cast<int64_t>(5LL);
          src_st = static_cast<int64_t>(128LL);
          src_acc = static_cast<int64_t>(32LL);
        }
        auto b1 = ben::ffi_alloc(static_cast<int64_t>(72LL));
        ben::ffi_memset(b1, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(0LL), static_cast<int64_t>(45LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(16LL), src_acc);
        ben::ffi_write_i32(b1, static_cast<int64_t>(20LL), static_cast<int64_t>(4096LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(24LL), old_lay);
        ben::ffi_write_i32(b1, static_cast<int64_t>(28LL), static_cast<int64_t>(7LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(32LL), (-static_cast<int64_t>(1LL)));
        ben::ffi_write_i32(b1, static_cast<int64_t>(36LL), (-static_cast<int64_t>(1LL)));
        ben::ffi_write_i64(b1, static_cast<int64_t>(40LL), vulkan__r64(st, static_cast<int64_t>(29LL)));
        ben::ffi_write_i32(b1, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, src_st, static_cast<int64_t>(4096LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), b1));
        auto ch = ((vulkan__r64(st, static_cast<int64_t>(45LL)) + vulkan__r64(st, static_cast<int64_t>(46LL))) + static_cast<int64_t>(2LL));
        if ((ch < static_cast<int64_t>(16LL))) {
          ch = static_cast<int64_t>(16LL);
        }
        if ((ch > static_cast<int64_t>(2048LL))) {
          ch = static_cast<int64_t>(2048LL);
        }
        auto areg = ben::ffi_alloc(static_cast<int64_t>(56LL));
        ben::ffi_memset(areg, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
        ben::ffi_write_i32(areg, static_cast<int64_t>(8LL), static_cast<int64_t>(2048LL));
        ben::ffi_write_i32(areg, static_cast<int64_t>(12LL), ch);
        ben::ffi_write_i32(areg, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(areg, static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(areg, static_cast<int64_t>(44LL), static_cast<int64_t>(2048LL));
        ben::ffi_write_i32(areg, static_cast<int64_t>(48LL), ch);
        ben::ffi_write_i32(areg, static_cast<int64_t>(52LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(104LL)), cmd, vulkan__r64(st, static_cast<int64_t>(33LL)), vulkan__r64(st, static_cast<int64_t>(29LL)), static_cast<int64_t>(7LL), static_cast<int64_t>(1LL), areg));
        ben::ffi_write_i32(b1, static_cast<int64_t>(16LL), static_cast<int64_t>(4096LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(20LL), static_cast<int64_t>(32LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(24LL), static_cast<int64_t>(7LL));
        ben::ffi_write_i32(b1, static_cast<int64_t>(28LL), static_cast<int64_t>(5LL));
        (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, static_cast<int64_t>(4096LL), static_cast<int64_t>(128LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), b1));
        ben::ffi_free(areg);
        ben::ffi_free(b1);
        vulkan__w64(st, static_cast<int64_t>(47LL), static_cast<int64_t>(0LL));
        vulkan__w64(st, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
      }
      if (((vulkan__r64(st, static_cast<int64_t>(128LL)) != static_cast<int64_t>(0LL)) && ((vulkan__r64(st, static_cast<int64_t>(140LL)) != static_cast<int64_t>(0LL)) || (vulkan__r64(st, static_cast<int64_t>(141LL)) == static_cast<int64_t>(0LL))))) {
        int64_t iold = static_cast<int64_t>(0LL);
        int64_t isrc_st = static_cast<int64_t>(1LL);
        int64_t isrc_acc = static_cast<int64_t>(0LL);
        if ((vulkan__r64(st, static_cast<int64_t>(141LL)) != static_cast<int64_t>(0LL))) {
          iold = static_cast<int64_t>(5LL);
          isrc_st = static_cast<int64_t>(128LL);
          isrc_acc = static_cast<int64_t>(32LL);
        }
        auto ib1 = ben::ffi_alloc(static_cast<int64_t>(72LL));
        ben::ffi_memset(ib1, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(0LL), static_cast<int64_t>(45LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(16LL), isrc_acc);
        ben::ffi_write_i32(ib1, static_cast<int64_t>(20LL), static_cast<int64_t>(4096LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(24LL), iold);
        ben::ffi_write_i32(ib1, static_cast<int64_t>(28LL), static_cast<int64_t>(7LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(32LL), (-static_cast<int64_t>(1LL)));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(36LL), (-static_cast<int64_t>(1LL)));
        ben::ffi_write_i64(ib1, static_cast<int64_t>(40LL), vulkan__r64(st, static_cast<int64_t>(130LL)));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, isrc_st, static_cast<int64_t>(4096LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ib1));
        auto ich = ((vulkan__r64(st, static_cast<int64_t>(138LL)) + vulkan__r64(st, static_cast<int64_t>(139LL))) + static_cast<int64_t>(2LL));
        if ((ich < static_cast<int64_t>(16LL))) {
          ich = static_cast<int64_t>(16LL);
        }
        if ((ich > static_cast<int64_t>(1024LL))) {
          ich = static_cast<int64_t>(1024LL);
        }
        auto icr = ben::ffi_alloc(static_cast<int64_t>(56LL));
        ben::ffi_memset(icr, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
        ben::ffi_write_i32(icr, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(icr, static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(icr, static_cast<int64_t>(44LL), static_cast<int64_t>(1024LL));
        ben::ffi_write_i32(icr, static_cast<int64_t>(48LL), ich);
        ben::ffi_write_i32(icr, static_cast<int64_t>(52LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(104LL)), cmd, vulkan__r64(st, static_cast<int64_t>(133LL)), vulkan__r64(st, static_cast<int64_t>(130LL)), static_cast<int64_t>(7LL), static_cast<int64_t>(1LL), icr));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(16LL), static_cast<int64_t>(4096LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(20LL), static_cast<int64_t>(32LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(24LL), static_cast<int64_t>(7LL));
        ben::ffi_write_i32(ib1, static_cast<int64_t>(28LL), static_cast<int64_t>(5LL));
        (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, static_cast<int64_t>(4096LL), static_cast<int64_t>(128LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ib1));
        ben::ffi_free(icr);
        ben::ffi_free(ib1);
        vulkan__w64(st, static_cast<int64_t>(140LL), static_cast<int64_t>(0LL));
        vulkan__w64(st, static_cast<int64_t>(141LL), static_cast<int64_t>(1LL));
      }
      auto cv = ben::ffi_alloc(static_cast<int64_t>(16LL));
      ben::ffi_write_f32(cv, static_cast<int64_t>(0LL), 0.105882);
      ben::ffi_write_f32(cv, static_cast<int64_t>(4LL), 0.105882);
      ben::ffi_write_f32(cv, static_cast<int64_t>(8LL), 0.113725);
      ben::ffi_write_f32(cv, static_cast<int64_t>(12LL), 1.0);
      auto rbi = ben::ffi_alloc(static_cast<int64_t>(64LL));
      ben::ffi_memset(rbi, static_cast<int64_t>(0LL), static_cast<int64_t>(64LL));
      ben::ffi_write_i32(rbi, static_cast<int64_t>(0LL), static_cast<int64_t>(43LL));
      ben::ffi_write_i64(rbi, static_cast<int64_t>(16LL), vulkan__r64(st, static_cast<int64_t>(10LL)));
      auto active_fb = vulkan__r64(st, static_cast<int64_t>(21LL));
      auto active_img = vulkan__r64(st, static_cast<int64_t>(18LL));
      if ((((vulkan__r64(st, static_cast<int64_t>(111LL)) != static_cast<int64_t>(0LL)) && (dst_pixels == static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(121LL)) == static_cast<int64_t>(1LL)))) {
        active_fb = vulkan__r64(st, static_cast<int64_t>(118LL));
        active_img = vulkan__r64(st, static_cast<int64_t>(115LL));
      }
      ben::ffi_write_i64(rbi, static_cast<int64_t>(24LL), active_fb);
      ben::ffi_write_i32(rbi, static_cast<int64_t>(40LL), w);
      ben::ffi_write_i32(rbi, static_cast<int64_t>(44LL), h);
      ben::ffi_write_i32(rbi, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
      ben::ffi_write_i64(rbi, static_cast<int64_t>(56LL), cv);
      (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(78LL)), cmd, rbi, static_cast<int64_t>(0LL)));
      auto vp = ben::ffi_alloc(static_cast<int64_t>(24LL));
      ben::ffi_memset(vp, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
      auto wf = static_cast<double>(static_cast<int32_t>(w));
      auto hf = static_cast<double>(static_cast<int32_t>(h));
      ben::ffi_write_f32(vp, static_cast<int64_t>(8LL), wf);
      ben::ffi_write_f32(vp, static_cast<int64_t>(12LL), hf);
      ben::ffi_write_f32(vp, static_cast<int64_t>(20LL), 1.0);
      auto sc = ben::ffi_alloc(static_cast<int64_t>(16LL));
      ben::ffi_memset(sc, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
      ben::ffi_write_i32(sc, static_cast<int64_t>(8LL), w);
      ben::ffi_write_i32(sc, static_cast<int64_t>(12LL), h);
      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(81LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vp));
      (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(82LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), sc));
      auto push = ben::ffi_alloc(static_cast<int64_t>(8LL));
      ben::ffi_write_f32(push, static_cast<int64_t>(0LL), wf);
      ben::ffi_write_f32(push, static_cast<int64_t>(4LL), hf);
      auto vb_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
      auto off_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
      ben::ffi_write_i64(off_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      auto ds_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
      ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(38LL)));
      int64_t mode = (-static_cast<int64_t>(1LL));
      int64_t ri = static_cast<int64_t>(0LL);
      while ((ri < nr)) {
        auto is_g = ben::ffi_read_u32(runs_ptr, (ri * static_cast<int64_t>(12LL)));
        auto roff = ben::ffi_read_u32(runs_ptr, ((ri * static_cast<int64_t>(12LL)) + static_cast<int64_t>(4LL)));
        auto rcnt = ben::ffi_read_u32(runs_ptr, ((ri * static_cast<int64_t>(12LL)) + static_cast<int64_t>(8LL)));
        if ((rcnt > static_cast<int64_t>(0LL))) {
          if ((is_g == static_cast<int64_t>(0LL))) {
            if ((roff < nq)) {
              auto cnt = rcnt;
              if (((roff + cnt) > nq)) {
                cnt = (nq - roff);
              }
              if ((mode != static_cast<int64_t>(0LL))) {
                (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(80LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(12LL))));
                (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(83LL)), cmd, vulkan__r64(st, static_cast<int64_t>(11LL)), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), push));
                ben::ffi_write_i64(vb_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(15LL)));
                (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(84LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vb_box, off_box));
                mode = static_cast<int64_t>(0LL);
              }
              (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(102LL)), cmd, static_cast<int64_t>(6LL), cnt, static_cast<int64_t>(0LL), roff));
            }
          } else {
            if ((is_g == static_cast<int64_t>(1LL))) {
              if ((roff < ng)) {
                auto cnt = rcnt;
                if (((roff + cnt) > ng)) {
                  cnt = (ng - roff);
                }
                if ((mode != static_cast<int64_t>(1LL))) {
                  (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(80LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(40LL))));
                  (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(83LL)), cmd, vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), push));
                  (void)(ben::ffi_call8(vulkan__r64(st, static_cast<int64_t>(97LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ds_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                  ben::ffi_write_i64(vb_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(41LL)));
                  (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(84LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vb_box, off_box));
                  mode = static_cast<int64_t>(1LL);
                }
                (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(102LL)), cmd, static_cast<int64_t>(6LL), cnt, static_cast<int64_t>(0LL), roff));
              }
            } else {
              if (((is_g == static_cast<int64_t>(2LL)) && (vulkan__r64(st, static_cast<int64_t>(128LL)) != static_cast<int64_t>(0LL)))) {
                if ((roff < ng)) {
                  auto cnt = rcnt;
                  if (((roff + cnt) > ng)) {
                    cnt = (ng - roff);
                  }
                  if ((mode != static_cast<int64_t>(2LL))) {
                    (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(80LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(129LL))));
                    (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(83LL)), cmd, vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), push));
                    ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(136LL)));
                    (void)(ben::ffi_call8(vulkan__r64(st, static_cast<int64_t>(97LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ds_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                    ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(38LL)));
                    ben::ffi_write_i64(vb_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(41LL)));
                    (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(84LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vb_box, off_box));
                    mode = static_cast<int64_t>(2LL);
                  }
                  (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(102LL)), cmd, static_cast<int64_t>(6LL), cnt, static_cast<int64_t>(0LL), roff));
                }
              } else {
                if ((((is_g == static_cast<int64_t>(3LL)) && (vulkan__r64(st, static_cast<int64_t>(144LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(st, static_cast<int64_t>(147LL)) != static_cast<int64_t>(0LL)))) {
                  if ((roff < nq)) {
                    auto cnt = rcnt;
                    if (((roff + cnt) > nq)) {
                      cnt = (nq - roff);
                    }
                    (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(79LL)), cmd));
                    int64_t bold_lay = static_cast<int64_t>(0LL);
                    int64_t bsrc_st = static_cast<int64_t>(1LL);
                    int64_t bsrc_acc = static_cast<int64_t>(0LL);
                    if ((vulkan__r64(st, static_cast<int64_t>(152LL)) != static_cast<int64_t>(0LL))) {
                      bold_lay = static_cast<int64_t>(5LL);
                      bsrc_st = static_cast<int64_t>(128LL);
                      bsrc_acc = static_cast<int64_t>(32LL);
                    }
                    auto bb = ben::ffi_alloc(static_cast<int64_t>(72LL));
                    ben::ffi_memset(bb, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(0LL), static_cast<int64_t>(45LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(16LL), bsrc_acc);
                    ben::ffi_write_i32(bb, static_cast<int64_t>(20LL), static_cast<int64_t>(4096LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(24LL), bold_lay);
                    ben::ffi_write_i32(bb, static_cast<int64_t>(28LL), static_cast<int64_t>(7LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(32LL), (-static_cast<int64_t>(1LL)));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(36LL), (-static_cast<int64_t>(1LL)));
                    ben::ffi_write_i64(bb, static_cast<int64_t>(40LL), vulkan__r64(st, static_cast<int64_t>(147LL)));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(48LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(56LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(64LL), static_cast<int64_t>(1LL));
                    (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, bsrc_st, static_cast<int64_t>(4096LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), bb));
                    auto bw = (w / static_cast<int64_t>(2LL));
                    if ((bw < static_cast<int64_t>(1LL))) {
                      bw = static_cast<int64_t>(1LL);
                    }
                    auto bh = (h / static_cast<int64_t>(2LL));
                    if ((bh < static_cast<int64_t>(1LL))) {
                      bh = static_cast<int64_t>(1LL);
                    }
                    auto blt = ben::ffi_alloc(static_cast<int64_t>(80LL));
                    ben::ffi_memset(blt, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(12LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(28LL), w);
                    ben::ffi_write_i32(blt, static_cast<int64_t>(32LL), h);
                    ben::ffi_write_i32(blt, static_cast<int64_t>(36LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(52LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i32(blt, static_cast<int64_t>(68LL), bw);
                    ben::ffi_write_i32(blt, static_cast<int64_t>(72LL), bh);
                    ben::ffi_write_i32(blt, static_cast<int64_t>(76LL), static_cast<int64_t>(1LL));
                    (void)(ben::ffi_call8(vulkan__r64(st, static_cast<int64_t>(142LL)), cmd, active_img, static_cast<int64_t>(6LL), vulkan__r64(st, static_cast<int64_t>(147LL)), static_cast<int64_t>(7LL), static_cast<int64_t>(1LL), blt, static_cast<int64_t>(1LL)));
                    ben::ffi_free(blt);
                    ben::ffi_write_i32(bb, static_cast<int64_t>(16LL), static_cast<int64_t>(4096LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(20LL), static_cast<int64_t>(32LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(24LL), static_cast<int64_t>(7LL));
                    ben::ffi_write_i32(bb, static_cast<int64_t>(28LL), static_cast<int64_t>(5LL));
                    (void)(ben::ffi_call10(vulkan__r64(st, static_cast<int64_t>(105LL)), cmd, static_cast<int64_t>(4096LL), static_cast<int64_t>(128LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), bb));
                    ben::ffi_free(bb);
                    vulkan__w64(st, static_cast<int64_t>(152LL), static_cast<int64_t>(1LL));
                    ben::ffi_write_i64(rbi, static_cast<int64_t>(16LL), vulkan__r64(st, static_cast<int64_t>(143LL)));
                    ben::ffi_write_i32(rbi, static_cast<int64_t>(48LL), static_cast<int64_t>(0LL));
                    ben::ffi_write_i64(rbi, static_cast<int64_t>(56LL), static_cast<int64_t>(0LL));
                    (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(78LL)), cmd, rbi, static_cast<int64_t>(0LL)));
                    (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(81LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vp));
                    (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(82LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), sc));
                    (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(80LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(145LL))));
                    (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(83LL)), cmd, vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(17LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), push));
                    ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(150LL)));
                    (void)(ben::ffi_call8(vulkan__r64(st, static_cast<int64_t>(97LL)), cmd, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(39LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ds_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                    ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(38LL)));
                    ben::ffi_write_i64(vb_box, static_cast<int64_t>(0LL), vulkan__r64(st, static_cast<int64_t>(15LL)));
                    (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(84LL)), cmd, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), vb_box, off_box));
                    mode = static_cast<int64_t>(3LL);
                    (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(102LL)), cmd, static_cast<int64_t>(6LL), cnt, static_cast<int64_t>(0LL), roff));
                  }
                }
              }
            }
          }
        }
        ri += static_cast<int64_t>(1LL);
      }
      (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(79LL)), cmd));
      auto reg = ben::ffi_alloc(static_cast<int64_t>(56LL));
      if ((vulkan__r64(st, static_cast<int64_t>(111LL)) == static_cast<int64_t>(0LL))) {
        ben::ffi_memset(reg, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
        ben::ffi_write_i32(reg, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(reg, static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(reg, static_cast<int64_t>(44LL), w);
        ben::ffi_write_i32(reg, static_cast<int64_t>(48LL), h);
        ben::ffi_write_i32(reg, static_cast<int64_t>(52LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(103LL)), cmd, vulkan__r64(st, static_cast<int64_t>(18LL)), static_cast<int64_t>(6LL), vulkan__r64(st, static_cast<int64_t>(24LL)), static_cast<int64_t>(1LL), reg));
      }
      (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(77LL)), cmd));
      auto cb_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
      ben::ffi_write_i64(cb_box, static_cast<int64_t>(0LL), cmd);
      auto si = ben::ffi_alloc(static_cast<int64_t>(72LL));
      ben::ffi_memset(si, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
      ben::ffi_write_i32(si, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL));
      ben::ffi_write_i32(si, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
      ben::ffi_write_i64(si, static_cast<int64_t>(48LL), cb_box);
      if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(107LL)), vulkan__r64(st, static_cast<int64_t>(7LL)), static_cast<int64_t>(1LL), si, static_cast<int64_t>(0LL)) == static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(108LL)), vulkan__r64(st, static_cast<int64_t>(7LL))));
        if ((dst_pixels != static_cast<int64_t>(0LL))) {
          if ((vulkan__r64(st, static_cast<int64_t>(111LL)) != static_cast<int64_t>(0LL))) {
            auto mp = vulkan__r64(st, static_cast<int64_t>(114LL));
            auto rp = vulkan__r64(st, static_cast<int64_t>(113LL));
            if (((mp != static_cast<int64_t>(0LL)) && (rp > static_cast<int64_t>(0LL)))) {
              int64_t ry = static_cast<int64_t>(0LL);
              auto row_b = (w * static_cast<int64_t>(4LL));
              while ((ry < h)) {
                ben::ffi_memcpy((dst_pixels + (ry * row_b)), (mp + (ry * rp)), row_b);
                ry += static_cast<int64_t>(1LL);
              }
            }
          } else {
            ben::ffi_memcpy(dst_pixels, vulkan__r64(st, static_cast<int64_t>(26LL)), ((w * h) * static_cast<int64_t>(4LL)));
          }
        }
        ok = true;
      }
      ben::ffi_free(si);
      ben::ffi_free(cb_box);
      ben::ffi_free(reg);
      ben::ffi_free(ds_box);
      ben::ffi_free(off_box);
      ben::ffi_free(vb_box);
      ben::ffi_free(push);
      ben::ffi_free(sc);
      ben::ffi_free(vp);
      ben::ffi_free(rbi);
      ben::ffi_free(cv);
    }
  }
  BEN_TRACE_LINE(1568);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(1569);
  return ok;
}

ben::String vulkan__gpu_device_name() {
  BEN_TRACE_FN("vulkan__gpu_device_name", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1571);
  BEN_TRACE_LINE(1572);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1573);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1574);
  (void)(vulkan__vk_ensure_ready_locked(st));
  BEN_TRACE_LINE(1575);
  auto name = ben::String("");
  BEN_TRACE_LINE(1576);
  {
    name = ben::ffi_read_cstr(vulkan__r64(st, static_cast<int64_t>(50LL)));
  }
  BEN_TRACE_LINE(1578);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(1579);
  return name;
}

int64_t vulkan__gpu_buffer_new(int64_t count) {
  BEN_TRACE_FN("vulkan__gpu_buffer_new", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1584);
  BEN_TRACE_LINE(1585);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1586);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1587);
  int64_t res = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1588);
  if ((vulkan__vk_ensure_ready_locked(st) && (count > static_cast<int64_t>(0LL)))) {
    int64_t idx = (-static_cast<int64_t>(1LL));
    int64_t si = static_cast<int64_t>(0LL);
    while ((si < static_cast<int64_t>(64LL))) {
      auto cand = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (si * static_cast<int64_t>(32LL)));
      if ((vulkan__r64(cand, static_cast<int64_t>(0LL)) == static_cast<int64_t>(0LL))) {
        idx = si;
        break;
      }
      si += static_cast<int64_t>(1LL);
    }
    if ((idx >= static_cast<int64_t>(0LL))) {
      auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (idx * static_cast<int64_t>(32LL)));
      auto bytes = (count * static_cast<int64_t>(4LL));
      {
        auto bci = ben::ffi_alloc(static_cast<int64_t>(56LL));
        ben::ffi_memset(bci, static_cast<int64_t>(0LL), static_cast<int64_t>(56LL));
        ben::ffi_write_i32(bci, static_cast<int64_t>(0LL), static_cast<int64_t>(12LL));
        ben::ffi_write_i64(bci, static_cast<int64_t>(24LL), bytes);
        ben::ffi_write_i32(bci, static_cast<int64_t>(32LL), static_cast<int64_t>(32LL));
        auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
        if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(63LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), bci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
          auto buf = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
          auto req = ben::ffi_alloc(static_cast<int64_t>(24LL));
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(65LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), buf, req));
          auto rsz = ben::ffi_read_i64(req, static_cast<int64_t>(0LL));
          auto rbits = ben::ffi_read_u32(req, static_cast<int64_t>(16LL));
          ben::ffi_free(req);
          auto mai = ben::ffi_alloc(static_cast<int64_t>(32LL));
          ben::ffi_memset(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
          ben::ffi_write_i32(mai, static_cast<int64_t>(0LL), static_cast<int64_t>(5LL));
          ben::ffi_write_i64(mai, static_cast<int64_t>(16LL), rsz);
          ben::ffi_write_i32(mai, static_cast<int64_t>(24LL), vulkan__vk_find_mem_type(st, rbits, static_cast<int64_t>(6LL)));
          if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(60LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), mai, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
            auto mem = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
            (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(66LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), buf, mem, static_cast<int64_t>(0LL)));
            (void)(ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(62LL)), vulkan__r64(st, static_cast<int64_t>(6LL)), mem, static_cast<int64_t>(0LL), rsz, static_cast<int64_t>(0LL), obox));
            auto mp = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
            if ((mp != static_cast<int64_t>(0LL))) {
              ben::ffi_memset(mp, static_cast<int64_t>(0LL), bytes);
            }
            vulkan__w64(cb, static_cast<int64_t>(0LL), buf);
            vulkan__w64(cb, static_cast<int64_t>(1LL), mem);
            vulkan__w64(cb, static_cast<int64_t>(2LL), mp);
            vulkan__w64(cb, static_cast<int64_t>(3LL), count);
            if ((idx >= vulkan__r64(st, static_cast<int64_t>(52LL)))) {
              vulkan__w64(st, static_cast<int64_t>(52LL), (idx + static_cast<int64_t>(1LL)));
            }
            res = idx;
          }
          ben::ffi_free(mai);
        }
        ben::ffi_free(obox);
        ben::ffi_free(bci);
      }
    }
  }
  BEN_TRACE_LINE(1637);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(1638);
  return res;
}

void vulkan__gpu_buffer_free(int64_t id) {
  BEN_TRACE_FN("vulkan__gpu_buffer_free", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1640);
  BEN_TRACE_LINE(1641);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1642);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1643);
  if (((id >= static_cast<int64_t>(0LL)) && (id < static_cast<int64_t>(64LL)))) {
    auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (id * static_cast<int64_t>(32LL)));
    auto buf = vulkan__r64(cb, static_cast<int64_t>(0LL));
    auto mem = vulkan__r64(cb, static_cast<int64_t>(1LL));
    auto dev = vulkan__r64(st, static_cast<int64_t>(6LL));
    if ((dev != static_cast<int64_t>(0LL))) {
      {
        if (((mem != static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(58LL)) != static_cast<int64_t>(0LL)))) {
          (void)(ben::ffi_call2(vulkan__r64(st, static_cast<int64_t>(58LL)), dev, mem));
        }
        if (((buf != static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(64LL)) != static_cast<int64_t>(0LL)))) {
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(64LL)), dev, buf, static_cast<int64_t>(0LL)));
        }
        if (((mem != static_cast<int64_t>(0LL)) && (vulkan__r64(st, static_cast<int64_t>(61LL)) != static_cast<int64_t>(0LL)))) {
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(61LL)), dev, mem, static_cast<int64_t>(0LL)));
        }
      }
    }
    vulkan__w64(cb, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    vulkan__w64(cb, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
    vulkan__w64(cb, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL));
    vulkan__w64(cb, static_cast<int64_t>(3LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(1660);
  vulkan__vk_unlock(st);
}

void vulkan__gpu_buffer_upload_f64(int64_t id, const ben::Array<double>& data) {
  BEN_TRACE_FN("vulkan__gpu_buffer_upload_f64", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1662);
  BEN_TRACE_LINE(1663);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1664);
  if (((id < static_cast<int64_t>(0LL)) || (id >= static_cast<int64_t>(64LL)))) {
    return;
  }
  BEN_TRACE_LINE(1666);
  auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (id * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(1667);
  auto mp = vulkan__r64(cb, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1668);
  auto cnt = vulkan__r64(cb, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1669);
  if (((mp != static_cast<int64_t>(0LL)) && (__ben_field_or_len(data) <= cnt))) {
    {
      ben::ffi_copy_f64_to_f32(mp, data);
    }
  }
}

ben::Array<double> vulkan__gpu_buffer_download_f64(int64_t id, int64_t count) {
  BEN_TRACE_FN("vulkan__gpu_buffer_download_f64", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1673);
  BEN_TRACE_LINE(1674);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1675);
  if ((((id < static_cast<int64_t>(0LL)) || (id >= static_cast<int64_t>(64LL))) || (count <= static_cast<int64_t>(0LL)))) {
    return {};
  }
  BEN_TRACE_LINE(1677);
  auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (id * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(1678);
  auto mp = vulkan__r64(cb, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1679);
  auto cnt = vulkan__r64(cb, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1680);
  auto n = count;
  BEN_TRACE_LINE(1681);
  if ((n > cnt)) {
    n = ben::move(cnt);
  }
  BEN_TRACE_LINE(1683);
  if (((mp == static_cast<int64_t>(0LL)) || (n <= static_cast<int64_t>(0LL)))) {
    return {};
  }
  BEN_TRACE_LINE(1685);
  ben::Array<double> out;
  BEN_TRACE_LINE(1686);
  {
    out = ben::ffi_copy_f32_to_f64(mp, n);
  }
  BEN_TRACE_LINE(1688);
  return out;
}

void vulkan__gpu_buffer_write(int64_t id, int64_t idx, double val) {
  BEN_TRACE_FN("vulkan__gpu_buffer_write", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1690);
  BEN_TRACE_LINE(1691);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1692);
  if (((id < static_cast<int64_t>(0LL)) || (id >= vulkan__r64(st, static_cast<int64_t>(52LL))))) {
    return;
  }
  BEN_TRACE_LINE(1694);
  auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (id * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(1695);
  auto mp = vulkan__r64(cb, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1696);
  auto cnt = vulkan__r64(cb, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1697);
  if ((((mp != static_cast<int64_t>(0LL)) && (idx >= static_cast<int64_t>(0LL))) && (idx < cnt))) {
    {
      ben::ffi_write_f32(mp, (idx * static_cast<int64_t>(4LL)), val);
    }
  }
}

double vulkan__gpu_buffer_read(int64_t id, int64_t idx) {
  BEN_TRACE_FN("vulkan__gpu_buffer_read", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1701);
  BEN_TRACE_LINE(1702);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1703);
  if (((id < static_cast<int64_t>(0LL)) || (id >= vulkan__r64(st, static_cast<int64_t>(52LL))))) {
    return 0.0;
  }
  BEN_TRACE_LINE(1705);
  auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (id * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(1706);
  auto mp = vulkan__r64(cb, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1707);
  auto cnt = vulkan__r64(cb, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1708);
  if ((((mp != static_cast<int64_t>(0LL)) && (idx >= static_cast<int64_t>(0LL))) && (idx < cnt))) {
    auto v = 0.0;
    {
      v = ben::ffi_read_f32(mp, (idx * static_cast<int64_t>(4LL)));
    }
    return v;
  }
  BEN_TRACE_LINE(1713);
  return 0.0;
}

int64_t vulkan__gpu_spv_hash(const ben::Array<int64_t>& words, int64_t nbufs) {
  BEN_TRACE_FN("vulkan__gpu_spv_hash", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1715);
  BEN_TRACE_LINE(1716);
  int64_t h = static_cast<int64_t>(1469598103934665603LL);
  BEN_TRACE_LINE(1717);
  h = (((h * static_cast<int64_t>(1099511628211LL)) + nbufs) + (__ben_field_or_len(words) * static_cast<int64_t>(31LL)));
  BEN_TRACE_LINE(1718);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1719);
  while ((i < __ben_field_or_len(words))) {
    h = ((h * static_cast<int64_t>(1099511628211LL)) + words[i]);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1722);
  if ((h == static_cast<int64_t>(0LL))) {
    h = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1724);
  return h;
}

bool vulkan__gpu_dispatch_spv(const ben::Array<int64_t>& words, const ben::Array<int64_t>& buf_ids, int64_t groups_x) {
  BEN_TRACE_FN("vulkan__gpu_dispatch_spv", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1726);
  BEN_TRACE_LINE(1727);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1728);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1729);
  auto ok = false;
  BEN_TRACE_LINE(1730);
  if (((((vulkan__vk_ensure_ready_locked(st) && (!words.empty())) && (!buf_ids.empty())) && (__ben_field_or_len(buf_ids) <= static_cast<int64_t>(16LL))) && (groups_x > static_cast<int64_t>(0LL)))) {
    auto dev = vulkan__r64(st, static_cast<int64_t>(6LL));
    auto cmd = vulkan__r64(st, static_cast<int64_t>(9LL));
    auto nbufs = __ben_field_or_len(buf_ids);
    auto shash = vulkan__gpu_spv_hash(words, nbufs);
    int64_t dsl = static_cast<int64_t>(0LL);
    int64_t pl = static_cast<int64_t>(0LL);
    int64_t cp = static_cast<int64_t>(0LL);
    auto cached = false;
    auto pc_ptr = vulkan__r64(st, static_cast<int64_t>(56LL));
    auto pc_cnt = vulkan__r64(st, static_cast<int64_t>(57LL));
    int64_t pi = static_cast<int64_t>(0LL);
    while ((pi < pc_cnt)) {
      auto ent = (pc_ptr + (pi * static_cast<int64_t>(40LL)));
      if (((vulkan__r64(ent, static_cast<int64_t>(0LL)) == shash) && (vulkan__r64(ent, static_cast<int64_t>(1LL)) == nbufs))) {
        dsl = vulkan__r64(ent, static_cast<int64_t>(2LL));
        pl = vulkan__r64(ent, static_cast<int64_t>(3LL));
        cp = vulkan__r64(ent, static_cast<int64_t>(4LL));
        cached = true;
        break;
      }
      pi += static_cast<int64_t>(1LL);
    }
    {
      auto obox = ben::ffi_alloc(static_cast<int64_t>(8LL));
      if ((!cached)) {
        auto spv = ben::ffi_alloc((__ben_field_or_len(words) * static_cast<int64_t>(4LL)));
        int64_t wi = static_cast<int64_t>(0LL);
        while ((wi < __ben_field_or_len(words))) {
          ben::ffi_write_i32(spv, (wi * static_cast<int64_t>(4LL)), words[wi]);
          wi += static_cast<int64_t>(1LL);
        }
        auto sm = vulkan__vk_create_shader_mod(st, spv, (__ben_field_or_len(words) * static_cast<int64_t>(4LL)));
        ben::ffi_free(spv);
        if ((sm != static_cast<int64_t>(0LL))) {
          auto binds = ben::ffi_alloc((nbufs * static_cast<int64_t>(24LL)));
          ben::ffi_memset(binds, static_cast<int64_t>(0LL), (nbufs * static_cast<int64_t>(24LL)));
          int64_t bi = static_cast<int64_t>(0LL);
          while ((bi < nbufs)) {
            ben::ffi_write_i32(binds, (bi * static_cast<int64_t>(24LL)), bi);
            ben::ffi_write_i32(binds, ((bi * static_cast<int64_t>(24LL)) + static_cast<int64_t>(4LL)), static_cast<int64_t>(7LL));
            ben::ffi_write_i32(binds, ((bi * static_cast<int64_t>(24LL)) + static_cast<int64_t>(8LL)), static_cast<int64_t>(1LL));
            ben::ffi_write_i32(binds, ((bi * static_cast<int64_t>(24LL)) + static_cast<int64_t>(12LL)), static_cast<int64_t>(32LL));
            bi += static_cast<int64_t>(1LL);
          }
          auto dslci = ben::ffi_alloc(static_cast<int64_t>(32LL));
          ben::ffi_memset(dslci, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
          ben::ffi_write_i32(dslci, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
          ben::ffi_write_i32(dslci, static_cast<int64_t>(20LL), nbufs);
          ben::ffi_write_i64(dslci, static_cast<int64_t>(24LL), binds);
          if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(89LL)), dev, dslci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
            dsl = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
            auto dsl_box_c = ben::ffi_alloc(static_cast<int64_t>(8LL));
            ben::ffi_write_i64(dsl_box_c, static_cast<int64_t>(0LL), dsl);
            auto plci = ben::ffi_alloc(static_cast<int64_t>(48LL));
            ben::ffi_memset(plci, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
            ben::ffi_write_i32(plci, static_cast<int64_t>(0LL), static_cast<int64_t>(30LL));
            ben::ffi_write_i32(plci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
            ben::ffi_write_i64(plci, static_cast<int64_t>(24LL), dsl_box_c);
            if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(87LL)), dev, plci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
              pl = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
              auto cpci = ben::ffi_alloc(static_cast<int64_t>(96LL));
              ben::ffi_memset(cpci, static_cast<int64_t>(0LL), static_cast<int64_t>(96LL));
              ben::ffi_write_i32(cpci, static_cast<int64_t>(0LL), static_cast<int64_t>(29LL));
              ben::ffi_write_i32(cpci, static_cast<int64_t>(24LL), static_cast<int64_t>(18LL));
              ben::ffi_write_i32(cpci, static_cast<int64_t>(44LL), static_cast<int64_t>(32LL));
              ben::ffi_write_i64(cpci, static_cast<int64_t>(48LL), sm);
              auto s_main_c = ben::String("main");
              ben::ffi_write_i64(cpci, static_cast<int64_t>(56LL), ben::ffi_cstr(s_main_c));
              ben::ffi_write_i64(cpci, static_cast<int64_t>(72LL), pl);
              ben::ffi_write_i32(cpci, static_cast<int64_t>(88LL), (-static_cast<int64_t>(1LL)));
              if ((ben::ffi_call6(vulkan__r64(st, static_cast<int64_t>(95LL)), dev, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), cpci, static_cast<int64_t>(0LL), obox) == static_cast<int64_t>(0LL))) {
                cp = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
                if ((pc_cnt < static_cast<int64_t>(32LL))) {
                  auto ent = (pc_ptr + (pc_cnt * static_cast<int64_t>(40LL)));
                  vulkan__w64(ent, static_cast<int64_t>(0LL), shash);
                  vulkan__w64(ent, static_cast<int64_t>(1LL), nbufs);
                  vulkan__w64(ent, static_cast<int64_t>(2LL), dsl);
                  vulkan__w64(ent, static_cast<int64_t>(3LL), pl);
                  vulkan__w64(ent, static_cast<int64_t>(4LL), cp);
                  vulkan__w64(st, static_cast<int64_t>(57LL), (pc_cnt + static_cast<int64_t>(1LL)));
                  cached = true;
                }
              }
              ben::ffi_free(cpci);
            }
            ben::ffi_free(plci);
            ben::ffi_free(dsl_box_c);
          }
          ben::ffi_free(dslci);
          ben::ffi_free(binds);
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(86LL)), dev, sm, static_cast<int64_t>(0LL)));
        }
      }
      if ((((dsl != static_cast<int64_t>(0LL)) && (pl != static_cast<int64_t>(0LL))) && (cp != static_cast<int64_t>(0LL)))) {
        auto dsl_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(dsl_box, static_cast<int64_t>(0LL), dsl);
        auto dps = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i32(dps, static_cast<int64_t>(0LL), static_cast<int64_t>(7LL));
        ben::ffi_write_i32(dps, static_cast<int64_t>(4LL), nbufs);
        auto dpci = ben::ffi_alloc(static_cast<int64_t>(40LL));
        ben::ffi_memset(dpci, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
        ben::ffi_write_i32(dpci, static_cast<int64_t>(0LL), static_cast<int64_t>(33LL));
        ben::ffi_write_i32(dpci, static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i32(dpci, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i64(dpci, static_cast<int64_t>(32LL), dps);
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(91LL)), dev, dpci, static_cast<int64_t>(0LL), obox));
        auto dp = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
        auto dsai = ben::ffi_alloc(static_cast<int64_t>(40LL));
        ben::ffi_memset(dsai, static_cast<int64_t>(0LL), static_cast<int64_t>(40LL));
        ben::ffi_write_i32(dsai, static_cast<int64_t>(0LL), static_cast<int64_t>(34LL));
        ben::ffi_write_i64(dsai, static_cast<int64_t>(16LL), dp);
        ben::ffi_write_i32(dsai, static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i64(dsai, static_cast<int64_t>(32LL), dsl_box);
        (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(93LL)), dev, dsai, obox));
        auto ds = ben::ffi_read_i64(obox, static_cast<int64_t>(0LL));
        auto dbis = ben::ffi_alloc((nbufs * static_cast<int64_t>(24LL)));
        auto writes = ben::ffi_alloc((nbufs * static_cast<int64_t>(64LL)));
        ben::ffi_memset(writes, static_cast<int64_t>(0LL), (nbufs * static_cast<int64_t>(64LL)));
        int64_t ui = static_cast<int64_t>(0LL);
        while ((ui < nbufs)) {
          auto cb = (vulkan__r64(st, static_cast<int64_t>(51LL)) + (buf_ids[ui] * static_cast<int64_t>(32LL)));
          ben::ffi_write_i64(dbis, (ui * static_cast<int64_t>(24LL)), vulkan__r64(cb, static_cast<int64_t>(0LL)));
          ben::ffi_write_i64(dbis, ((ui * static_cast<int64_t>(24LL)) + static_cast<int64_t>(8LL)), static_cast<int64_t>(0LL));
          ben::ffi_write_i64(dbis, ((ui * static_cast<int64_t>(24LL)) + static_cast<int64_t>(16LL)), (vulkan__r64(cb, static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL)));
          ben::ffi_write_i32(writes, (ui * static_cast<int64_t>(64LL)), static_cast<int64_t>(35LL));
          ben::ffi_write_i64(writes, ((ui * static_cast<int64_t>(64LL)) + static_cast<int64_t>(16LL)), ds);
          ben::ffi_write_i32(writes, ((ui * static_cast<int64_t>(64LL)) + static_cast<int64_t>(24LL)), ui);
          ben::ffi_write_i32(writes, ((ui * static_cast<int64_t>(64LL)) + static_cast<int64_t>(32LL)), static_cast<int64_t>(1LL));
          ben::ffi_write_i32(writes, ((ui * static_cast<int64_t>(64LL)) + static_cast<int64_t>(36LL)), static_cast<int64_t>(7LL));
          ben::ffi_write_i64(writes, ((ui * static_cast<int64_t>(64LL)) + static_cast<int64_t>(48LL)), (dbis + (ui * static_cast<int64_t>(24LL))));
          ui += static_cast<int64_t>(1LL);
        }
        (void)(ben::ffi_call5(vulkan__r64(st, static_cast<int64_t>(94LL)), dev, nbufs, writes, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        (void)(ben::ffi_call2(vulkan__r64(st, static_cast<int64_t>(75LL)), cmd, static_cast<int64_t>(0LL)));
        auto cbi = ben::ffi_alloc(static_cast<int64_t>(32LL));
        ben::ffi_memset(cbi, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL));
        ben::ffi_write_i32(cbi, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL));
        ben::ffi_write_i32(cbi, static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
        (void)(ben::ffi_call2(vulkan__r64(st, static_cast<int64_t>(76LL)), cmd, cbi));
        (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(80LL)), cmd, static_cast<int64_t>(1LL), cp));
        auto ds_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(ds_box, static_cast<int64_t>(0LL), ds);
        (void)(ben::ffi_call8(vulkan__r64(st, static_cast<int64_t>(97LL)), cmd, static_cast<int64_t>(1LL), pl, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ds_box, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        (void)(ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(98LL)), cmd, groups_x, static_cast<int64_t>(1LL), static_cast<int64_t>(1LL)));
        (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(77LL)), cmd));
        auto cb_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(cb_box, static_cast<int64_t>(0LL), cmd);
        auto si = ben::ffi_alloc(static_cast<int64_t>(72LL));
        ben::ffi_memset(si, static_cast<int64_t>(0LL), static_cast<int64_t>(72LL));
        ben::ffi_write_i32(si, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL));
        ben::ffi_write_i32(si, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
        ben::ffi_write_i64(si, static_cast<int64_t>(48LL), cb_box);
        if ((ben::ffi_call4(vulkan__r64(st, static_cast<int64_t>(107LL)), vulkan__r64(st, static_cast<int64_t>(7LL)), static_cast<int64_t>(1LL), si, static_cast<int64_t>(0LL)) == static_cast<int64_t>(0LL))) {
          (void)(ben::ffi_call1(vulkan__r64(st, static_cast<int64_t>(108LL)), vulkan__r64(st, static_cast<int64_t>(7LL))));
          ok = true;
        }
        ben::ffi_free(si);
        ben::ffi_free(cb_box);
        ben::ffi_free(ds_box);
        ben::ffi_free(cbi);
        ben::ffi_free(writes);
        ben::ffi_free(dbis);
        ben::ffi_free(dsai);
        ben::ffi_free(dpci);
        ben::ffi_free(dps);
        ben::ffi_free(dsl_box);
        (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(92LL)), dev, dp, static_cast<int64_t>(0LL)));
        if ((!cached)) {
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(96LL)), dev, cp, static_cast<int64_t>(0LL)));
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(88LL)), dev, pl, static_cast<int64_t>(0LL)));
          (void)(ben::ffi_call3(vulkan__r64(st, static_cast<int64_t>(90LL)), dev, dsl, static_cast<int64_t>(0LL)));
        }
      }
      ben::ffi_free(obox);
    }
  }
  BEN_TRACE_LINE(1891);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(1892);
  return ok;
}

ben::Task<bool> vulkan__gpu_dispatch_async_spv(const ben::Array<int64_t>& words, const ben::Array<int64_t>& buf_ids, int64_t groups_x) {
  BEN_TRACE_FN("vulkan__gpu_dispatch_async_spv", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1894);
  BEN_TRACE_LINE(1895);
  return ben::spawn_task([=]() mutable { return vulkan__gpu_dispatch_spv(words, buf_ids, groups_x);
});
}

int64_t vulkan__gpu_batch() {
  BEN_TRACE_FN("vulkan__gpu_batch", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1905);
  BEN_TRACE_LINE(1906);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1907);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(5LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc(static_cast<int64_t>(136LL));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), static_cast<int64_t>(136LL));
      vulkan__w64(p, static_cast<int64_t>(0LL), ben::ffi_alloc((static_cast<int64_t>(4096LL) * static_cast<int64_t>(80LL))));
      vulkan__w64(p, static_cast<int64_t>(1LL), ben::ffi_alloc((static_cast<int64_t>(16384LL) * static_cast<int64_t>(64LL))));
      vulkan__w64(p, static_cast<int64_t>(2LL), ben::ffi_alloc((static_cast<int64_t>(2048LL) * static_cast<int64_t>(12LL))));
      vulkan__w64(p, static_cast<int64_t>(3LL), ben::ffi_alloc((static_cast<int64_t>(1024LL) * static_cast<int64_t>(96LL))));
      vulkan__w64(p, static_cast<int64_t>(10LL), ben::ffi_alloc((static_cast<int64_t>(512LL) * static_cast<int64_t>(112LL))));
      vulkan__w64(p, static_cast<int64_t>(12LL), ben::ffi_alloc((static_cast<int64_t>(16LL) * static_cast<int64_t>(24LL))));
      vulkan__w64(p, static_cast<int64_t>(8LL), (-static_cast<int64_t>(1LL)));
      vulkan__w64(p, static_cast<int64_t>(16LL), static_cast<int64_t>(255LL));
      ben::ffi_global_set(static_cast<int64_t>(5LL), p);
    }
  }
  BEN_TRACE_LINE(1921);
  return p;
}

void vulkan__batch_push_layer(int64_t dx, int64_t dy, int64_t alpha) {
  BEN_TRACE_FN("vulkan__batch_push_layer", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1924);
  BEN_TRACE_LINE(1925);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(1926);
  auto depth = vulkan__r64(b, static_cast<int64_t>(13LL));
  BEN_TRACE_LINE(1927);
  auto cur_dx = vulkan__r64(b, static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(1928);
  auto cur_dy = vulkan__r64(b, static_cast<int64_t>(15LL));
  BEN_TRACE_LINE(1929);
  auto cur_a = vulkan__r64(b, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(1930);
  if ((depth < static_cast<int64_t>(16LL))) {
    auto ls = vulkan__r64(b, static_cast<int64_t>(12LL));
    auto off = (depth * static_cast<int64_t>(24LL));
    {
      ben::ffi_write_i64(ls, off, cur_dx);
      ben::ffi_write_i64(ls, (off + static_cast<int64_t>(8LL)), cur_dy);
      ben::ffi_write_i64(ls, (off + static_cast<int64_t>(16LL)), cur_a);
    }
    vulkan__w64(b, static_cast<int64_t>(13LL), (depth + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(1938);
  auto na = alpha;
  BEN_TRACE_LINE(1939);
  if ((na < static_cast<int64_t>(0LL))) {
    na = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1941);
  if ((na > static_cast<int64_t>(255LL))) {
    na = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(1943);
  vulkan__w64(b, static_cast<int64_t>(14LL), (cur_dx + dx));
  BEN_TRACE_LINE(1944);
  vulkan__w64(b, static_cast<int64_t>(15LL), (cur_dy + dy));
  BEN_TRACE_LINE(1945);
  vulkan__w64(b, static_cast<int64_t>(16LL), ((cur_a * na) / static_cast<int64_t>(255LL)));
}

void vulkan__batch_pop_layer() {
  BEN_TRACE_FN("vulkan__batch_pop_layer", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1947);
  BEN_TRACE_LINE(1948);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(1949);
  auto depth = vulkan__r64(b, static_cast<int64_t>(13LL));
  BEN_TRACE_LINE(1950);
  if ((depth > static_cast<int64_t>(0LL))) {
    auto nd = (depth - static_cast<int64_t>(1LL));
    auto ls = vulkan__r64(b, static_cast<int64_t>(12LL));
    auto off = (nd * static_cast<int64_t>(24LL));
    {
      vulkan__w64(b, static_cast<int64_t>(14LL), ben::ffi_read_i64(ls, off));
      vulkan__w64(b, static_cast<int64_t>(15LL), ben::ffi_read_i64(ls, (off + static_cast<int64_t>(8LL))));
      vulkan__w64(b, static_cast<int64_t>(16LL), ben::ffi_read_i64(ls, (off + static_cast<int64_t>(16LL))));
    }
    vulkan__w64(b, static_cast<int64_t>(13LL), nd);
  } else {
    vulkan__w64(b, static_cast<int64_t>(14LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(16LL), static_cast<int64_t>(255LL));
  }
}

void vulkan__batch_reset_layers() {
  BEN_TRACE_FN("vulkan__batch_reset_layers", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1964);
  BEN_TRACE_LINE(1965);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(1966);
  vulkan__w64(b, static_cast<int64_t>(13LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1967);
  vulkan__w64(b, static_cast<int64_t>(14LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1968);
  vulkan__w64(b, static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1969);
  vulkan__w64(b, static_cast<int64_t>(16LL), static_cast<int64_t>(255LL));
}

void vulkan__batch_begin(int64_t id) {
  BEN_TRACE_FN("vulkan__batch_begin", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1972);
  BEN_TRACE_LINE(1973);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(1974);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(1975);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(1976);
  (void)(vulkan__vk_ensure_ready_locked(st));
  BEN_TRACE_LINE(1977);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(1978);
  if ((vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) {
    vulkan__w64(b, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
    vulkan__w64(b, static_cast<int64_t>(8LL), id);
    vulkan__w64(b, static_cast<int64_t>(9LL), static_cast<int64_t>(1LL));
    vulkan__batch_reset_layers();
  }
}

void vulkan__batch_push_run(int64_t b, int64_t is_glyph, int64_t idx) {
  BEN_TRACE_FN("vulkan__batch_push_run", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 1988);
  BEN_TRACE_LINE(1989);
  auto rc = vulkan__r64(b, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(1990);
  auto runs = vulkan__r64(b, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1991);
  {
    if (((rc > static_cast<int64_t>(0LL)) && (ben::ffi_read_u32(runs, ((rc - static_cast<int64_t>(1LL)) * static_cast<int64_t>(12LL))) == is_glyph))) {
      auto prev_c = ben::ffi_read_u32(runs, (((rc - static_cast<int64_t>(1LL)) * static_cast<int64_t>(12LL)) + static_cast<int64_t>(8LL)));
      ben::ffi_write_i32(runs, (((rc - static_cast<int64_t>(1LL)) * static_cast<int64_t>(12LL)) + static_cast<int64_t>(8LL)), (prev_c + static_cast<int64_t>(1LL)));
    } else {
      if ((rc < static_cast<int64_t>(2048LL))) {
        ben::ffi_write_i32(runs, (rc * static_cast<int64_t>(12LL)), is_glyph);
        ben::ffi_write_i32(runs, ((rc * static_cast<int64_t>(12LL)) + static_cast<int64_t>(4LL)), idx);
        ben::ffi_write_i32(runs, ((rc * static_cast<int64_t>(12LL)) + static_cast<int64_t>(8LL)), static_cast<int64_t>(1LL));
        vulkan__w64(b, static_cast<int64_t>(6LL), (rc + static_cast<int64_t>(1LL)));
      }
    }
  }
}

int64_t vulkan__dmabuf_fd0() {
  BEN_TRACE_FN("vulkan__dmabuf_fd0", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2001);
  BEN_TRACE_LINE(2002);
  return vulkan__r64(vulkan__vk_state(), static_cast<int64_t>(112LL));
}

int64_t vulkan__dmabuf_fd1() {
  BEN_TRACE_FN("vulkan__dmabuf_fd1", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2004);
  BEN_TRACE_LINE(2005);
  return vulkan__r64(vulkan__vk_state(), static_cast<int64_t>(119LL));
}

int64_t vulkan__dmabuf_stride() {
  BEN_TRACE_FN("vulkan__dmabuf_stride", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2007);
  BEN_TRACE_LINE(2008);
  return vulkan__r64(vulkan__vk_state(), static_cast<int64_t>(113LL));
}

int64_t vulkan__dmabuf_ready() {
  BEN_TRACE_FN("vulkan__dmabuf_ready", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2010);
  BEN_TRACE_LINE(2011);
  return vulkan__r64(vulkan__vk_state(), static_cast<int64_t>(111LL));
}

int64_t vulkan__icon_pipe_ready() {
  BEN_TRACE_FN("vulkan__icon_pipe_ready", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2013);
  BEN_TRACE_LINE(2014);
  return vulkan__r64(vulkan__vk_state(), static_cast<int64_t>(128LL));
}

int64_t vulkan__batch_nq() {
  BEN_TRACE_FN("vulkan__batch_nq", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2016);
  BEN_TRACE_LINE(2017);
  return vulkan__r64(vulkan__gpu_batch(), static_cast<int64_t>(4LL));
}

int64_t vulkan__batch_ng() {
  BEN_TRACE_FN("vulkan__batch_ng", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2019);
  BEN_TRACE_LINE(2020);
  return vulkan__r64(vulkan__gpu_batch(), static_cast<int64_t>(5LL));
}

int64_t vulkan__batch_nr() {
  BEN_TRACE_FN("vulkan__batch_nr", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2022);
  BEN_TRACE_LINE(2023);
  return vulkan__r64(vulkan__gpu_batch(), static_cast<int64_t>(6LL));
}

int64_t vulkan__batch_nl() {
  BEN_TRACE_FN("vulkan__batch_nl", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2025);
  BEN_TRACE_LINE(2026);
  return vulkan__r64(vulkan__gpu_batch(), static_cast<int64_t>(7LL));
}

int64_t vulkan__batch_ni() {
  BEN_TRACE_FN("vulkan__batch_ni", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2028);
  BEN_TRACE_LINE(2029);
  return vulkan__r64(vulkan__gpu_batch(), static_cast<int64_t>(11LL));
}

int64_t vulkan__batch_flush_dmabuf(int64_t id) {
  BEN_TRACE_FN("vulkan__batch_flush_dmabuf", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2032);
  BEN_TRACE_LINE(2033);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2034);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2035);
  auto nq = vulkan__r64(b, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(2036);
  auto ng = vulkan__r64(b, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(2037);
  auto nr = vulkan__r64(b, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(2038);
  auto nl = vulkan__r64(b, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(2039);
  auto ni = vulkan__r64(b, static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(2040);
  if ((((vulkan__r64(b, static_cast<int64_t>(9LL)) == static_cast<int64_t>(0LL)) || (vulkan__r64(b, static_cast<int64_t>(8LL)) != id)) || ((((nq == static_cast<int64_t>(0LL)) && (ng == static_cast<int64_t>(0LL))) && (nl == static_cast<int64_t>(0LL))) && (ni == static_cast<int64_t>(0LL))))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(2042);
  auto pw = ui_canvas__canvas_pixel_w(id);
  BEN_TRACE_LINE(2043);
  auto ph = ui_canvas__canvas_pixel_h(id);
  BEN_TRACE_LINE(2044);
  if ((!vulkan__vk_render_scene(pw, ph, vulkan__r64(b, static_cast<int64_t>(0LL)), nq, vulkan__r64(b, static_cast<int64_t>(1LL)), ng, vulkan__r64(b, static_cast<int64_t>(2LL)), nr, static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(2046);
  if ((vulkan__r64(st, static_cast<int64_t>(111LL)) == static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(2048);
  auto slot = vulkan__r64(st, static_cast<int64_t>(121LL));
  BEN_TRACE_LINE(2049);
  vulkan__w64(st, static_cast<int64_t>(121LL), (static_cast<int64_t>(1LL) - slot));
  BEN_TRACE_LINE(2050);
  vulkan__w64(b, static_cast<int64_t>(9LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2051);
  vulkan__w64(b, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2052);
  vulkan__w64(b, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2053);
  vulkan__w64(b, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2054);
  vulkan__w64(b, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2055);
  vulkan__w64(b, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2057);
  if (((nl > static_cast<int64_t>(0LL)) || (ni > static_cast<int64_t>(0LL)))) {
    auto mp = vulkan__r64(st, static_cast<int64_t>(114LL));
    if ((slot == static_cast<int64_t>(1LL))) {
      mp = vulkan__r64(st, static_cast<int64_t>(120LL));
    }
    auto rp = vulkan__r64(st, static_cast<int64_t>(113LL));
    auto cslot = ui_canvas__canvas_slot(id);
    if ((((mp != static_cast<int64_t>(0LL)) && (rp > static_cast<int64_t>(0LL))) && (cslot != static_cast<int64_t>(0LL)))) {
      auto orig_px = ui_canvas__canvas_pixels_ptr(id);
      auto orig_pw = ui_canvas__canvas_pixel_w(id);
      {
        ben::ffi_write_i64(cslot, static_cast<int64_t>(72LL), mp);
        ben::ffi_write_i64(cslot, static_cast<int64_t>(24LL), (rp / static_cast<int64_t>(4LL)));
      }
      if ((nl > static_cast<int64_t>(0LL))) {
        auto lns = vulkan__r64(b, static_cast<int64_t>(3LL));
        int64_t i = static_cast<int64_t>(0LL);
        while ((i < nl)) {
          auto lp = (lns + (i * static_cast<int64_t>(96LL)));
          ui_canvas__draw_line(id, vulkan__r64(lp, static_cast<int64_t>(0LL)), vulkan__r64(lp, static_cast<int64_t>(1LL)), vulkan__r64(lp, static_cast<int64_t>(2LL)), vulkan__r64(lp, static_cast<int64_t>(3LL)), vulkan__r64(lp, static_cast<int64_t>(4LL)), vulkan__r64(lp, static_cast<int64_t>(5LL)), vulkan__r64(lp, static_cast<int64_t>(6LL)), vulkan__r64(lp, static_cast<int64_t>(7LL)));
          i += static_cast<int64_t>(1LL);
        }
      }
      if ((ni > static_cast<int64_t>(0LL))) {
        auto ics = vulkan__r64(b, static_cast<int64_t>(10LL));
        int64_t ii = static_cast<int64_t>(0LL);
        while ((ii < ni)) {
          auto ip = (ics + (ii * static_cast<int64_t>(112LL)));
          auto np = vulkan__r64(ip, static_cast<int64_t>(0LL));
          if ((np != static_cast<int64_t>(0LL))) {
            auto cx0 = vulkan__r64(ip, static_cast<int64_t>(8LL));
            auto cy0 = vulkan__r64(ip, static_cast<int64_t>(9LL));
            auto cx1 = vulkan__r64(ip, static_cast<int64_t>(10LL));
            auto cy1 = vulkan__r64(ip, static_cast<int64_t>(11LL));
            auto sc_c = ui_canvas__canvas_scale(id);
            if ((((sc_c > static_cast<int64_t>(0LL)) && (cx1 > cx0)) && (cy1 > cy0))) {
              ui_canvas__canvas_clip_set(id, (cx0 / sc_c), (cy0 / sc_c), ((cx1 - cx0) / sc_c), ((cy1 - cy0) / sc_c));
            }
            {
              auto iname = ben::ffi_read_cstr(np);
              ben::ffi_free(np);
              (void)(ui_canvas__draw_icon_svg(id, iname, vulkan__r64(ip, static_cast<int64_t>(1LL)), vulkan__r64(ip, static_cast<int64_t>(2LL)), vulkan__r64(ip, static_cast<int64_t>(3LL)), vulkan__r64(ip, static_cast<int64_t>(4LL)), vulkan__r64(ip, static_cast<int64_t>(5LL)), vulkan__r64(ip, static_cast<int64_t>(6LL)), vulkan__r64(ip, static_cast<int64_t>(7LL))));
            }
            ui_canvas__canvas_clear_clip(id);
          }
          ii += static_cast<int64_t>(1LL);
        }
      }
      {
        ben::ffi_write_i64(cslot, static_cast<int64_t>(72LL), orig_px);
        ben::ffi_write_i64(cslot, static_cast<int64_t>(24LL), orig_pw);
      }
    }
  }
  BEN_TRACE_LINE(2099);
  return slot;
}

bool vulkan__batch_flush_to(int64_t id, int64_t target_px) {
  BEN_TRACE_FN("vulkan__batch_flush_to", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2101);
  BEN_TRACE_LINE(2102);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2103);
  auto nq = vulkan__r64(b, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(2104);
  auto ng = vulkan__r64(b, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(2105);
  auto nr = vulkan__r64(b, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(2106);
  auto nl = vulkan__r64(b, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(2107);
  auto ni = vulkan__r64(b, static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(2108);
  if ((((vulkan__r64(b, static_cast<int64_t>(9LL)) == static_cast<int64_t>(0LL)) || (vulkan__r64(b, static_cast<int64_t>(8LL)) != id)) || ((((nq == static_cast<int64_t>(0LL)) && (ng == static_cast<int64_t>(0LL))) && (nl == static_cast<int64_t>(0LL))) && (ni == static_cast<int64_t>(0LL))))) {
    if ((vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) {
      vulkan__w64(b, static_cast<int64_t>(9LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
    }
    return false;
  }
  BEN_TRACE_LINE(2117);
  vulkan__w64(b, static_cast<int64_t>(9LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2118);
  vulkan__w64(b, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2119);
  vulkan__w64(b, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2120);
  vulkan__w64(b, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2121);
  vulkan__w64(b, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2122);
  vulkan__w64(b, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2123);
  auto orig_px = ui_canvas__canvas_pixels_ptr(id);
  BEN_TRACE_LINE(2124);
  auto dst_px = target_px;
  BEN_TRACE_LINE(2125);
  if ((dst_px == static_cast<int64_t>(0LL))) {
    dst_px = orig_px;
  }
  BEN_TRACE_LINE(2127);
  auto pw = ui_canvas__canvas_pixel_w(id);
  BEN_TRACE_LINE(2128);
  auto ph = ui_canvas__canvas_pixel_h(id);
  BEN_TRACE_LINE(2129);
  auto ok = vulkan__vk_render_scene(pw, ph, vulkan__r64(b, static_cast<int64_t>(0LL)), nq, vulkan__r64(b, static_cast<int64_t>(1LL)), ng, vulkan__r64(b, static_cast<int64_t>(2LL)), nr, dst_px);
  BEN_TRACE_LINE(2130);
  auto cslot = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(2131);
  auto swapped = (((target_px != static_cast<int64_t>(0LL)) && (cslot != static_cast<int64_t>(0LL))) && (orig_px != target_px));
  BEN_TRACE_LINE(2132);
  if (swapped) {
    {
      ben::ffi_write_i64(cslot, static_cast<int64_t>(72LL), target_px);
    }
  }
  BEN_TRACE_LINE(2135);
  if ((nl > static_cast<int64_t>(0LL))) {
    auto lns = vulkan__r64(b, static_cast<int64_t>(3LL));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < nl)) {
      auto lp = (lns + (i * static_cast<int64_t>(96LL)));
      ui_canvas__draw_line(id, vulkan__r64(lp, static_cast<int64_t>(0LL)), vulkan__r64(lp, static_cast<int64_t>(1LL)), vulkan__r64(lp, static_cast<int64_t>(2LL)), vulkan__r64(lp, static_cast<int64_t>(3LL)), vulkan__r64(lp, static_cast<int64_t>(4LL)), vulkan__r64(lp, static_cast<int64_t>(5LL)), vulkan__r64(lp, static_cast<int64_t>(6LL)), vulkan__r64(lp, static_cast<int64_t>(7LL)));
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(2142);
  if ((ni > static_cast<int64_t>(0LL))) {
    auto ics = vulkan__r64(b, static_cast<int64_t>(10LL));
    int64_t ii = static_cast<int64_t>(0LL);
    while ((ii < ni)) {
      auto ip = (ics + (ii * static_cast<int64_t>(112LL)));
      auto np = vulkan__r64(ip, static_cast<int64_t>(0LL));
      if ((np != static_cast<int64_t>(0LL))) {
        auto cx0 = vulkan__r64(ip, static_cast<int64_t>(8LL));
        auto cy0 = vulkan__r64(ip, static_cast<int64_t>(9LL));
        auto cx1 = vulkan__r64(ip, static_cast<int64_t>(10LL));
        auto cy1 = vulkan__r64(ip, static_cast<int64_t>(11LL));
        auto sc_c = ui_canvas__canvas_scale(id);
        if ((((sc_c > static_cast<int64_t>(0LL)) && (cx1 > cx0)) && (cy1 > cy0))) {
          ui_canvas__canvas_clip_set(id, (cx0 / sc_c), (cy0 / sc_c), ((cx1 - cx0) / sc_c), ((cy1 - cy0) / sc_c));
        }
        {
          auto iname = ben::ffi_read_cstr(np);
          ben::ffi_free(np);
          (void)(ui_canvas__draw_icon_svg(id, iname, vulkan__r64(ip, static_cast<int64_t>(1LL)), vulkan__r64(ip, static_cast<int64_t>(2LL)), vulkan__r64(ip, static_cast<int64_t>(3LL)), vulkan__r64(ip, static_cast<int64_t>(4LL)), vulkan__r64(ip, static_cast<int64_t>(5LL)), vulkan__r64(ip, static_cast<int64_t>(6LL)), vulkan__r64(ip, static_cast<int64_t>(7LL))));
        }
        ui_canvas__canvas_clear_clip(id);
      }
      ii += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(2162);
  if (swapped) {
    {
      ben::ffi_write_i64(cslot, static_cast<int64_t>(72LL), orig_px);
    }
  }
  BEN_TRACE_LINE(2165);
  return ok;
}

void vulkan__batch_flush(int64_t id) {
  BEN_TRACE_FN("vulkan__batch_flush", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2167);
  BEN_TRACE_LINE(2168);
  (void)(vulkan__batch_flush_to(id, static_cast<int64_t>(0LL)));
}

void vulkan__batch_fill_shadow(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t spread, int64_t max_a) {
  BEN_TRACE_FN("vulkan__batch_fill_shadow", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2170);
  BEN_TRACE_LINE(2171);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2172);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2173);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(b, static_cast<int64_t>(4LL)) < static_cast<int64_t>(4096LL)))) {
    auto sc = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_scale(id)));
    auto idx = vulkan__r64(b, static_cast<int64_t>(4LL));
    auto q = (vulkan__r64(b, static_cast<int64_t>(0LL)) + (idx * static_cast<int64_t>(80LL)));
    {
      ben::ffi_memset(q, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
      ben::ffi_write_f32(q, static_cast<int64_t>(0LL), (static_cast<double>(static_cast<int32_t>(x)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(4LL), (static_cast<double>(static_cast<int32_t>((y + static_cast<int64_t>(1LL)))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(8LL), (static_cast<double>(static_cast<int32_t>(w)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(12LL), (static_cast<double>(static_cast<int32_t>(h)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>(max_a)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(48LL), (static_cast<double>(static_cast<int32_t>(rad)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(56LL), (static_cast<double>(static_cast<int32_t>(spread)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(60LL), 1.0);
      ben::ffi_write_f32(q, static_cast<int64_t>(64LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(68LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(72LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(76LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
    }
    vulkan__w64(b, static_cast<int64_t>(4LL), (idx + static_cast<int64_t>(1LL)));
    vulkan__batch_push_run(b, static_cast<int64_t>(0LL), idx);
    return;
  }
  BEN_TRACE_LINE(2194);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2195);
  ui_canvas__fill_shadow(id, x, y, w, h, rad, spread, max_a);
}

void vulkan__batch_fill_glass(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t bl, int64_t a, bool dark) {
  BEN_TRACE_FN("vulkan__batch_fill_glass", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2198);
  BEN_TRACE_LINE(2199);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2200);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2201);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(144LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(b, static_cast<int64_t>(4LL)) < static_cast<int64_t>(4096LL)))) {
    auto sc = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_scale(id)));
    auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
    auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
    auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
    auto eff_a = ((a * la) / static_cast<int64_t>(255LL));
    auto idx = vulkan__r64(b, static_cast<int64_t>(4LL));
    auto q = (vulkan__r64(b, static_cast<int64_t>(0LL)) + (idx * static_cast<int64_t>(80LL)));
    double rim = 0.42;
    double glow = 0.16;
    double sheen = 0.05;
    double dark_f = 1.0;
    double sh_op = 0.27;
    if ((!dark)) {
      rim = 0.90;
      glow = 0.32;
      sheen = 0.16;
      dark_f = 0.0;
      sh_op = 0.17;
    }
    {
      ben::ffi_memset(q, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
      ben::ffi_write_f32(q, static_cast<int64_t>(0LL), (static_cast<double>(static_cast<int32_t>((x + ldx))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(4LL), (static_cast<double>(static_cast<int32_t>((y + ldy))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(8LL), (static_cast<double>(static_cast<int32_t>(w)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(12LL), (static_cast<double>(static_cast<int32_t>(h)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(16LL), (static_cast<double>(static_cast<int32_t>(r)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(20LL), (static_cast<double>(static_cast<int32_t>(g)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(24LL), (static_cast<double>(static_cast<int32_t>(bl)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>(eff_a)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(32LL), rim);
      ben::ffi_write_f32(q, static_cast<int64_t>(36LL), glow);
      ben::ffi_write_f32(q, static_cast<int64_t>(40LL), sheen);
      ben::ffi_write_f32(q, static_cast<int64_t>(44LL), dark_f);
      ben::ffi_write_f32(q, static_cast<int64_t>(48LL), (static_cast<double>(static_cast<int32_t>(rad)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(52LL), sc);
      ben::ffi_write_f32(q, static_cast<int64_t>(56LL), (20.0 * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(60LL), sh_op);
      ben::ffi_write_f32(q, static_cast<int64_t>(64LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(68LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(72LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(76LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
    }
    vulkan__w64(b, static_cast<int64_t>(4LL), (idx + static_cast<int64_t>(1LL)));
    vulkan__batch_push_run(b, static_cast<int64_t>(3LL), idx);
    return;
  }
  BEN_TRACE_LINE(2245);
  vulkan__batch_fill_shadow(id, x, y, w, h, rad, static_cast<int64_t>(18LL), static_cast<int64_t>(115LL));
  BEN_TRACE_LINE(2246);
  vulkan__batch_fill_rect(id, x, y, w, h, rad, r, g, bl, a);
}

void vulkan__batch_fill_rect(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t bl, int64_t a) {
  BEN_TRACE_FN("vulkan__batch_fill_rect", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2248);
  BEN_TRACE_LINE(2249);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2250);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2251);
  auto is_clear = ((((((x <= static_cast<int64_t>(0LL)) && (y <= static_cast<int64_t>(0LL))) && (w >= ui_canvas__canvas_logical_w(id))) && (h >= ui_canvas__canvas_logical_h(id))) && (rad == static_cast<int64_t>(0LL))) && (a >= static_cast<int64_t>(255LL)));
  BEN_TRACE_LINE(2252);
  if ((is_clear && ((vulkan__r64(b, static_cast<int64_t>(9LL)) == static_cast<int64_t>(0LL)) || (vulkan__r64(b, static_cast<int64_t>(8LL)) != id)))) {
    vulkan__vk_lock(st);
    (void)(vulkan__vk_ensure_ready_locked(st));
    vulkan__vk_unlock(st);
    if ((vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) {
      vulkan__w64(b, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(7LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(11LL), static_cast<int64_t>(0LL));
      vulkan__w64(b, static_cast<int64_t>(8LL), id);
      vulkan__w64(b, static_cast<int64_t>(9LL), static_cast<int64_t>(1LL));
    }
  }
  BEN_TRACE_LINE(2264);
  if ((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(b, static_cast<int64_t>(4LL)) < static_cast<int64_t>(4096LL)))) {
    auto sc = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_scale(id)));
    auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
    auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
    auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
    auto eff_a = ((a * la) / static_cast<int64_t>(255LL));
    auto idx = vulkan__r64(b, static_cast<int64_t>(4LL));
    auto q = (vulkan__r64(b, static_cast<int64_t>(0LL)) + (idx * static_cast<int64_t>(80LL)));
    {
      ben::ffi_memset(q, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
      ben::ffi_write_f32(q, static_cast<int64_t>(0LL), (static_cast<double>(static_cast<int32_t>((x + ldx))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(4LL), (static_cast<double>(static_cast<int32_t>((y + ldy))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(8LL), (static_cast<double>(static_cast<int32_t>(w)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(12LL), (static_cast<double>(static_cast<int32_t>(h)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(16LL), (static_cast<double>(static_cast<int32_t>(r)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(20LL), (static_cast<double>(static_cast<int32_t>(g)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(24LL), (static_cast<double>(static_cast<int32_t>(bl)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>(eff_a)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(48LL), (static_cast<double>(static_cast<int32_t>(rad)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(64LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(68LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(72LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(76LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
    }
    vulkan__w64(b, static_cast<int64_t>(4LL), (idx + static_cast<int64_t>(1LL)));
    vulkan__batch_push_run(b, static_cast<int64_t>(0LL), idx);
    return;
  }
  BEN_TRACE_LINE(2290);
  ui_canvas__fill_rounded_rect(id, x, y, w, h, rad, r, g, bl, a);
}

void vulkan__batch_stroke_rect_w(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t bw, int64_t r, int64_t g, int64_t bl, int64_t a) {
  BEN_TRACE_FN("vulkan__batch_stroke_rect_w", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2292);
  BEN_TRACE_LINE(2293);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2294);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2295);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(b, static_cast<int64_t>(4LL)) < static_cast<int64_t>(4096LL))) && (vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
    auto sc = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_scale(id)));
    auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
    auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
    auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
    auto eff_a = ((a * la) / static_cast<int64_t>(255LL));
    auto idx = vulkan__r64(b, static_cast<int64_t>(4LL));
    auto q = (vulkan__r64(b, static_cast<int64_t>(0LL)) + (idx * static_cast<int64_t>(80LL)));
    {
      ben::ffi_memset(q, static_cast<int64_t>(0LL), static_cast<int64_t>(80LL));
      ben::ffi_write_f32(q, static_cast<int64_t>(0LL), (static_cast<double>(static_cast<int32_t>((x + ldx))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(4LL), (static_cast<double>(static_cast<int32_t>((y + ldy))) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(8LL), (static_cast<double>(static_cast<int32_t>(w)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(12LL), (static_cast<double>(static_cast<int32_t>(h)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(32LL), (static_cast<double>(static_cast<int32_t>(r)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(36LL), (static_cast<double>(static_cast<int32_t>(g)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(40LL), (static_cast<double>(static_cast<int32_t>(bl)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(44LL), (static_cast<double>(static_cast<int32_t>(eff_a)) / 255.0));
      ben::ffi_write_f32(q, static_cast<int64_t>(48LL), (static_cast<double>(static_cast<int32_t>(rad)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(52LL), (static_cast<double>(static_cast<int32_t>(bw)) * sc));
      ben::ffi_write_f32(q, static_cast<int64_t>(64LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(68LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(72LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
      ben::ffi_write_f32(q, static_cast<int64_t>(76LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
    }
    vulkan__w64(b, static_cast<int64_t>(4LL), (idx + static_cast<int64_t>(1LL)));
    vulkan__batch_push_run(b, static_cast<int64_t>(0LL), idx);
    return;
  }
  BEN_TRACE_LINE(2322);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2323);
  ui_canvas__stroke_rounded_rect_w(id, x, y, w, h, rad, bw, r, g, bl, a);
}

void vulkan__batch_stroke_rect(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t bl, int64_t a) {
  BEN_TRACE_FN("vulkan__batch_stroke_rect", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2325);
  BEN_TRACE_LINE(2326);
  vulkan__batch_stroke_rect_w(id, x, y, w, h, rad, static_cast<int64_t>(1LL), r, g, bl, a);
}

void vulkan__batch_draw_line(int64_t id, int64_t x0, int64_t y0, int64_t x1, int64_t y1, int64_t r, int64_t g, int64_t bl, int64_t a) {
  BEN_TRACE_FN("vulkan__batch_draw_line", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2328);
  BEN_TRACE_LINE(2329);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2330);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2331);
  if ((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
    if ((y0 == y1)) {
      auto lx = x0;
      auto lw = (x1 - x0);
      if ((x1 < x0)) {
        lx = x1;
        lw = (x0 - x1);
      }
      vulkan__batch_fill_rect(id, lx, y0, (lw + static_cast<int64_t>(1LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), r, g, bl, a);
      return;
    }
    if ((x0 == x1)) {
      auto ly = y0;
      auto lh = (y1 - y0);
      if ((y1 < y0)) {
        ly = y1;
        lh = (y0 - y1);
      }
      vulkan__batch_fill_rect(id, x0, ly, static_cast<int64_t>(1LL), (lh + static_cast<int64_t>(1LL)), static_cast<int64_t>(0LL), r, g, bl, a);
      return;
    }
    auto lc = vulkan__r64(b, static_cast<int64_t>(7LL));
    if ((lc < static_cast<int64_t>(1024LL))) {
      auto lp = (vulkan__r64(b, static_cast<int64_t>(3LL)) + (lc * static_cast<int64_t>(96LL)));
      vulkan__w64(lp, static_cast<int64_t>(0LL), x0);
      vulkan__w64(lp, static_cast<int64_t>(1LL), y0);
      vulkan__w64(lp, static_cast<int64_t>(2LL), x1);
      vulkan__w64(lp, static_cast<int64_t>(3LL), y1);
      vulkan__w64(lp, static_cast<int64_t>(4LL), r);
      vulkan__w64(lp, static_cast<int64_t>(5LL), g);
      vulkan__w64(lp, static_cast<int64_t>(6LL), bl);
      vulkan__w64(lp, static_cast<int64_t>(7LL), a);
      vulkan__w64(b, static_cast<int64_t>(7LL), (lc + static_cast<int64_t>(1LL)));
      return;
    }
  }
  BEN_TRACE_LINE(2361);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2362);
  ui_canvas__draw_line(id, x0, y0, x1, y1, r, g, bl, a);
}

void vulkan__batch_draw_text(int64_t id, int64_t lx, int64_t ly, const ben::String& text, int64_t lpx, bool bold, int64_t r, int64_t g, int64_t bl, int64_t a, bool mono) {
  BEN_TRACE_FN("vulkan__batch_draw_text", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2364);
  BEN_TRACE_LINE(2365);
  if (text.empty()) {
    return;
  }
  BEN_TRACE_LINE(2367);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2368);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2369);
  auto ft = ui_canvas__ft_state();
  BEN_TRACE_LINE(2370);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(ft, static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL)))) {
    auto ps = lpx;
    if ((ps < static_cast<int64_t>(6LL))) {
      ps = static_cast<int64_t>(13LL);
    }
    auto sc = ui_canvas__canvas_scale(id);
    auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
    auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
    auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
    auto px_size = (ps * sc);
    auto baseline = (((ly + ldy) * sc) + ((px_size * static_cast<int64_t>(84LL)) / static_cast<int64_t>(100LL)));
    auto pen = (((lx + ldx) * sc) * static_cast<int64_t>(64LL));
    auto fr = (static_cast<double>(static_cast<int32_t>((r % static_cast<int64_t>(256LL)))) / 255.0);
    auto fg = (static_cast<double>(static_cast<int32_t>((g % static_cast<int64_t>(256LL)))) / 255.0);
    auto fb = (static_cast<double>(static_cast<int32_t>((bl % static_cast<int64_t>(256LL)))) / 255.0);
    auto fa = (static_cast<double>(static_cast<int32_t>((((a % static_cast<int64_t>(256LL)) * la) / static_cast<int64_t>(255LL)))) / 255.0);
    auto cx0 = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id)));
    auto cy0 = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id)));
    auto cx1 = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id)));
    auto cy1 = static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id)));
    auto n = __ben_field_or_len(text);
    {
      auto cp_str = ben::ffi_cstr(text);
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < n)) {
        auto pk = ui_canvas__next_utf8_packed(cp_str, n, i);
        auto code = (pk / static_cast<int64_t>(16LL));
        auto step = (pk % static_cast<int64_t>(16LL));
        i += step;
        auto cg = ui_canvas__ft_get_glyph(ft, code, px_size, bold, mono);
        if ((cg != static_cast<int64_t>(0LL))) {
          auto bw = vulkan__r64(cg, static_cast<int64_t>(2LL));
          auto rows = vulkan__r64(cg, static_cast<int64_t>(3LL));
          if ((((bw > static_cast<int64_t>(0LL)) && (rows > static_cast<int64_t>(0LL))) && (vulkan__r64(b, static_cast<int64_t>(5LL)) < static_cast<int64_t>(16384LL)))) {
            auto axy = vulkan__vk_pack_glyph(st, cg);
            if ((axy >= static_cast<int64_t>(0LL))) {
              auto ax = (axy / static_cast<int64_t>(65536LL));
              auto ay = (axy % static_cast<int64_t>(65536LL));
              auto idx = vulkan__r64(b, static_cast<int64_t>(5LL));
              auto gg = (vulkan__r64(b, static_cast<int64_t>(1LL)) + (idx * static_cast<int64_t>(64LL)));
              auto gx = (((pen + static_cast<int64_t>(32LL)) / static_cast<int64_t>(64LL)) + vulkan__r64(cg, static_cast<int64_t>(4LL)));
              auto gy = (baseline - vulkan__r64(cg, static_cast<int64_t>(5LL)));
              ben::ffi_write_f32(gg, static_cast<int64_t>(0LL), static_cast<double>(static_cast<int32_t>(gx)));
              ben::ffi_write_f32(gg, static_cast<int64_t>(4LL), static_cast<double>(static_cast<int32_t>(gy)));
              ben::ffi_write_f32(gg, static_cast<int64_t>(8LL), static_cast<double>(static_cast<int32_t>(bw)));
              ben::ffi_write_f32(gg, static_cast<int64_t>(12LL), static_cast<double>(static_cast<int32_t>(rows)));
              ben::ffi_write_f32(gg, static_cast<int64_t>(16LL), (static_cast<double>(static_cast<int32_t>(ax)) / 2048.0));
              ben::ffi_write_f32(gg, static_cast<int64_t>(20LL), (static_cast<double>(static_cast<int32_t>(ay)) / 2048.0));
              ben::ffi_write_f32(gg, static_cast<int64_t>(24LL), (static_cast<double>(static_cast<int32_t>((ax + bw))) / 2048.0));
              ben::ffi_write_f32(gg, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>((ay + rows))) / 2048.0));
              ben::ffi_write_f32(gg, static_cast<int64_t>(32LL), fr);
              ben::ffi_write_f32(gg, static_cast<int64_t>(36LL), fg);
              ben::ffi_write_f32(gg, static_cast<int64_t>(40LL), fb);
              ben::ffi_write_f32(gg, static_cast<int64_t>(44LL), fa);
              ben::ffi_write_f32(gg, static_cast<int64_t>(48LL), cx0);
              ben::ffi_write_f32(gg, static_cast<int64_t>(52LL), cy0);
              ben::ffi_write_f32(gg, static_cast<int64_t>(56LL), cx1);
              ben::ffi_write_f32(gg, static_cast<int64_t>(60LL), cy1);
              vulkan__w64(b, static_cast<int64_t>(5LL), (idx + static_cast<int64_t>(1LL)));
              vulkan__batch_push_run(b, static_cast<int64_t>(1LL), idx);
            }
          }
          pen += vulkan__r64(cg, static_cast<int64_t>(1LL));
        }
      }
    }
    return;
  }
  BEN_TRACE_LINE(2431);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2432);
  ui_canvas__draw_text_ttf(id, lx, ly, text, lpx, bold, r, g, bl, a, mono);
}

void vulkan__batch_draw_image(int64_t id, const ben::String& path, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("vulkan__batch_draw_image", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2434);
  BEN_TRACE_LINE(2435);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2436);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2437);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(128LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(b, static_cast<int64_t>(5LL)) < static_cast<int64_t>(16384LL)))) {
    auto slot = ui_canvas__ppm_get_slot(path);
    if ((slot == static_cast<int64_t>(0LL))) {
      return;
    }
    auto axy = vulkan__vk_pack_image(st, slot);
    if ((axy >= static_cast<int64_t>(0LL))) {
      auto sc = ui_canvas__canvas_scale(id);
      auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
      auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
      auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
      auto fa = (static_cast<double>(static_cast<int32_t>(la)) / 255.0);
      auto ax = (axy / static_cast<int64_t>(65536LL));
      auto ay = (axy % static_cast<int64_t>(65536LL));
      auto iw = vulkan__r64(slot, static_cast<int64_t>(1LL));
      auto ih = vulkan__r64(slot, static_cast<int64_t>(2LL));
      auto idx = vulkan__r64(b, static_cast<int64_t>(5LL));
      auto gg = (vulkan__r64(b, static_cast<int64_t>(1LL)) + (idx * static_cast<int64_t>(64LL)));
      {
        ben::ffi_write_f32(gg, static_cast<int64_t>(0LL), static_cast<double>(static_cast<int32_t>(((x + ldx) * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(4LL), static_cast<double>(static_cast<int32_t>(((y + ldy) * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(8LL), static_cast<double>(static_cast<int32_t>((w * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(12LL), static_cast<double>(static_cast<int32_t>((h * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(16LL), (static_cast<double>(static_cast<int32_t>(ax)) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(20LL), (static_cast<double>(static_cast<int32_t>(ay)) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(24LL), (static_cast<double>(static_cast<int32_t>((ax + iw))) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>((ay + ih))) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(32LL), 1.0);
        ben::ffi_write_f32(gg, static_cast<int64_t>(36LL), 1.0);
        ben::ffi_write_f32(gg, static_cast<int64_t>(40LL), 1.0);
        ben::ffi_write_f32(gg, static_cast<int64_t>(44LL), fa);
        ben::ffi_write_f32(gg, static_cast<int64_t>(48LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(52LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(56LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(60LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
      }
      vulkan__w64(b, static_cast<int64_t>(5LL), (idx + static_cast<int64_t>(1LL)));
      vulkan__batch_push_run(b, static_cast<int64_t>(2LL), idx);
      return;
    }
  }
  BEN_TRACE_LINE(2474);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2475);
  ui_canvas__draw_image_ppm(id, path, x, y, w, h);
}

bool vulkan__batch_draw_icon(int64_t id, const ben::String& name, int64_t x, int64_t y, int64_t sz, int64_t r, int64_t g, int64_t bl, int64_t a) {
  BEN_TRACE_FN("vulkan__batch_draw_icon", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2477);
  BEN_TRACE_LINE(2478);
  auto b = vulkan__gpu_batch();
  BEN_TRACE_LINE(2479);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2480);
  if (((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(st, static_cast<int64_t>(128LL)) != static_cast<int64_t>(0LL))) && (vulkan__r64(b, static_cast<int64_t>(5LL)) < static_cast<int64_t>(16384LL)))) {
    auto sc = ui_canvas__canvas_scale(id);
    auto px = (sz * sc);
    auto slot = ui_canvas__svg_get_slot(name, px);
    if ((slot == static_cast<int64_t>(0LL))) {
      return false;
    }
    auto axy = vulkan__vk_pack_icon(st, slot);
    if ((axy >= static_cast<int64_t>(0LL))) {
      auto ax = (axy / static_cast<int64_t>(65536LL));
      auto ay = (axy % static_cast<int64_t>(65536LL));
      auto is_sym = (vulkan__r64(slot, static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL));
      double fr = 1.0;
      double fg = 1.0;
      double fb = 1.0;
      if (is_sym) {
        fr = (static_cast<double>(static_cast<int32_t>((r % static_cast<int64_t>(256LL)))) / 255.0);
        fg = (static_cast<double>(static_cast<int32_t>((g % static_cast<int64_t>(256LL)))) / 255.0);
        fb = (static_cast<double>(static_cast<int32_t>((bl % static_cast<int64_t>(256LL)))) / 255.0);
      }
      auto ua = a;
      if (((ua <= static_cast<int64_t>(0LL)) || (ua > static_cast<int64_t>(255LL)))) {
        ua = static_cast<int64_t>(255LL);
      }
      auto ldx = vulkan__r64(b, static_cast<int64_t>(14LL));
      auto ldy = vulkan__r64(b, static_cast<int64_t>(15LL));
      auto la = vulkan__r64(b, static_cast<int64_t>(16LL));
      auto fa = (static_cast<double>(static_cast<int32_t>(((ua * la) / static_cast<int64_t>(255LL)))) / 255.0);
      auto idx = vulkan__r64(b, static_cast<int64_t>(5LL));
      auto gg = (vulkan__r64(b, static_cast<int64_t>(1LL)) + (idx * static_cast<int64_t>(64LL)));
      {
        ben::ffi_write_f32(gg, static_cast<int64_t>(0LL), static_cast<double>(static_cast<int32_t>(((x + ldx) * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(4LL), static_cast<double>(static_cast<int32_t>(((y + ldy) * sc))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(8LL), static_cast<double>(static_cast<int32_t>(px)));
        ben::ffi_write_f32(gg, static_cast<int64_t>(12LL), static_cast<double>(static_cast<int32_t>(px)));
        ben::ffi_write_f32(gg, static_cast<int64_t>(16LL), (static_cast<double>(static_cast<int32_t>(ax)) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(20LL), (static_cast<double>(static_cast<int32_t>(ay)) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(24LL), (static_cast<double>(static_cast<int32_t>((ax + px))) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(28LL), (static_cast<double>(static_cast<int32_t>((ay + px))) / 1024.0));
        ben::ffi_write_f32(gg, static_cast<int64_t>(32LL), fr);
        ben::ffi_write_f32(gg, static_cast<int64_t>(36LL), fg);
        ben::ffi_write_f32(gg, static_cast<int64_t>(40LL), fb);
        ben::ffi_write_f32(gg, static_cast<int64_t>(44LL), fa);
        ben::ffi_write_f32(gg, static_cast<int64_t>(48LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x0(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(52LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y0(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(56LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_x1(id))));
        ben::ffi_write_f32(gg, static_cast<int64_t>(60LL), static_cast<double>(static_cast<int32_t>(ui_canvas__canvas_clip_y1(id))));
      }
      vulkan__w64(b, static_cast<int64_t>(5LL), (idx + static_cast<int64_t>(1LL)));
      vulkan__batch_push_run(b, static_cast<int64_t>(2LL), idx);
      return true;
    }
  }
  BEN_TRACE_LINE(2527);
  if ((((vulkan__r64(b, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)) && (vulkan__r64(b, static_cast<int64_t>(8LL)) == id)) && (vulkan__r64(b, static_cast<int64_t>(11LL)) < static_cast<int64_t>(512LL)))) {
    auto idx = vulkan__r64(b, static_cast<int64_t>(11LL));
    auto ip = (vulkan__r64(b, static_cast<int64_t>(10LL)) + (idx * static_cast<int64_t>(112LL)));
    auto nlen = __ben_field_or_len(name);
    {
      auto nbuf = ben::ffi_alloc((nlen + static_cast<int64_t>(1LL)));
      int64_t ci = static_cast<int64_t>(0LL);
      while ((ci < nlen)) {
        ben::ffi_write_u8(nbuf, ci, ben::str_byte_at(name, ci));
        ci += static_cast<int64_t>(1LL);
      }
      ben::ffi_write_u8(nbuf, nlen, static_cast<int64_t>(0LL));
      vulkan__w64(ip, static_cast<int64_t>(0LL), nbuf);
    }
    vulkan__w64(ip, static_cast<int64_t>(1LL), x);
    vulkan__w64(ip, static_cast<int64_t>(2LL), y);
    vulkan__w64(ip, static_cast<int64_t>(3LL), sz);
    vulkan__w64(ip, static_cast<int64_t>(4LL), r);
    vulkan__w64(ip, static_cast<int64_t>(5LL), g);
    vulkan__w64(ip, static_cast<int64_t>(6LL), bl);
    vulkan__w64(ip, static_cast<int64_t>(7LL), a);
    vulkan__w64(ip, static_cast<int64_t>(8LL), ui_canvas__canvas_clip_x0(id));
    vulkan__w64(ip, static_cast<int64_t>(9LL), ui_canvas__canvas_clip_y0(id));
    vulkan__w64(ip, static_cast<int64_t>(10LL), ui_canvas__canvas_clip_x1(id));
    vulkan__w64(ip, static_cast<int64_t>(11LL), ui_canvas__canvas_clip_y1(id));
    vulkan__w64(b, static_cast<int64_t>(11LL), (idx + static_cast<int64_t>(1LL)));
    return true;
  }
  BEN_TRACE_LINE(2553);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(2554);
  return ui_canvas__draw_icon_svg(id, name, x, y, sz, r, g, bl, a);
}

VulkanLoader vulkan__load() {
  BEN_TRACE_FN("vulkan__load", "/home/ben/src/benos/benlang/stdlib/vulkan.ben", 2560);
  BEN_TRACE_LINE(2561);
  auto st = vulkan__vk_state();
  BEN_TRACE_LINE(2562);
  vulkan__vk_lock(st);
  BEN_TRACE_LINE(2563);
  auto r = vulkan__vk_ensure_ready_locked(st);
  BEN_TRACE_LINE(2564);
  vulkan__vk_unlock(st);
  BEN_TRACE_LINE(2565);
  return VulkanLoader{ben::move(r)};
}


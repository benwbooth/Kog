#include "ben_common.hpp"

bool SvgLoader__is_ready(const SvgLoader& self) {
  BEN_TRACE_FN("SvgLoader__is_ready", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1086);
  BEN_TRACE_LINE(1087);
  return (((Lib__is_loaded(self.rsvg) && Lib__is_loaded(self.cairo)) && (self.fn_new_from_file != static_cast<int64_t>(0LL))) && (self.fn_surf_create != static_cast<int64_t>(0LL)));
}

int64_t SvgLoader__rasterize_file(const SvgLoader& self, const ben::String& path, int64_t size) {
  BEN_TRACE_FN("SvgLoader__rasterize_file", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1089);
  BEN_TRACE_LINE(1090);
  if ((((!SvgLoader__is_ready(self)) || (size <= static_cast<int64_t>(0LL))) || path.empty())) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1092);
  int64_t out_buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1093);
  {
    auto handle = ben::ffi_call2(self.fn_new_from_file, ben::ffi_cstr(path), static_cast<int64_t>(0LL));
    if ((handle != static_cast<int64_t>(0LL))) {
      auto stride = (size * static_cast<int64_t>(4LL));
      auto buf = ben::ffi_alloc((stride * size));
      ben::ffi_memset(buf, static_cast<int64_t>(0LL), (stride * size));
      auto surf = ben::ffi_call5(self.fn_surf_create, buf, static_cast<int64_t>(0LL), size, size, stride);
      if ((surf != static_cast<int64_t>(0LL))) {
        auto cr = ben::ffi_call1(self.fn_cairo_create, surf);
        if ((cr != static_cast<int64_t>(0LL))) {
          auto sz_f = static_cast<double>(static_cast<int32_t>(size));
          auto vp = RsvgRectangle{0.0, 0.0, sz_f, sz_f};
          (void)(ben::ffi_call4(self.fn_render_doc, handle, cr, reinterpret_cast<int64_t>(&(vp)), static_cast<int64_t>(0LL)));
          (void)(ben::ffi_call1(self.fn_surf_flush, surf));
          (void)(ben::ffi_call1(self.fn_cairo_destroy, cr));
          out_buf = buf;
        }
        (void)(ben::ffi_call1(self.fn_surf_destroy, surf));
      }
      if ((out_buf == static_cast<int64_t>(0LL))) {
        ben::ffi_free(buf);
      }
      if ((self.fn_g_object_unref != static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call1(self.fn_g_object_unref, handle));
      }
    }
  }
  BEN_TRACE_LINE(1114);
  return out_buf;
}


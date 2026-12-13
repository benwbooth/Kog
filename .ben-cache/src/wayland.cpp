#include "ben_common.hpp"

int64_t wayland__sget(int64_t p, int64_t idx) {
  BEN_TRACE_FN("wayland__sget", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 42);
  BEN_TRACE_LINE(43);
  return ben::ffi_read_i64(p, (idx * static_cast<int64_t>(8LL)));
}

void wayland__sset(int64_t p, int64_t idx, int64_t v) {
  BEN_TRACE_FN("wayland__sset", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 46);
  BEN_TRACE_LINE(47);
  {
    ben::ffi_write_i64(p, (idx * static_cast<int64_t>(8LL)), v);
  }
}

int64_t wayland__wl_state() {
  BEN_TRACE_FN("wayland__wl_state", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 50);
  BEN_TRACE_LINE(51);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(52);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(0LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(80LL) * static_cast<int64_t>(8LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(80LL) * static_cast<int64_t>(8LL)));
      wayland__sset(p, static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
      wayland__sset(p, static_cast<int64_t>(1LL), static_cast<int64_t>(2LL));
      wayland__sset(p, static_cast<int64_t>(33LL), static_cast<int64_t>(1LL));
      wayland__sset(p, static_cast<int64_t>(42LL), (-static_cast<int64_t>(1LL)));
      wayland__sset(p, static_cast<int64_t>(43LL), (-static_cast<int64_t>(1LL)));
      auto h = ben::ffi_dlopen(ben::String("libc.so.6"));
      wayland__sset(p, static_cast<int64_t>(44LL), ben::ffi_dlsym(h, ben::String("socket")));
      wayland__sset(p, static_cast<int64_t>(45LL), ben::ffi_dlsym(h, ben::String("connect")));
      wayland__sset(p, static_cast<int64_t>(46LL), ben::ffi_dlsym(h, ben::String("send")));
      wayland__sset(p, static_cast<int64_t>(47LL), ben::ffi_dlsym(h, ben::String("sendmsg")));
      wayland__sset(p, static_cast<int64_t>(48LL), ben::ffi_dlsym(h, ben::String("recv")));
      wayland__sset(p, static_cast<int64_t>(49LL), ben::ffi_dlsym(h, ben::String("poll")));
      wayland__sset(p, static_cast<int64_t>(50LL), ben::ffi_dlsym(h, ben::String("pipe")));
      wayland__sset(p, static_cast<int64_t>(51LL), ben::ffi_dlsym(h, ben::String("fcntl")));
      wayland__sset(p, static_cast<int64_t>(52LL), ben::ffi_dlsym(h, ben::String("read")));
      wayland__sset(p, static_cast<int64_t>(53LL), ben::ffi_dlsym(h, ben::String("write")));
      wayland__sset(p, static_cast<int64_t>(54LL), ben::ffi_dlsym(h, ben::String("close")));
      wayland__sset(p, static_cast<int64_t>(55LL), ben::ffi_dlsym(h, ben::String("memfd_create")));
      wayland__sset(p, static_cast<int64_t>(56LL), ben::ffi_dlsym(h, ben::String("ftruncate")));
      wayland__sset(p, static_cast<int64_t>(57LL), ben::ffi_dlsym(h, ben::String("mmap")));
      wayland__sset(p, static_cast<int64_t>(58LL), ben::ffi_dlsym(h, ben::String("munmap")));
      ben::ffi_global_set(static_cast<int64_t>(0LL), p);
    }
  }
  BEN_TRACE_LINE(79);
  return p;
}

int64_t wayland__alloc_id(int64_t p) {
  BEN_TRACE_FN("wayland__alloc_id", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 81);
  BEN_TRACE_LINE(82);
  auto id = wayland__sget(p, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(83);
  wayland__sset(p, static_cast<int64_t>(1LL), (id + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(84);
  return id;
}

WireMsg wayland__begin(int64_t obj_id, int64_t opcode) {
  BEN_TRACE_FN("wayland__begin", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 89);
  BEN_TRACE_LINE(90);
  ben::Array<int64_t> w;
  BEN_TRACE_LINE(91);
  w.push_back(obj_id);
  BEN_TRACE_LINE(92);
  w.push_back(opcode);
  BEN_TRACE_LINE(93);
  return WireMsg{ben::move(w)};
}

ben::Array<int64_t> wayland__encode_get_registry(int64_t new_registry_id) {
  BEN_TRACE_FN("wayland__encode_get_registry", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 133);
  BEN_TRACE_LINE(134);
  auto m = wayland__begin(static_cast<int64_t>(1LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(135);
  WireMsg__push_u32(m, new_registry_id);
  BEN_TRACE_LINE(136);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_display_sync(int64_t callback_id) {
  BEN_TRACE_FN("wayland__encode_display_sync", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 138);
  BEN_TRACE_LINE(139);
  auto m = wayland__begin(static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(140);
  WireMsg__push_u32(m, callback_id);
  BEN_TRACE_LINE(141);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_registry_bind(int64_t reg_id, int64_t name, const ben::String& iface, int64_t version, int64_t new_id) {
  BEN_TRACE_FN("wayland__encode_registry_bind", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 143);
  BEN_TRACE_LINE(144);
  auto m = wayland__begin(reg_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(145);
  WireMsg__push_u32(m, name);
  BEN_TRACE_LINE(146);
  WireMsg__push_str(m, iface);
  BEN_TRACE_LINE(147);
  WireMsg__push_u32(m, version);
  BEN_TRACE_LINE(148);
  WireMsg__push_u32(m, new_id);
  BEN_TRACE_LINE(149);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_create_surface(int64_t comp_id, int64_t surf_id) {
  BEN_TRACE_FN("wayland__encode_create_surface", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 151);
  BEN_TRACE_LINE(152);
  auto m = wayland__begin(comp_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(153);
  WireMsg__push_u32(m, surf_id);
  BEN_TRACE_LINE(154);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_create_pool(int64_t shm_id, int64_t pool_id, int64_t size) {
  BEN_TRACE_FN("wayland__encode_create_pool", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 156);
  BEN_TRACE_LINE(157);
  auto m = wayland__begin(shm_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(158);
  WireMsg__push_u32(m, pool_id);
  BEN_TRACE_LINE(159);
  WireMsg__push_u32(m, size);
  BEN_TRACE_LINE(160);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_create_buffer(int64_t pool_id, int64_t buf_id, int64_t offset, int64_t w, int64_t h, int64_t stride, int64_t format) {
  BEN_TRACE_FN("wayland__encode_create_buffer", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 162);
  BEN_TRACE_LINE(163);
  auto m = wayland__begin(pool_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(164);
  WireMsg__push_u32(m, buf_id);
  BEN_TRACE_LINE(165);
  WireMsg__push_u32(m, offset);
  BEN_TRACE_LINE(166);
  WireMsg__push_u32(m, w);
  BEN_TRACE_LINE(167);
  WireMsg__push_u32(m, h);
  BEN_TRACE_LINE(168);
  WireMsg__push_u32(m, stride);
  BEN_TRACE_LINE(169);
  WireMsg__push_u32(m, format);
  BEN_TRACE_LINE(170);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_surface_attach(int64_t surf_id, int64_t buf_id, int64_t x, int64_t y) {
  BEN_TRACE_FN("wayland__encode_surface_attach", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 172);
  BEN_TRACE_LINE(173);
  auto m = wayland__begin(surf_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(174);
  WireMsg__push_u32(m, buf_id);
  BEN_TRACE_LINE(175);
  WireMsg__push_u32(m, x);
  BEN_TRACE_LINE(176);
  WireMsg__push_u32(m, y);
  BEN_TRACE_LINE(177);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_surface_damage(int64_t surf_id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("wayland__encode_surface_damage", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 179);
  BEN_TRACE_LINE(180);
  auto m = wayland__begin(surf_id, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(181);
  WireMsg__push_u32(m, x);
  BEN_TRACE_LINE(182);
  WireMsg__push_u32(m, y);
  BEN_TRACE_LINE(183);
  WireMsg__push_u32(m, w);
  BEN_TRACE_LINE(184);
  WireMsg__push_u32(m, h);
  BEN_TRACE_LINE(185);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_surface_set_buffer_scale(int64_t surf_id, int64_t scale) {
  BEN_TRACE_FN("wayland__encode_surface_set_buffer_scale", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 187);
  BEN_TRACE_LINE(188);
  auto m = wayland__begin(surf_id, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(189);
  WireMsg__push_u32(m, scale);
  BEN_TRACE_LINE(190);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_surface_commit(int64_t surf_id) {
  BEN_TRACE_FN("wayland__encode_surface_commit", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 192);
  BEN_TRACE_LINE(193);
  auto m = wayland__begin(surf_id, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(194);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_surface_frame(int64_t surf_id, int64_t cb_id) {
  BEN_TRACE_FN("wayland__encode_surface_frame", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 196);
  BEN_TRACE_LINE(197);
  auto m = wayland__begin(surf_id, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(198);
  WireMsg__push_u32(m, cb_id);
  BEN_TRACE_LINE(199);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_dmabuf_create_params(int64_t dmabuf_id, int64_t params_id) {
  BEN_TRACE_FN("wayland__encode_dmabuf_create_params", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 202);
  BEN_TRACE_LINE(203);
  auto m = wayland__begin(dmabuf_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(204);
  WireMsg__push_u32(m, params_id);
  BEN_TRACE_LINE(205);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_dmabuf_params_add(int64_t params_id, int64_t stride) {
  BEN_TRACE_FN("wayland__encode_dmabuf_params_add", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 207);
  BEN_TRACE_LINE(209);
  auto m = wayland__begin(params_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(210);
  WireMsg__push_u32(m, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(211);
  WireMsg__push_u32(m, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(212);
  WireMsg__push_u32(m, stride);
  BEN_TRACE_LINE(213);
  WireMsg__push_u32(m, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(214);
  WireMsg__push_u32(m, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(215);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_dmabuf_params_create_immed(int64_t params_id, int64_t buf_id, int64_t w, int64_t h) {
  BEN_TRACE_FN("wayland__encode_dmabuf_params_create_immed", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 217);
  BEN_TRACE_LINE(219);
  auto m = wayland__begin(params_id, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(220);
  WireMsg__push_u32(m, buf_id);
  BEN_TRACE_LINE(221);
  WireMsg__push_u32(m, w);
  BEN_TRACE_LINE(222);
  WireMsg__push_u32(m, h);
  BEN_TRACE_LINE(223);
  WireMsg__push_u32(m, static_cast<int64_t>(875713112LL));
  BEN_TRACE_LINE(224);
  WireMsg__push_u32(m, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(225);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_dmabuf_params_destroy(int64_t params_id) {
  BEN_TRACE_FN("wayland__encode_dmabuf_params_destroy", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 227);
  BEN_TRACE_LINE(228);
  auto m = wayland__begin(params_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(229);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_get_surface(int64_t wm_base_id, int64_t xdg_surf_id, int64_t surf_id) {
  BEN_TRACE_FN("wayland__encode_xdg_get_surface", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 231);
  BEN_TRACE_LINE(232);
  auto m = wayland__begin(wm_base_id, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(233);
  WireMsg__push_u32(m, xdg_surf_id);
  BEN_TRACE_LINE(234);
  WireMsg__push_u32(m, surf_id);
  BEN_TRACE_LINE(235);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_get_toplevel(int64_t xdg_surf_id, int64_t toplevel_id) {
  BEN_TRACE_FN("wayland__encode_xdg_get_toplevel", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 237);
  BEN_TRACE_LINE(238);
  auto m = wayland__begin(xdg_surf_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(239);
  WireMsg__push_u32(m, toplevel_id);
  BEN_TRACE_LINE(240);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_set_title(int64_t toplevel_id, const ben::String& title) {
  BEN_TRACE_FN("wayland__encode_xdg_set_title", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 242);
  BEN_TRACE_LINE(243);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(244);
  WireMsg__push_str(m, title);
  BEN_TRACE_LINE(245);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_set_app_id(int64_t toplevel_id, const ben::String& app_id) {
  BEN_TRACE_FN("wayland__encode_xdg_set_app_id", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 247);
  BEN_TRACE_LINE(248);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(249);
  WireMsg__push_str(m, app_id);
  BEN_TRACE_LINE(250);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_move(int64_t toplevel_id, int64_t seat_id, int64_t serial) {
  BEN_TRACE_FN("wayland__encode_xdg_move", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 252);
  BEN_TRACE_LINE(253);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(254);
  WireMsg__push_u32(m, seat_id);
  BEN_TRACE_LINE(255);
  WireMsg__push_u32(m, serial);
  BEN_TRACE_LINE(256);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_set_maximized(int64_t toplevel_id) {
  BEN_TRACE_FN("wayland__encode_xdg_set_maximized", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 258);
  BEN_TRACE_LINE(259);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(260);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_unset_maximized(int64_t toplevel_id) {
  BEN_TRACE_FN("wayland__encode_xdg_unset_maximized", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 262);
  BEN_TRACE_LINE(263);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(264);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_set_minimized(int64_t toplevel_id) {
  BEN_TRACE_FN("wayland__encode_xdg_set_minimized", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 266);
  BEN_TRACE_LINE(267);
  auto m = wayland__begin(toplevel_id, static_cast<int64_t>(13LL));
  BEN_TRACE_LINE(268);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_ack_configure(int64_t xdg_surf_id, int64_t serial) {
  BEN_TRACE_FN("wayland__encode_xdg_ack_configure", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 270);
  BEN_TRACE_LINE(271);
  auto m = wayland__begin(xdg_surf_id, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(272);
  WireMsg__push_u32(m, serial);
  BEN_TRACE_LINE(273);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_xdg_pong(int64_t wm_base_id, int64_t serial) {
  BEN_TRACE_FN("wayland__encode_xdg_pong", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 275);
  BEN_TRACE_LINE(276);
  auto m = wayland__begin(wm_base_id, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(277);
  WireMsg__push_u32(m, serial);
  BEN_TRACE_LINE(278);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_deco_get(int64_t mgr_id, int64_t deco_id, int64_t toplevel_id) {
  BEN_TRACE_FN("wayland__encode_deco_get", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 280);
  BEN_TRACE_LINE(281);
  auto m = wayland__begin(mgr_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(282);
  WireMsg__push_u32(m, deco_id);
  BEN_TRACE_LINE(283);
  WireMsg__push_u32(m, toplevel_id);
  BEN_TRACE_LINE(284);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_deco_set_mode(int64_t deco_id, int64_t mode) {
  BEN_TRACE_FN("wayland__encode_deco_set_mode", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 286);
  BEN_TRACE_LINE(287);
  auto m = wayland__begin(deco_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(288);
  WireMsg__push_u32(m, mode);
  BEN_TRACE_LINE(289);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_appmenu_create(int64_t mgr_id, int64_t menu_id, int64_t surf_id) {
  BEN_TRACE_FN("wayland__encode_appmenu_create", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 291);
  BEN_TRACE_LINE(292);
  auto m = wayland__begin(mgr_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(293);
  WireMsg__push_u32(m, menu_id);
  BEN_TRACE_LINE(294);
  WireMsg__push_u32(m, surf_id);
  BEN_TRACE_LINE(295);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_appmenu_set_address(int64_t menu_id, const ben::String& service, const ben::String& path) {
  BEN_TRACE_FN("wayland__encode_appmenu_set_address", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 297);
  BEN_TRACE_LINE(298);
  auto m = wayland__begin(menu_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(299);
  WireMsg__push_str(m, service);
  BEN_TRACE_LINE(300);
  WireMsg__push_str(m, path);
  BEN_TRACE_LINE(301);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_frac_get(int64_t mgr_id, int64_t frac_id, int64_t surf_id) {
  BEN_TRACE_FN("wayland__encode_frac_get", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 303);
  BEN_TRACE_LINE(304);
  auto m = wayland__begin(mgr_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(305);
  WireMsg__push_u32(m, frac_id);
  BEN_TRACE_LINE(306);
  WireMsg__push_u32(m, surf_id);
  BEN_TRACE_LINE(307);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_seat_get_pointer(int64_t seat_id, int64_t ptr_id) {
  BEN_TRACE_FN("wayland__encode_seat_get_pointer", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 309);
  BEN_TRACE_LINE(310);
  auto m = wayland__begin(seat_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(311);
  WireMsg__push_u32(m, ptr_id);
  BEN_TRACE_LINE(312);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_seat_get_keyboard(int64_t seat_id, int64_t kbd_id) {
  BEN_TRACE_FN("wayland__encode_seat_get_keyboard", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 314);
  BEN_TRACE_LINE(315);
  auto m = wayland__begin(seat_id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(316);
  WireMsg__push_u32(m, kbd_id);
  BEN_TRACE_LINE(317);
  return WireMsg__finish(m);
}

ben::Array<int64_t> wayland__encode_get_layer_surface(int64_t layer_shell_id, int64_t layer_surf_id, int64_t surf_id, int64_t output_id, int64_t layer, const ben::String& ns) {
  BEN_TRACE_FN("wayland__encode_get_layer_surface", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 319);
  BEN_TRACE_LINE(320);
  auto m = wayland__begin(layer_shell_id, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(321);
  WireMsg__push_u32(m, layer_surf_id);
  BEN_TRACE_LINE(322);
  WireMsg__push_u32(m, surf_id);
  BEN_TRACE_LINE(323);
  WireMsg__push_u32(m, output_id);
  BEN_TRACE_LINE(324);
  WireMsg__push_u32(m, layer);
  BEN_TRACE_LINE(325);
  WireMsg__push_str(m, ns);
  BEN_TRACE_LINE(326);
  return WireMsg__finish(m);
}

bool wayland__send_words(int64_t p, const ben::Array<int64_t>& words) {
  BEN_TRACE_FN("wayland__send_words", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 328);
  BEN_TRACE_LINE(329);
  auto fd = wayland__sget(p, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(330);
  if (((fd < static_cast<int64_t>(0LL)) || words.empty())) {
    return false;
  }
  BEN_TRACE_LINE(332);
  auto nbytes = (__ben_field_or_len(words) * static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(333);
  auto ok = false;
  BEN_TRACE_LINE(334);
  {
    auto buf = ben::ffi_alloc(nbytes);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(words))) {
      ben::ffi_write_i32(buf, (i * static_cast<int64_t>(4LL)), words[i]);
      i += static_cast<int64_t>(1LL);
    }
    auto sent = ben::ffi_call4(wayland__sget(p, static_cast<int64_t>(46LL)), fd, buf, nbytes, static_cast<int64_t>(16384LL));
    ben::ffi_free(buf);
    ok = (sent == nbytes);
  }
  BEN_TRACE_LINE(343);
  return ok;
}

bool wayland__send_words_fd(int64_t p, const ben::Array<int64_t>& words, int64_t pass_fd) {
  BEN_TRACE_FN("wayland__send_words_fd", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 345);
  BEN_TRACE_LINE(346);
  auto fd = wayland__sget(p, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(347);
  if (((fd < static_cast<int64_t>(0LL)) || words.empty())) {
    return false;
  }
  BEN_TRACE_LINE(349);
  auto nbytes = (__ben_field_or_len(words) * static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(350);
  auto ok = false;
  BEN_TRACE_LINE(351);
  {
    auto buf = ben::ffi_alloc(nbytes);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(words))) {
      ben::ffi_write_i32(buf, (i * static_cast<int64_t>(4LL)), words[i]);
      i += static_cast<int64_t>(1LL);
    }
    auto cmsg = ben::ffi_alloc(static_cast<int64_t>(24LL));
    ben::ffi_memset(cmsg, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL));
    ben::ffi_write_i64(cmsg, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL));
    ben::ffi_write_i32(cmsg, static_cast<int64_t>(8LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(cmsg, static_cast<int64_t>(12LL), static_cast<int64_t>(1LL));
    ben::ffi_write_i32(cmsg, static_cast<int64_t>(16LL), pass_fd);
    auto iov = Iovec{buf, nbytes};
    auto hdr = MsgHdr{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), reinterpret_cast<int64_t>(&(iov)), static_cast<int64_t>(1LL), cmsg, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
    auto sent = ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(47LL)), fd, reinterpret_cast<int64_t>(&(hdr)), static_cast<int64_t>(16384LL));
    ben::ffi_free(cmsg);
    ben::ffi_free(buf);
    ok = (sent == nbytes);
  }
  BEN_TRACE_LINE(370);
  return ok;
}

void wayland__ensure_wake_pipe(int64_t p) {
  BEN_TRACE_FN("wayland__ensure_wake_pipe", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 372);
  BEN_TRACE_LINE(373);
  if ((wayland__sget(p, static_cast<int64_t>(42LL)) >= static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(375);
  {
    auto fds = ben::ffi_alloc(static_cast<int64_t>(8LL));
    if ((ben::ffi_call1(wayland__sget(p, static_cast<int64_t>(50LL)), fds) == static_cast<int64_t>(0LL))) {
      auto rfd = ben::ffi_read_i32(fds, static_cast<int64_t>(0LL));
      auto wfd = ben::ffi_read_i32(fds, static_cast<int64_t>(4LL));
      (void)(ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(51LL)), rfd, static_cast<int64_t>(4LL), static_cast<int64_t>(2048LL)));
      (void)(ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(51LL)), wfd, static_cast<int64_t>(4LL), static_cast<int64_t>(2048LL)));
      (void)(ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(51LL)), rfd, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL)));
      (void)(ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(51LL)), wfd, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL)));
      wayland__sset(p, static_cast<int64_t>(42LL), rfd);
      wayland__sset(p, static_cast<int64_t>(43LL), wfd);
    }
    ben::ffi_free(fds);
  }
}

void wayland__wake_ui() {
  BEN_TRACE_FN("wayland__wake_ui", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 389);
  BEN_TRACE_LINE(390);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(391);
  wayland__ensure_wake_pipe(p);
  BEN_TRACE_LINE(392);
  auto wfd = wayland__sget(p, static_cast<int64_t>(43LL));
  BEN_TRACE_LINE(393);
  if ((wfd >= static_cast<int64_t>(0LL))) {
    {
      auto b = ben::ffi_alloc(static_cast<int64_t>(1LL));
      ben::ffi_write_u8(b, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
      (void)(ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(53LL)), wfd, b, static_cast<int64_t>(1LL)));
      ben::ffi_free(b);
    }
  }
}

bool wayland__connect_default(int64_t p) {
  BEN_TRACE_FN("wayland__connect_default", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 400);
  BEN_TRACE_LINE(401);
  auto rt = ben::or_else(ben::env_get(ben::String("XDG_RUNTIME_DIR")), ben::String(""));
  BEN_TRACE_LINE(402);
  if (rt.empty()) {
    return false;
  }
  BEN_TRACE_LINE(404);
  auto disp = ben::or_else(ben::env_get(ben::String("WAYLAND_DISPLAY")), ben::String("wayland-0"));
  BEN_TRACE_LINE(405);
  auto path = (ben::to_str(rt) + ben::String("/") + ben::to_str(disp));
  BEN_TRACE_LINE(406);
  auto ok = false;
  BEN_TRACE_LINE(407);
  {
    auto sfd = ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(44LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(524289LL), static_cast<int64_t>(0LL));
    if ((sfd >= static_cast<int64_t>(0LL))) {
      auto addr = ben::ffi_alloc(static_cast<int64_t>(110LL));
      ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(110LL));
      ben::ffi_write_u8(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
      ben::ffi_write_u8(addr, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
      auto plen = __ben_field_or_len(path);
      if ((plen > static_cast<int64_t>(107LL))) {
        plen = static_cast<int64_t>(107LL);
      }
      ben::ffi_memcpy((addr + static_cast<int64_t>(2LL)), ben::ffi_cstr(path), plen);
      auto rc = ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(45LL)), sfd, addr, static_cast<int64_t>(110LL));
      ben::ffi_free(addr);
      if ((rc == static_cast<int64_t>(0LL))) {
        wayland__sset(p, static_cast<int64_t>(0LL), sfd);
        ok = true;
      } else {
        (void)(ben::ffi_call1(wayland__sget(p, static_cast<int64_t>(54LL)), sfd));
      }
    }
  }
  BEN_TRACE_LINE(425);
  return ok;
}

bool wayland__discover_globals(int64_t p) {
  BEN_TRACE_FN("wayland__discover_globals", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 427);
  BEN_TRACE_LINE(428);
  auto reg_id = wayland__alloc_id(p);
  BEN_TRACE_LINE(429);
  auto sync_cb = wayland__alloc_id(p);
  BEN_TRACE_LINE(430);
  wayland__sset(p, static_cast<int64_t>(2LL), reg_id);
  BEN_TRACE_LINE(431);
  if ((!wayland__send_words(p, wayland__encode_get_registry(reg_id)))) {
    return false;
  }
  BEN_TRACE_LINE(433);
  if ((!wayland__send_words(p, wayland__encode_display_sync(sync_cb)))) {
    return false;
  }
  BEN_TRACE_LINE(435);
  auto fd = wayland__sget(p, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(436);
  auto done = false;
  BEN_TRACE_LINE(437);
  {
    auto rbuf = ben::ffi_alloc(static_cast<int64_t>(16384LL));
    while ((!done)) {
      auto n = ben::ffi_call4(wayland__sget(p, static_cast<int64_t>(48LL)), fd, rbuf, static_cast<int64_t>(16384LL), static_cast<int64_t>(0LL));
      if ((n <= static_cast<int64_t>(0LL))) {
        break;
      }
      auto words = (n / static_cast<int64_t>(4LL));
      int64_t i = static_cast<int64_t>(0LL);
      while (((i + static_cast<int64_t>(2LL)) <= words)) {
        auto obj = ben::ffi_read_u32(rbuf, (i * static_cast<int64_t>(4LL)));
        auto sz_op = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(1LL)) * static_cast<int64_t>(4LL)));
        auto op = (sz_op % static_cast<int64_t>(65536LL));
        auto msg_words = ((sz_op / static_cast<int64_t>(65536LL)) / static_cast<int64_t>(4LL));
        if (((msg_words < static_cast<int64_t>(2LL)) || ((i + msg_words) > words))) {
          break;
        }
        if ((((obj == reg_id) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(5LL)))) {
          auto gname = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL)));
          auto slen = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL)));
          auto sw = ((slen + static_cast<int64_t>(3LL)) / static_cast<int64_t>(4LL));
          if ((((i + static_cast<int64_t>(4LL)) + sw) < (i + msg_words))) {
            auto iface = ben::ffi_read_cstr((rbuf + ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL))));
            auto ver = ben::ffi_read_u32(rbuf, (((i + static_cast<int64_t>(4LL)) + sw) * static_cast<int64_t>(4LL)));
            if (((iface == ben::String("wl_compositor")) && (wayland__sget(p, static_cast<int64_t>(3LL)) == static_cast<int64_t>(0LL)))) {
              auto cid = wayland__alloc_id(p);
              wayland__sset(p, static_cast<int64_t>(3LL), cid);
              auto bv = ver;
              if ((bv > static_cast<int64_t>(4LL))) {
                bv = static_cast<int64_t>(4LL);
              }
              (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, bv, cid)));
            } else {
              if (((iface == ben::String("wl_shm")) && (wayland__sget(p, static_cast<int64_t>(4LL)) == static_cast<int64_t>(0LL)))) {
                auto sid = wayland__alloc_id(p);
                wayland__sset(p, static_cast<int64_t>(4LL), sid);
                (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, static_cast<int64_t>(1LL), sid)));
              } else {
                if (((iface == ben::String("zwp_linux_dmabuf_v1")) && (wayland__sget(p, static_cast<int64_t>(61LL)) == static_cast<int64_t>(0LL)))) {
                  if ((ver >= static_cast<int64_t>(2LL))) {
                    auto dmid = wayland__alloc_id(p);
                    wayland__sset(p, static_cast<int64_t>(61LL), dmid);
                    auto dv = ver;
                    if ((dv > static_cast<int64_t>(3LL))) {
                      dv = static_cast<int64_t>(3LL);
                    }
                    (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, dv, dmid)));
                  }
                } else {
                  if (((iface == ben::String("xdg_wm_base")) && (wayland__sget(p, static_cast<int64_t>(5LL)) == static_cast<int64_t>(0LL)))) {
                    auto xid = wayland__alloc_id(p);
                    wayland__sset(p, static_cast<int64_t>(5LL), xid);
                    (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, static_cast<int64_t>(1LL), xid)));
                  } else {
                    if (((iface == ben::String("zxdg_decoration_manager_v1")) && (wayland__sget(p, static_cast<int64_t>(6LL)) == static_cast<int64_t>(0LL)))) {
                      auto did = wayland__alloc_id(p);
                      wayland__sset(p, static_cast<int64_t>(6LL), did);
                      (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, static_cast<int64_t>(1LL), did)));
                    } else {
                      if (((iface == ben::String("org_kde_kwin_appmenu_manager")) && (wayland__sget(p, static_cast<int64_t>(8LL)) == static_cast<int64_t>(0LL)))) {
                        auto aid = wayland__alloc_id(p);
                        wayland__sset(p, static_cast<int64_t>(8LL), aid);
                        (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, static_cast<int64_t>(1LL), aid)));
                      } else {
                        if (((iface == ben::String("wp_fractional_scale_manager_v1")) && (wayland__sget(p, static_cast<int64_t>(10LL)) == static_cast<int64_t>(0LL)))) {
                          auto fid = wayland__alloc_id(p);
                          wayland__sset(p, static_cast<int64_t>(10LL), fid);
                          (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, static_cast<int64_t>(1LL), fid)));
                        } else {
                          if (((iface == ben::String("wl_seat")) && (wayland__sget(p, static_cast<int64_t>(12LL)) == static_cast<int64_t>(0LL)))) {
                            auto seid = wayland__alloc_id(p);
                            wayland__sset(p, static_cast<int64_t>(12LL), seid);
                            auto bv = ver;
                            if ((bv > static_cast<int64_t>(5LL))) {
                              bv = static_cast<int64_t>(5LL);
                            }
                            (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, bv, seid)));
                            auto pid = wayland__alloc_id(p);
                            auto kid = wayland__alloc_id(p);
                            wayland__sset(p, static_cast<int64_t>(13LL), pid);
                            wayland__sset(p, static_cast<int64_t>(14LL), kid);
                            (void)(wayland__send_words(p, wayland__encode_seat_get_pointer(seid, pid)));
                            (void)(wayland__send_words(p, wayland__encode_seat_get_keyboard(seid, kid)));
                          } else {
                            if (((iface == ben::String("wl_output")) && (wayland__sget(p, static_cast<int64_t>(15LL)) == static_cast<int64_t>(0LL)))) {
                              auto oid = wayland__alloc_id(p);
                              wayland__sset(p, static_cast<int64_t>(15LL), oid);
                              auto bv = ver;
                              if ((bv > static_cast<int64_t>(2LL))) {
                                bv = static_cast<int64_t>(2LL);
                              }
                              (void)(wayland__send_words(p, wayland__encode_registry_bind(reg_id, gname, iface, bv, oid)));
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        } else {
          if (((obj == sync_cb) && (op == static_cast<int64_t>(0LL)))) {
            done = true;
          }
        }
        i += msg_words;
      }
    }
    ben::ffi_free(rbuf);
  }
  BEN_TRACE_LINE(518);
  return ((wayland__sget(p, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)) && (wayland__sget(p, static_cast<int64_t>(4LL)) != static_cast<int64_t>(0LL)));
}

bool wayland__window_open_app(const ben::String& title, const ben::String& app_id, bool frameless) {
  BEN_TRACE_FN("wayland__window_open_app", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 520);
  BEN_TRACE_LINE(521);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(522);
  if ((!wayland__connect_default(p))) {
    return false;
  }
  BEN_TRACE_LINE(524);
  if ((!wayland__discover_globals(p))) {
    return false;
  }
  BEN_TRACE_LINE(526);
  if ((wayland__sget(p, static_cast<int64_t>(5LL)) == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(528);
  auto surf_id = wayland__alloc_id(p);
  BEN_TRACE_LINE(529);
  auto xdg_surf = wayland__alloc_id(p);
  BEN_TRACE_LINE(530);
  auto toplevel = wayland__alloc_id(p);
  BEN_TRACE_LINE(531);
  wayland__sset(p, static_cast<int64_t>(16LL), surf_id);
  BEN_TRACE_LINE(532);
  wayland__sset(p, static_cast<int64_t>(17LL), xdg_surf);
  BEN_TRACE_LINE(533);
  wayland__sset(p, static_cast<int64_t>(18LL), toplevel);
  BEN_TRACE_LINE(534);
  (void)(wayland__send_words(p, wayland__encode_create_surface(wayland__sget(p, static_cast<int64_t>(3LL)), surf_id)));
  BEN_TRACE_LINE(535);
  (void)(wayland__send_words(p, wayland__encode_xdg_get_surface(wayland__sget(p, static_cast<int64_t>(5LL)), xdg_surf, surf_id)));
  BEN_TRACE_LINE(536);
  (void)(wayland__send_words(p, wayland__encode_xdg_get_toplevel(xdg_surf, toplevel)));
  BEN_TRACE_LINE(537);
  (void)(wayland__send_words(p, wayland__encode_xdg_set_title(toplevel, title)));
  BEN_TRACE_LINE(538);
  if ((!app_id.empty())) {
    (void)(wayland__send_words(p, wayland__encode_xdg_set_app_id(toplevel, app_id)));
  }
  BEN_TRACE_LINE(540);
  if ((wayland__sget(p, static_cast<int64_t>(6LL)) != static_cast<int64_t>(0LL))) {
    auto deco_id = wayland__alloc_id(p);
    wayland__sset(p, static_cast<int64_t>(7LL), deco_id);
    (void)(wayland__send_words(p, wayland__encode_deco_get(wayland__sget(p, static_cast<int64_t>(6LL)), deco_id, toplevel)));
    int64_t mode = static_cast<int64_t>(2LL);
    if (frameless) {
      mode = static_cast<int64_t>(1LL);
    }
    (void)(wayland__send_words(p, wayland__encode_deco_set_mode(deco_id, mode)));
  }
  BEN_TRACE_LINE(548);
  if ((wayland__sget(p, static_cast<int64_t>(10LL)) != static_cast<int64_t>(0LL))) {
    auto fobj = wayland__alloc_id(p);
    wayland__sset(p, static_cast<int64_t>(11LL), fobj);
    (void)(wayland__send_words(p, wayland__encode_frac_get(wayland__sget(p, static_cast<int64_t>(10LL)), fobj, surf_id)));
  }
  BEN_TRACE_LINE(552);
  (void)(wayland__send_words(p, wayland__encode_surface_commit(surf_id)));
  BEN_TRACE_LINE(554);
  int64_t tries = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(555);
  while ((((wayland__sget(p, static_cast<int64_t>(40LL)) == static_cast<int64_t>(0LL)) && (wayland__sget(p, static_cast<int64_t>(41LL)) == static_cast<int64_t>(0LL))) && (tries < static_cast<int64_t>(20LL)))) {
    (void)(wayland__window_wait_event_timeout(static_cast<int64_t>(100LL)));
    tries += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(558);
  return (wayland__sget(p, static_cast<int64_t>(41LL)) == static_cast<int64_t>(0LL));
}

void wayland__window_attach_global_menu(const ben::String& service, const ben::String& path) {
  BEN_TRACE_FN("wayland__window_attach_global_menu", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 560);
  BEN_TRACE_LINE(561);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(562);
  auto mgr = wayland__sget(p, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(563);
  auto surf = wayland__sget(p, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(564);
  if (((((mgr == static_cast<int64_t>(0LL)) || (surf == static_cast<int64_t>(0LL))) || service.empty()) || path.empty())) {
    return;
  }
  BEN_TRACE_LINE(566);
  auto mid = wayland__sget(p, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(567);
  if ((mid == static_cast<int64_t>(0LL))) {
    mid = wayland__alloc_id(p);
    wayland__sset(p, static_cast<int64_t>(9LL), mid);
    (void)(wayland__send_words(p, wayland__encode_appmenu_create(mgr, mid, surf)));
  }
  BEN_TRACE_LINE(571);
  (void)(wayland__send_words(p, wayland__encode_appmenu_set_address(mid, service, path)));
}

void wayland__window_start_move() {
  BEN_TRACE_FN("wayland__window_start_move", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 573);
  BEN_TRACE_LINE(574);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(575);
  if ((((wayland__sget(p, static_cast<int64_t>(18LL)) != static_cast<int64_t>(0LL)) && (wayland__sget(p, static_cast<int64_t>(12LL)) != static_cast<int64_t>(0LL))) && (wayland__sget(p, static_cast<int64_t>(38LL)) != static_cast<int64_t>(0LL)))) {
    (void)(wayland__send_words(p, wayland__encode_xdg_move(wayland__sget(p, static_cast<int64_t>(18LL)), wayland__sget(p, static_cast<int64_t>(12LL)), wayland__sget(p, static_cast<int64_t>(38LL)))));
  }
}

void wayland__window_minimize() {
  BEN_TRACE_FN("wayland__window_minimize", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 578);
  BEN_TRACE_LINE(579);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(580);
  if ((wayland__sget(p, static_cast<int64_t>(18LL)) != static_cast<int64_t>(0LL))) {
    (void)(wayland__send_words(p, wayland__encode_xdg_set_minimized(wayland__sget(p, static_cast<int64_t>(18LL)))));
  }
}

void wayland__window_toggle_maximize() {
  BEN_TRACE_FN("wayland__window_toggle_maximize", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 583);
  BEN_TRACE_LINE(584);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(585);
  if ((wayland__sget(p, static_cast<int64_t>(18LL)) == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(587);
  if ((wayland__sget(p, static_cast<int64_t>(39LL)) != static_cast<int64_t>(0LL))) {
    wayland__sset(p, static_cast<int64_t>(39LL), static_cast<int64_t>(0LL));
    (void)(wayland__send_words(p, wayland__encode_xdg_unset_maximized(wayland__sget(p, static_cast<int64_t>(18LL)))));
  } else {
    wayland__sset(p, static_cast<int64_t>(39LL), static_cast<int64_t>(1LL));
    (void)(wayland__send_words(p, wayland__encode_xdg_set_maximized(wayland__sget(p, static_cast<int64_t>(18LL)))));
  }
}

bool wayland___ensure_shm(int64_t p, int64_t w, int64_t h) {
  BEN_TRACE_FN("wayland___ensure_shm", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 594);
  BEN_TRACE_LINE(595);
  if (((((wayland__sget(p, static_cast<int64_t>(16LL)) == static_cast<int64_t>(0LL)) || (wayland__sget(p, static_cast<int64_t>(4LL)) == static_cast<int64_t>(0LL))) || (w <= static_cast<int64_t>(0LL))) || (h <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(597);
  auto stride = (w * static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(598);
  auto frame_sz = (stride * h);
  BEN_TRACE_LINE(599);
  auto total_sz = (frame_sz * static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(600);
  if ((((wayland__sget(p, static_cast<int64_t>(23LL)) != static_cast<int64_t>(0LL)) && (wayland__sget(p, static_cast<int64_t>(24LL)) == w)) && (wayland__sget(p, static_cast<int64_t>(25LL)) == h))) {
    return true;
  }
  BEN_TRACE_LINE(602);
  auto shm_ok = false;
  BEN_TRACE_LINE(603);
  {
    auto old_map = wayland__sget(p, static_cast<int64_t>(23LL));
    if ((old_map != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call2(wayland__sget(p, static_cast<int64_t>(58LL)), old_map, wayland__sget(p, static_cast<int64_t>(26LL))));
      wayland__sset(p, static_cast<int64_t>(23LL), static_cast<int64_t>(0LL));
    }
    auto mfd = ben::ffi_call2(wayland__sget(p, static_cast<int64_t>(55LL)), ben::ffi_cstr(ben::String("benui-shm")), static_cast<int64_t>(1LL));
    if ((mfd >= static_cast<int64_t>(0LL))) {
      if ((ben::ffi_call2(wayland__sget(p, static_cast<int64_t>(56LL)), mfd, total_sz) == static_cast<int64_t>(0LL))) {
        auto mapped = ben::ffi_call6(wayland__sget(p, static_cast<int64_t>(57LL)), static_cast<int64_t>(0LL), total_sz, static_cast<int64_t>(3LL), static_cast<int64_t>(1LL), mfd, static_cast<int64_t>(0LL));
        if (((mapped != (-static_cast<int64_t>(1LL))) && (mapped != static_cast<int64_t>(0LL)))) {
          auto pool_id = wayland__alloc_id(p);
          auto buf0 = wayland__alloc_id(p);
          auto buf1 = wayland__alloc_id(p);
          (void)(wayland__send_words_fd(p, wayland__encode_create_pool(wayland__sget(p, static_cast<int64_t>(4LL)), pool_id, total_sz), mfd));
          (void)(wayland__send_words(p, wayland__encode_create_buffer(pool_id, buf0, static_cast<int64_t>(0LL), w, h, stride, static_cast<int64_t>(1LL))));
          (void)(wayland__send_words(p, wayland__encode_create_buffer(pool_id, buf1, frame_sz, w, h, stride, static_cast<int64_t>(1LL))));
          wayland__sset(p, static_cast<int64_t>(19LL), pool_id);
          wayland__sset(p, static_cast<int64_t>(20LL), buf0);
          wayland__sset(p, static_cast<int64_t>(21LL), buf1);
          wayland__sset(p, static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
          wayland__sset(p, static_cast<int64_t>(23LL), mapped);
          wayland__sset(p, static_cast<int64_t>(24LL), w);
          wayland__sset(p, static_cast<int64_t>(25LL), h);
          wayland__sset(p, static_cast<int64_t>(26LL), total_sz);
          shm_ok = true;
        }
      }
      (void)(ben::ffi_call1(wayland__sget(p, static_cast<int64_t>(54LL)), mfd));
    }
  }
  BEN_TRACE_LINE(631);
  return shm_ok;
}

int64_t wayland__acquire_backbuffer(int64_t w, int64_t h) {
  BEN_TRACE_FN("wayland__acquire_backbuffer", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 633);
  BEN_TRACE_LINE(634);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(635);
  if ((!wayland___ensure_shm(p, w, h))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(637);
  auto slot = wayland__sget(p, static_cast<int64_t>(22LL));
  BEN_TRACE_LINE(638);
  auto dst = wayland__sget(p, static_cast<int64_t>(23LL));
  BEN_TRACE_LINE(639);
  if ((slot == static_cast<int64_t>(1LL))) {
    dst = (dst + ((w * h) * static_cast<int64_t>(4LL)));
  }
  BEN_TRACE_LINE(641);
  return dst;
}

bool wayland__commit_backbuffer(int64_t w, int64_t h, int64_t scale) {
  BEN_TRACE_FN("wayland__commit_backbuffer", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 643);
  BEN_TRACE_LINE(644);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(645);
  if (((wayland__sget(p, static_cast<int64_t>(16LL)) == static_cast<int64_t>(0LL)) || (wayland__sget(p, static_cast<int64_t>(23LL)) == static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(647);
  auto slot = wayland__sget(p, static_cast<int64_t>(22LL));
  BEN_TRACE_LINE(648);
  auto buf_id = wayland__sget(p, static_cast<int64_t>(20LL));
  BEN_TRACE_LINE(649);
  if ((slot == static_cast<int64_t>(1LL))) {
    buf_id = wayland__sget(p, static_cast<int64_t>(21LL));
  }
  BEN_TRACE_LINE(651);
  wayland__sset(p, static_cast<int64_t>(22LL), (static_cast<int64_t>(1LL) - slot));
  BEN_TRACE_LINE(652);
  auto surf = wayland__sget(p, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(653);
  if ((scale > static_cast<int64_t>(1LL))) {
    (void)(wayland__send_words(p, wayland__encode_surface_set_buffer_scale(surf, scale)));
  }
  BEN_TRACE_LINE(655);
  (void)(wayland__send_words(p, wayland__encode_surface_attach(surf, buf_id, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))));
  BEN_TRACE_LINE(656);
  (void)(wayland__send_words(p, wayland__encode_surface_damage(surf, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), w, h)));
  BEN_TRACE_LINE(657);
  if ((wayland__sget(p, static_cast<int64_t>(60LL)) == static_cast<int64_t>(0LL))) {
    auto fcb = wayland__alloc_id(p);
    wayland__sset(p, static_cast<int64_t>(60LL), fcb);
    (void)(wayland__send_words(p, wayland__encode_surface_frame(surf, fcb)));
  }
  BEN_TRACE_LINE(661);
  return wayland__send_words(p, wayland__encode_surface_commit(surf));
}

bool wayland__frame_pending() {
  BEN_TRACE_FN("wayland__frame_pending", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 663);
  BEN_TRACE_LINE(664);
  return (wayland__sget(wayland__wl_state(), static_cast<int64_t>(60LL)) != static_cast<int64_t>(0LL));
}

bool wayland__has_dmabuf() {
  BEN_TRACE_FN("wayland__has_dmabuf", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 666);
  BEN_TRACE_LINE(667);
  return (wayland__sget(wayland__wl_state(), static_cast<int64_t>(61LL)) != static_cast<int64_t>(0LL));
}

int64_t wayland___import_dmabuf_wl_buffer(int64_t p, int64_t fd, int64_t w, int64_t h, int64_t stride) {
  BEN_TRACE_FN("wayland___import_dmabuf_wl_buffer", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 669);
  BEN_TRACE_LINE(670);
  auto dmabuf_id = wayland__sget(p, static_cast<int64_t>(61LL));
  BEN_TRACE_LINE(671);
  if ((((((dmabuf_id == static_cast<int64_t>(0LL)) || (fd <= static_cast<int64_t>(0LL))) || (w <= static_cast<int64_t>(0LL))) || (h <= static_cast<int64_t>(0LL))) || (stride <= static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(673);
  auto params_id = wayland__alloc_id(p);
  BEN_TRACE_LINE(674);
  auto buf_id = wayland__alloc_id(p);
  BEN_TRACE_LINE(675);
  (void)(wayland__send_words(p, wayland__encode_dmabuf_create_params(dmabuf_id, params_id)));
  BEN_TRACE_LINE(676);
  (void)(wayland__send_words_fd(p, wayland__encode_dmabuf_params_add(params_id, stride), fd));
  BEN_TRACE_LINE(677);
  (void)(wayland__send_words(p, wayland__encode_dmabuf_params_create_immed(params_id, buf_id, w, h)));
  BEN_TRACE_LINE(678);
  (void)(wayland__send_words(p, wayland__encode_dmabuf_params_destroy(params_id)));
  BEN_TRACE_LINE(679);
  return buf_id;
}

bool wayland__present_dmabuf(int64_t slot, int64_t w, int64_t h, int64_t scale, int64_t fd0, int64_t fd1, int64_t stride) {
  BEN_TRACE_FN("wayland__present_dmabuf", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 681);
  BEN_TRACE_LINE(682);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(683);
  auto surf = wayland__sget(p, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(684);
  if ((((((surf == static_cast<int64_t>(0LL)) || (wayland__sget(p, static_cast<int64_t>(61LL)) == static_cast<int64_t>(0LL))) || (fd0 <= static_cast<int64_t>(0LL))) || (fd1 <= static_cast<int64_t>(0LL))) || (stride <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(686);
  if (((((((wayland__sget(p, static_cast<int64_t>(62LL)) == static_cast<int64_t>(0LL)) || (wayland__sget(p, static_cast<int64_t>(63LL)) == static_cast<int64_t>(0LL))) || (wayland__sget(p, static_cast<int64_t>(64LL)) != w)) || (wayland__sget(p, static_cast<int64_t>(65LL)) != h)) || (wayland__sget(p, static_cast<int64_t>(66LL)) != fd0)) || (wayland__sget(p, static_cast<int64_t>(67LL)) != fd1))) {
    auto b0 = wayland___import_dmabuf_wl_buffer(p, fd0, w, h, stride);
    auto b1 = wayland___import_dmabuf_wl_buffer(p, fd1, w, h, stride);
    if (((b0 == static_cast<int64_t>(0LL)) || (b1 == static_cast<int64_t>(0LL)))) {
      return false;
    }
    wayland__sset(p, static_cast<int64_t>(62LL), b0);
    wayland__sset(p, static_cast<int64_t>(63LL), b1);
    wayland__sset(p, static_cast<int64_t>(64LL), w);
    wayland__sset(p, static_cast<int64_t>(65LL), h);
    wayland__sset(p, static_cast<int64_t>(66LL), fd0);
    wayland__sset(p, static_cast<int64_t>(67LL), fd1);
  }
  BEN_TRACE_LINE(697);
  auto buf_id = wayland__sget(p, static_cast<int64_t>(62LL));
  BEN_TRACE_LINE(698);
  if ((slot == static_cast<int64_t>(1LL))) {
    buf_id = wayland__sget(p, static_cast<int64_t>(63LL));
  }
  BEN_TRACE_LINE(700);
  if ((scale > static_cast<int64_t>(1LL))) {
    (void)(wayland__send_words(p, wayland__encode_surface_set_buffer_scale(surf, scale)));
  }
  BEN_TRACE_LINE(702);
  (void)(wayland__send_words(p, wayland__encode_surface_attach(surf, buf_id, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))));
  BEN_TRACE_LINE(703);
  (void)(wayland__send_words(p, wayland__encode_surface_damage(surf, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), w, h)));
  BEN_TRACE_LINE(704);
  if ((wayland__sget(p, static_cast<int64_t>(60LL)) == static_cast<int64_t>(0LL))) {
    auto fcb = wayland__alloc_id(p);
    wayland__sset(p, static_cast<int64_t>(60LL), fcb);
    (void)(wayland__send_words(p, wayland__encode_surface_frame(surf, fcb)));
  }
  BEN_TRACE_LINE(708);
  return wayland__send_words(p, wayland__encode_surface_commit(surf));
}

bool wayland__present_pixels(int64_t pixels_ptr, int64_t w, int64_t h, int64_t scale) {
  BEN_TRACE_FN("wayland__present_pixels", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 710);
  BEN_TRACE_LINE(711);
  if ((pixels_ptr == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(713);
  auto dst = wayland__acquire_backbuffer(w, h);
  BEN_TRACE_LINE(714);
  if ((dst == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(716);
  {
    ben::ffi_memcpy(dst, pixels_ptr, ((w * h) * static_cast<int64_t>(4LL)));
  }
  BEN_TRACE_LINE(718);
  return wayland__commit_backbuffer(w, h, scale);
}

ben::String wayland__evdev_to_char(int64_t key, bool shift) {
  BEN_TRACE_FN("wayland__evdev_to_char", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 720);
  BEN_TRACE_LINE(721);
  if ((key == static_cast<int64_t>(57LL))) {
    return ben::String(" ");
  }
  BEN_TRACE_LINE(723);
  if ((key == static_cast<int64_t>(12LL))) {
    if (shift) {
      return ben::String("_");
    }
    return ben::String("-");
  }
  BEN_TRACE_LINE(727);
  if ((key == static_cast<int64_t>(52LL))) {
    return ben::String(".");
  }
  BEN_TRACE_LINE(729);
  if ((key == static_cast<int64_t>(53LL))) {
    return ben::String("/");
  }
  BEN_TRACE_LINE(731);
  if (((key >= static_cast<int64_t>(2LL)) && (key <= static_cast<int64_t>(11LL)))) {
    auto digits = ben::String("1234567890");
    auto idx = (key - static_cast<int64_t>(2LL));
    return ben::ben_slice(digits, idx, (idx + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(735);
  if (((key >= static_cast<int64_t>(16LL)) && (key <= static_cast<int64_t>(25LL)))) {
    auto row1 = ben::String("qwertyuiop");
    auto row1u = ben::String("QWERTYUIOP");
    auto idx = (key - static_cast<int64_t>(16LL));
    if (shift) {
      return ben::ben_slice(row1u, idx, (idx + static_cast<int64_t>(1LL)));
    }
    return ben::ben_slice(row1, idx, (idx + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(742);
  if (((key >= static_cast<int64_t>(30LL)) && (key <= static_cast<int64_t>(38LL)))) {
    auto row2 = ben::String("asdfghjkl");
    auto row2u = ben::String("ASDFGHJKL");
    auto idx = (key - static_cast<int64_t>(30LL));
    if (shift) {
      return ben::ben_slice(row2u, idx, (idx + static_cast<int64_t>(1LL)));
    }
    return ben::ben_slice(row2, idx, (idx + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(749);
  if (((key >= static_cast<int64_t>(44LL)) && (key <= static_cast<int64_t>(50LL)))) {
    auto row3 = ben::String("zxcvbnm");
    auto row3u = ben::String("ZXCVBNM");
    auto idx = (key - static_cast<int64_t>(44LL));
    if (shift) {
      return ben::ben_slice(row3u, idx, (idx + static_cast<int64_t>(1LL)));
    }
    return ben::ben_slice(row3, idx, (idx + static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(756);
  return ben::String("");
}

int64_t wayland__evdev_to_ascii(int64_t key, bool shift) {
  BEN_TRACE_FN("wayland__evdev_to_ascii", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 758);
  BEN_TRACE_LINE(759);
  auto ch = wayland__evdev_to_char(key, shift);
  BEN_TRACE_LINE(760);
  if (ch.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(762);
  int64_t code = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(763);
  {
    code = ben::ffi_read_u8(ben::ffi_cstr(ch), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(765);
  return code;
}

int64_t wayland__window_wait_event_timeout(int64_t timeout_ms) {
  BEN_TRACE_FN("wayland__window_wait_event_timeout", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 767);
  BEN_TRACE_LINE(768);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(769);
  auto fd = wayland__sget(p, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(770);
  if (((fd < static_cast<int64_t>(0LL)) || (wayland__sget(p, static_cast<int64_t>(41LL)) != static_cast<int64_t>(0LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(772);
  wayland__ensure_wake_pipe(p);
  BEN_TRACE_LINE(773);
  wayland__sset(p, static_cast<int64_t>(34LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(774);
  int64_t result = (-static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(775);
  int64_t flags = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(776);
  auto loop_done = false;
  BEN_TRACE_LINE(777);
  {
    auto rbuf = ben::ffi_alloc(static_cast<int64_t>(16384LL));
    auto pfds = ben::ffi_alloc(static_cast<int64_t>(16LL));
    while ((!loop_done)) {
      if ((flags == static_cast<int64_t>(0LL))) {
        auto wake_r = wayland__sget(p, static_cast<int64_t>(42LL));
        ben::ffi_write_i32(pfds, static_cast<int64_t>(0LL), fd);
        ben::ffi_write_i32(pfds, static_cast<int64_t>(4LL), static_cast<int64_t>(1LL));
        int64_t nfds = static_cast<int64_t>(1LL);
        if ((wake_r >= static_cast<int64_t>(0LL))) {
          ben::ffi_write_i32(pfds, static_cast<int64_t>(8LL), wake_r);
          ben::ffi_write_i32(pfds, static_cast<int64_t>(12LL), static_cast<int64_t>(1LL));
          nfds = static_cast<int64_t>(2LL);
        }
        auto pr = ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(49LL)), pfds, nfds, timeout_ms);
        if ((pr == static_cast<int64_t>(0LL))) {
          result = static_cast<int64_t>(0LL);
          loop_done = true;
          continue;
        }
        if ((pr < static_cast<int64_t>(0LL))) {
          continue;
        }
        if ((nfds == static_cast<int64_t>(2LL))) {
          auto wrev = (ben::ffi_read_u32(pfds, static_cast<int64_t>(12LL)) / static_cast<int64_t>(65536LL));
          if (((wrev % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL))) {
            auto drain = ben::ffi_alloc(static_cast<int64_t>(64LL));
            while ((ben::ffi_call3(wayland__sget(p, static_cast<int64_t>(52LL)), wake_r, drain, static_cast<int64_t>(64LL)) > static_cast<int64_t>(0LL))) {
              auto _d = static_cast<int64_t>(0LL);
            }
            ben::ffi_free(drain);
            auto wl_rev = (ben::ffi_read_u32(pfds, static_cast<int64_t>(4LL)) / static_cast<int64_t>(65536LL));
            if (((wl_rev % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL))) {
              result = static_cast<int64_t>(7LL);
              loop_done = true;
              continue;
            }
          }
        }
      }
      auto n = ben::ffi_call4(wayland__sget(p, static_cast<int64_t>(48LL)), fd, rbuf, static_cast<int64_t>(16384LL), flags);
      if ((n <= static_cast<int64_t>(0LL))) {
        if ((!((flags != static_cast<int64_t>(0LL)) && (result != (-static_cast<int64_t>(2LL)))))) {
          wayland__sset(p, static_cast<int64_t>(41LL), static_cast<int64_t>(1LL));
          result = (-static_cast<int64_t>(1LL));
        }
        loop_done = true;
        continue;
      }
      auto words = (n / static_cast<int64_t>(4LL));
      int64_t i = static_cast<int64_t>(0LL);
      while (((i + static_cast<int64_t>(2LL)) <= words)) {
        auto obj = ben::ffi_read_u32(rbuf, (i * static_cast<int64_t>(4LL)));
        auto sz_op = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(1LL)) * static_cast<int64_t>(4LL)));
        auto op = (sz_op % static_cast<int64_t>(65536LL));
        auto msg_words = ((sz_op / static_cast<int64_t>(65536LL)) / static_cast<int64_t>(4LL));
        if (((msg_words < static_cast<int64_t>(2LL)) || ((i + msg_words) > words))) {
          break;
        }
        if ((((obj == wayland__sget(p, static_cast<int64_t>(5LL))) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(3LL)))) {
          (void)(wayland__send_words(p, wayland__encode_xdg_pong(wayland__sget(p, static_cast<int64_t>(5LL)), ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL))))));
        } else {
          if ((((wayland__sget(p, static_cast<int64_t>(60LL)) != static_cast<int64_t>(0LL)) && (obj == wayland__sget(p, static_cast<int64_t>(60LL)))) && (op == static_cast<int64_t>(0LL)))) {
            wayland__sset(p, static_cast<int64_t>(60LL), static_cast<int64_t>(0LL));
            if (((result == (-static_cast<int64_t>(2LL))) || (result == static_cast<int64_t>(0LL)))) {
              result = static_cast<int64_t>(8LL);
            }
          } else {
            if ((((obj == wayland__sget(p, static_cast<int64_t>(18LL))) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(4LL)))) {
              auto cw = ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL)));
              auto ch = ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL)));
              if (((cw > static_cast<int64_t>(0LL)) && (ch > static_cast<int64_t>(0LL)))) {
                wayland__sset(p, static_cast<int64_t>(31LL), cw);
                wayland__sset(p, static_cast<int64_t>(32LL), ch);
              }
            } else {
              if ((((obj == wayland__sget(p, static_cast<int64_t>(17LL))) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(3LL)))) {
                (void)(wayland__send_words(p, wayland__encode_xdg_ack_configure(wayland__sget(p, static_cast<int64_t>(17LL)), ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL))))));
                wayland__sset(p, static_cast<int64_t>(40LL), static_cast<int64_t>(1LL));
                auto pw = wayland__sget(p, static_cast<int64_t>(31LL));
                auto ph = wayland__sget(p, static_cast<int64_t>(32LL));
                if ((((pw > static_cast<int64_t>(0LL)) && (ph > static_cast<int64_t>(0LL))) && ((pw != wayland__sget(p, static_cast<int64_t>(29LL))) || (ph != wayland__sget(p, static_cast<int64_t>(30LL)))))) {
                  wayland__sset(p, static_cast<int64_t>(29LL), pw);
                  wayland__sset(p, static_cast<int64_t>(30LL), ph);
                  result = static_cast<int64_t>(2LL);
                } else {
                  if ((result == (-static_cast<int64_t>(2LL)))) {
                    result = static_cast<int64_t>(0LL);
                  }
                }
              } else {
                if (((obj == wayland__sget(p, static_cast<int64_t>(18LL))) && (op == static_cast<int64_t>(1LL)))) {
                  wayland__sset(p, static_cast<int64_t>(41LL), static_cast<int64_t>(1LL));
                  result = (-static_cast<int64_t>(1LL));
                } else {
                  if ((((obj == wayland__sget(p, static_cast<int64_t>(15LL))) && (op == static_cast<int64_t>(3LL))) && (msg_words >= static_cast<int64_t>(3LL)))) {
                    auto sc = ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL)));
                    if (((sc >= static_cast<int64_t>(1LL)) && (sc <= static_cast<int64_t>(4LL)))) {
                      wayland__sset(p, static_cast<int64_t>(33LL), sc);
                    }
                  } else {
                    if (((((wayland__sget(p, static_cast<int64_t>(11LL)) != static_cast<int64_t>(0LL)) && (obj == wayland__sget(p, static_cast<int64_t>(11LL)))) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(3LL)))) {
                      auto sc120 = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL)));
                      auto sc = ((sc120 + static_cast<int64_t>(119LL)) / static_cast<int64_t>(120LL));
                      if (((sc >= static_cast<int64_t>(1LL)) && (sc <= static_cast<int64_t>(4LL)))) {
                        wayland__sset(p, static_cast<int64_t>(33LL), sc);
                      }
                    } else {
                      if ((((obj == wayland__sget(p, static_cast<int64_t>(13LL))) && (op == static_cast<int64_t>(0LL))) && (msg_words >= static_cast<int64_t>(6LL)))) {
                        wayland__sset(p, static_cast<int64_t>(27LL), (ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL))) / static_cast<int64_t>(256LL)));
                        wayland__sset(p, static_cast<int64_t>(28LL), (ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(5LL)) * static_cast<int64_t>(4LL))) / static_cast<int64_t>(256LL)));
                      } else {
                        if ((((obj == wayland__sget(p, static_cast<int64_t>(13LL))) && (op == static_cast<int64_t>(2LL))) && (msg_words >= static_cast<int64_t>(5LL)))) {
                          wayland__sset(p, static_cast<int64_t>(27LL), (ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL))) / static_cast<int64_t>(256LL)));
                          wayland__sset(p, static_cast<int64_t>(28LL), (ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL))) / static_cast<int64_t>(256LL)));
                          if ((result == (-static_cast<int64_t>(2LL)))) {
                            result = static_cast<int64_t>(5LL);
                          }
                        } else {
                          if ((((obj == wayland__sget(p, static_cast<int64_t>(13LL))) && (op == static_cast<int64_t>(3LL))) && (msg_words >= static_cast<int64_t>(6LL)))) {
                            wayland__sset(p, static_cast<int64_t>(38LL), ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(2LL)) * static_cast<int64_t>(4LL))));
                            auto btn = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL)));
                            auto st = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(5LL)) * static_cast<int64_t>(4LL)));
                            if (((btn == static_cast<int64_t>(272LL)) && (st == static_cast<int64_t>(1LL)))) {
                              wayland__sset(p, static_cast<int64_t>(70LL), static_cast<int64_t>(1LL));
                              result = static_cast<int64_t>(1LL);
                            } else {
                              if (((btn == static_cast<int64_t>(272LL)) && (st == static_cast<int64_t>(0LL)))) {
                                wayland__sset(p, static_cast<int64_t>(70LL), static_cast<int64_t>(0LL));
                                if ((result == (-static_cast<int64_t>(2LL)))) {
                                  result = static_cast<int64_t>(9LL);
                                }
                              } else {
                                if (((btn == static_cast<int64_t>(273LL)) && (st == static_cast<int64_t>(1LL)))) {
                                  result = static_cast<int64_t>(6LL);
                                }
                              }
                            }
                          } else {
                            if ((((obj == wayland__sget(p, static_cast<int64_t>(13LL))) && (op == static_cast<int64_t>(4LL))) && (msg_words >= static_cast<int64_t>(5LL)))) {
                              auto axis = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL)));
                              auto vf = ben::ffi_read_i32(rbuf, ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL)));
                              if (((axis == static_cast<int64_t>(0LL)) && (vf != static_cast<int64_t>(0LL)))) {
                                auto dy = (vf / static_cast<int64_t>(256LL));
                                if ((dy == static_cast<int64_t>(0LL))) {
                                  if ((vf > static_cast<int64_t>(0LL))) {
                                    dy = static_cast<int64_t>(1LL);
                                  } else {
                                    dy = (-static_cast<int64_t>(1LL));
                                  }
                                }
                                wayland__sset(p, static_cast<int64_t>(34LL), (wayland__sget(p, static_cast<int64_t>(34LL)) + dy));
                                if (((((result == (-static_cast<int64_t>(2LL))) || (result == static_cast<int64_t>(0LL))) || (result == static_cast<int64_t>(5LL))) || (result == static_cast<int64_t>(8LL)))) {
                                  result = static_cast<int64_t>(3LL);
                                }
                              }
                            } else {
                              if ((((obj == wayland__sget(p, static_cast<int64_t>(14LL))) && (op == static_cast<int64_t>(4LL))) && (msg_words >= static_cast<int64_t>(7LL)))) {
                                wayland__sset(p, static_cast<int64_t>(36LL), ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(3LL)) * static_cast<int64_t>(4LL))));
                              } else {
                                if ((((obj == wayland__sget(p, static_cast<int64_t>(14LL))) && (op == static_cast<int64_t>(3LL))) && (msg_words >= static_cast<int64_t>(6LL)))) {
                                  auto key = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(4LL)) * static_cast<int64_t>(4LL)));
                                  auto st = ben::ffi_read_u32(rbuf, ((i + static_cast<int64_t>(5LL)) * static_cast<int64_t>(4LL)));
                                  if ((st == static_cast<int64_t>(1LL))) {
                                    wayland__sset(p, static_cast<int64_t>(35LL), key);
                                    auto shift = ((wayland__sget(p, static_cast<int64_t>(36LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL));
                                    wayland__sset(p, static_cast<int64_t>(37LL), wayland__evdev_to_ascii(key, shift));
                                    result = static_cast<int64_t>(4LL);
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        i += msg_words;
      }
      if ((result != (-static_cast<int64_t>(2LL)))) {
        if ((((((result == static_cast<int64_t>(3LL)) || (result == static_cast<int64_t>(2LL))) || (result == static_cast<int64_t>(0LL))) || (result == static_cast<int64_t>(5LL))) || (result == static_cast<int64_t>(8LL)))) {
          flags = static_cast<int64_t>(64LL);
          continue;
        }
        loop_done = true;
      }
    }
    ben::ffi_free(pfds);
    ben::ffi_free(rbuf);
  }
  BEN_TRACE_LINE(913);
  return result;
}

int64_t wayland__mouse_x() {
  BEN_TRACE_FN("wayland__mouse_x", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 915);
  BEN_TRACE_LINE(916);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(27LL));
}

int64_t wayland__mouse_y() {
  BEN_TRACE_FN("wayland__mouse_y", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 918);
  BEN_TRACE_LINE(919);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(28LL));
}

bool wayland__mouse_down() {
  BEN_TRACE_FN("wayland__mouse_down", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 921);
  BEN_TRACE_LINE(922);
  return (wayland__sget(wayland__wl_state(), static_cast<int64_t>(70LL)) != static_cast<int64_t>(0LL));
}

int64_t wayland__window_width() {
  BEN_TRACE_FN("wayland__window_width", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 924);
  BEN_TRACE_LINE(925);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(29LL));
}

int64_t wayland__window_height() {
  BEN_TRACE_FN("wayland__window_height", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 927);
  BEN_TRACE_LINE(928);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(30LL));
}

int64_t wayland__window_scale() {
  BEN_TRACE_FN("wayland__window_scale", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 930);
  BEN_TRACE_LINE(931);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(33LL));
}

int64_t wayland__scroll_dy() {
  BEN_TRACE_FN("wayland__scroll_dy", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 933);
  BEN_TRACE_LINE(934);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(34LL));
}

int64_t wayland__key_code() {
  BEN_TRACE_FN("wayland__key_code", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 936);
  BEN_TRACE_LINE(937);
  return wayland__sget(wayland__wl_state(), static_cast<int64_t>(35LL));
}

ben::String wayland__key_char() {
  BEN_TRACE_FN("wayland__key_char", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 939);
  BEN_TRACE_LINE(940);
  auto p = wayland__wl_state();
  BEN_TRACE_LINE(941);
  auto key = wayland__sget(p, static_cast<int64_t>(35LL));
  BEN_TRACE_LINE(942);
  auto shift = ((wayland__sget(p, static_cast<int64_t>(36LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(943);
  return wayland__evdev_to_char(key, shift);
}

bool wayland__window_open(const ben::String& title) {
  BEN_TRACE_FN("wayland__window_open", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 945);
  BEN_TRACE_LINE(946);
  return wayland__window_open_app(title, ben::String(""), false);
}

int64_t wayland__window_wait_event() {
  BEN_TRACE_FN("wayland__window_wait_event", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 948);
  BEN_TRACE_LINE(949);
  return wayland__window_wait_event_timeout((-static_cast<int64_t>(1LL)));
}

WlClient wayland__client_new() {
  BEN_TRACE_FN("wayland__client_new", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 954);
  BEN_TRACE_LINE(955);
  return WlClient{wayland__wl_state()};
}


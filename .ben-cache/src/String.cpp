#include "ben_common.hpp"

bool String__is_blank(const ben::String& self) {
  BEN_TRACE_FN("String__is_blank", "/home/ben/src/benos/benlang/stdlib/string.ben", 118);
  BEN_TRACE_LINE(119);
  return string__is_blank(self);
}

ben::Array<ben::String> String__split(const ben::String& self, const ben::String& sep) {
  BEN_TRACE_FN("String__split", "/home/ben/src/benos/benlang/stdlib/string.ben", 120);
  BEN_TRACE_LINE(121);
  return string__split(self, sep);
}

ben::String String__repeat(const ben::String& self, int64_t n) {
  BEN_TRACE_FN("String__repeat", "/home/ben/src/benos/benlang/stdlib/string.ben", 122);
  BEN_TRACE_LINE(123);
  return string__repeat(self, n);
}

bool String__has_prefix(const ben::String& self, const ben::String& pfx) {
  BEN_TRACE_FN("String__has_prefix", "/home/ben/src/benos/benlang/stdlib/string.ben", 124);
  BEN_TRACE_LINE(125);
  return string__has_prefix(self, pfx);
}

bool String__has_suffix(const ben::String& self, const ben::String& sfx) {
  BEN_TRACE_FN("String__has_suffix", "/home/ben/src/benos/benlang/stdlib/string.ben", 126);
  BEN_TRACE_LINE(127);
  return string__has_suffix(self, sfx);
}

bool String__contains(const ben::String& self, const ben::String& sub) {
  BEN_TRACE_FN("String__contains", "/home/ben/src/benos/benlang/stdlib/string.ben", 128);
  BEN_TRACE_LINE(129);
  return string__contains(self, sub);
}

int64_t String__index_of(const ben::String& self, const ben::String& needle) {
  BEN_TRACE_FN("String__index_of", "/home/ben/src/benos/benlang/stdlib/string.ben", 130);
  BEN_TRACE_LINE(131);
  return string__index_of(self, needle);
}

ben::String String__replace(const ben::String& self, const ben::Array<ben::String>& pairs) {
  BEN_TRACE_FN("String__replace", "/home/ben/src/benos/benlang/stdlib/string.ben", 132);
  BEN_TRACE_LINE(133);
  return string__replace_all(self, pairs);
}

ben::String String__substr(const ben::String& self, int64_t start, int64_t end_idx) {
  BEN_TRACE_FN("String__substr", "/home/ben/src/benos/benlang/stdlib/string.ben", 134);
  BEN_TRACE_LINE(135);
  return string__substr(self, start, end_idx);
}

ben::String String__strip_prefix(const ben::String& self, const ben::String& pfx) {
  BEN_TRACE_FN("String__strip_prefix", "/home/ben/src/benos/benlang/stdlib/string.ben", 136);
  BEN_TRACE_LINE(137);
  return string__strip_prefix(self, pfx);
}

ben::String String__pad_left(const ben::String& self, int64_t w) {
  BEN_TRACE_FN("String__pad_left", "/home/ben/src/benos/benlang/stdlib/string.ben", 138);
  BEN_TRACE_LINE(139);
  return string__pad_left(self, w);
}

ben::String String__pad_right(const ben::String& self, int64_t w) {
  BEN_TRACE_FN("String__pad_right", "/home/ben/src/benos/benlang/stdlib/string.ben", 140);
  BEN_TRACE_LINE(141);
  return string__pad_right(self, w);
}

ben::String String__to_ascii_lower(const ben::String& self) {
  BEN_TRACE_FN("String__to_ascii_lower", "/home/ben/src/benos/benlang/stdlib/string.ben", 142);
  BEN_TRACE_LINE(143);
  return string__to_ascii_lower(self);
}

ben::String String__escape_c(const ben::String& self) {
  BEN_TRACE_FN("String__escape_c", "/home/ben/src/benos/benlang/stdlib/string.ben", 144);
  BEN_TRACE_LINE(145);
  return string__escape_c(self);
}

int64_t String__parse_i64(const ben::String& self, int64_t fallback) {
  BEN_TRACE_FN("String__parse_i64", "/home/ben/src/benos/benlang/stdlib/string.ben", 146);
  BEN_TRACE_LINE(147);
  return string__parse_i64(self, fallback);
}

bool String__exists(const ben::String& self) {
  BEN_TRACE_FN("String__exists", "/home/ben/src/benos/benlang/stdlib/fs.ben", 307);
  BEN_TRACE_LINE(308);
  return fs__path_exists(self);
}

bool String__path_exists(const ben::String& self) {
  BEN_TRACE_FN("String__path_exists", "/home/ben/src/benos/benlang/stdlib/fs.ben", 309);
  BEN_TRACE_LINE(310);
  return fs__path_exists(self);
}

bool String__is_file(const ben::String& self) {
  BEN_TRACE_FN("String__is_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 311);
  BEN_TRACE_LINE(312);
  return fs_is_file(self);
}

bool String__is_dir(const ben::String& self) {
  BEN_TRACE_FN("String__is_dir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 313);
  BEN_TRACE_LINE(314);
  return fs_is_dir(self);
}

bool String__is_symlink(const ben::String& self) {
  BEN_TRACE_FN("String__is_symlink", "/home/ben/src/benos/benlang/stdlib/fs.ben", 315);
  BEN_TRACE_LINE(316);
  return fs_is_symlink(self);
}

ben::Result<ben::String, IoError> String__read_text(const ben::String& self) {
  BEN_TRACE_FN("String__read_text", "/home/ben/src/benos/benlang/stdlib/fs.ben", 317);
  BEN_TRACE_LINE(318);
  return fs__read_text(self);
}

ben::Result<ben::Unit, IoError> String__write_text(const ben::String& self, const ben::String& content) {
  BEN_TRACE_FN("String__write_text", "/home/ben/src/benos/benlang/stdlib/fs.ben", 319);
  BEN_TRACE_LINE(320);
  return fs__write_text(self, content);
}

ben::Result<ben::Unit, IoError> String__write_file(const ben::String& self, const ben::String& content, int64_t mode) {
  BEN_TRACE_FN("String__write_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 321);
  BEN_TRACE_LINE(322);
  return fs__write_file(self, content, mode);
}

ben::Result<ben::Unit, IoError> String__remove_file(const ben::String& self) {
  BEN_TRACE_FN("String__remove_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 323);
  BEN_TRACE_LINE(324);
  return fs__remove_file(self);
}

ben::String String__parent_dir(const ben::String& self) {
  BEN_TRACE_FN("String__parent_dir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 325);
  BEN_TRACE_LINE(326);
  return fs__parent_dir(self);
}

ben::String String__basename(const ben::String& self) {
  BEN_TRACE_FN("String__basename", "/home/ben/src/benos/benlang/stdlib/fs.ben", 327);
  BEN_TRACE_LINE(328);
  return fs__basename(self);
}

ben::Result<ben::Unit, IoError> String__mkdir_p(const ben::String& self) {
  BEN_TRACE_FN("String__mkdir_p", "/home/ben/src/benos/benlang/stdlib/fs.ben", 329);
  BEN_TRACE_LINE(330);
  return fs__mkdir_p(self);
}

ben::Result<ben::Unit, IoError> String__chdir(const ben::String& self) {
  BEN_TRACE_FN("String__chdir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 331);
  BEN_TRACE_LINE(332);
  return fs__chdir(self);
}

ben::Result<ben::Unit, IoError> String__chmod(const ben::String& self, int64_t mode) {
  BEN_TRACE_FN("String__chmod", "/home/ben/src/benos/benlang/stdlib/fs.ben", 333);
  BEN_TRACE_LINE(334);
  return fs__chmod(self, mode);
}

ben::Result<ben::Unit, IoError> String__copy_file(const ben::String& self, const ben::String& dst) {
  BEN_TRACE_FN("String__copy_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 335);
  BEN_TRACE_LINE(336);
  return fs__copy_file(self, dst);
}

ben::Result<ben::Unit, IoError> String__copy_tree(const ben::String& self, const ben::String& dst) {
  BEN_TRACE_FN("String__copy_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 337);
  BEN_TRACE_LINE(338);
  return fs__copy_tree(self, dst);
}

ben::Result<ben::Unit, IoError> String__merge_tree(const ben::String& self, const ben::String& dst) {
  BEN_TRACE_FN("String__merge_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 339);
  BEN_TRACE_LINE(340);
  return fs__merge_tree(self, dst);
}

ben::Result<ben::Unit, IoError> String__move_path(const ben::String& self, const ben::String& dst) {
  BEN_TRACE_FN("String__move_path", "/home/ben/src/benos/benlang/stdlib/fs.ben", 341);
  BEN_TRACE_LINE(342);
  return fs__move_path(self, dst);
}

ben::Result<ben::Unit, IoError> String__remove_tree(const ben::String& self) {
  BEN_TRACE_FN("String__remove_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 343);
  BEN_TRACE_LINE(344);
  return fs__remove_tree(self);
}

ben::Array<ben::String> String__list_dir(const ben::String& self) {
  BEN_TRACE_FN("String__list_dir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 345);
  BEN_TRACE_LINE(346);
  return fs__list_dir(self);
}

ben::Result<ben::Unit, IoError> String__patch_file(const ben::String& self, const ben::String& old, const ben::String& rep) {
  BEN_TRACE_FN("String__patch_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 347);
  BEN_TRACE_LINE(348);
  return fs__patch_file(self, old, rep);
}

ben::Result<ben::String, IoError> String__stage_src(const ben::String& self) {
  BEN_TRACE_FN("String__stage_src", "/home/ben/src/benos/benlang/stdlib/fs.ben", 349);
  BEN_TRACE_LINE(350);
  return fs__stage_src(self, ben::String("/build/src"));
}

ben::Result<ben::Unit, IoError> String__copy_subdirs(const ben::String& self, const ben::String& dst, const ben::Array<ben::String>& subdirs) {
  BEN_TRACE_FN("String__copy_subdirs", "/home/ben/src/benos/benlang/stdlib/fs.ben", 351);
  BEN_TRACE_LINE(352);
  return fs__copy_subdirs(self, dst, subdirs);
}

ben::Array<ben::String> String__glob_files(const ben::String& self, const ben::String& pattern) {
  BEN_TRACE_FN("String__glob_files", "/home/ben/src/benos/benlang/stdlib/fs.ben", 353);
  BEN_TRACE_LINE(354);
  return fs__glob_files(self, pattern);
}

ben::Result<ben::Unit, IoError> String__install_matching(const ben::String& self, const ben::String& dst_dir, const ben::String& pattern) {
  BEN_TRACE_FN("String__install_matching", "/home/ben/src/benos/benlang/stdlib/fs.ben", 355);
  BEN_TRACE_LINE(356);
  return fs__install_matching(self, dst_dir, pattern);
}

ben::Result<ben::Unit, IoError> String__write_exec(const ben::String& self, const ben::String& content) {
  BEN_TRACE_FN("String__write_exec", "/home/ben/src/benos/benlang/stdlib/fs.ben", 357);
  BEN_TRACE_LINE(358);
  return fs__write_exec(self, content);
}


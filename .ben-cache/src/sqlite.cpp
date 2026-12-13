#include "ben_common.hpp"

Db sqlite__open(const ben::String& path) {
  BEN_TRACE_FN("sqlite__open", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 7);
  BEN_TRACE_LINE(8);
  return Db{ben::sqlite_open(path)};
}

bool sqlite__is_open(const Db& db) {
  BEN_TRACE_FN("sqlite__is_open", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 10);
  BEN_TRACE_LINE(11);
  return (db.handle != static_cast<int64_t>(0LL));
}

void sqlite__close(Db& db) {
  BEN_TRACE_FN("sqlite__close", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 13);
  BEN_TRACE_LINE(14);
  if ((db.handle != static_cast<int64_t>(0LL))) {
    ben::sqlite_close(db.handle);
    db.handle = static_cast<int64_t>(0LL);
  }
}

ben::String sqlite__exec(const Db& db, const ben::String& sql) {
  BEN_TRACE_FN("sqlite__exec", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 18);
  BEN_TRACE_LINE(19);
  return ben::sqlite_exec(db.handle, sql);
}

ben::Array<ben::Array<ben::String>> sqlite__query(const Db& db, const ben::String& sql) {
  BEN_TRACE_FN("sqlite__query", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 22);
  BEN_TRACE_LINE(23);
  auto raw = ben::sqlite_query_tsv(db.handle, sql);
  BEN_TRACE_LINE(24);
  ben::Array<ben::Array<ben::String>> out;
  BEN_TRACE_LINE(25);
  if (raw.empty()) {
    return out;
  }
  BEN_TRACE_LINE(27);
  { auto __ben_iter = ben::str_lines(raw);
  for (const auto& line : __ben_iter) {
    if ((!line.empty())) {
      out.push_back(string__split(line, ben::String("\t")));
    }
  } }
  BEN_TRACE_LINE(30);
  return out;
}

ben::String sqlite__sql_quote(const ben::String& s) {
  BEN_TRACE_FN("sqlite__sql_quote", "/home/ben/src/benos/benlang/stdlib/sqlite.ben", 33);
  BEN_TRACE_LINE(34);
  return (ben::String("'") + ben::to_str(String__replace(s, ben::make_arr_or_tup(ben::String("'"), ben::String("''")))) + ben::String("'"));
}


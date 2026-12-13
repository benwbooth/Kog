#include "ben_common.hpp"

ben::String http__http_reason(int64_t status) {
  BEN_TRACE_FN("http__http_reason", "/home/ben/src/benos/benlang/stdlib/http.ben", 14);
  BEN_TRACE_LINE(15);
  if ((status == static_cast<int64_t>(200LL))) {
    return ben::String("OK");
  }
  BEN_TRACE_LINE(17);
  if ((status == static_cast<int64_t>(201LL))) {
    return ben::String("Created");
  }
  BEN_TRACE_LINE(19);
  if ((status == static_cast<int64_t>(204LL))) {
    return ben::String("No Content");
  }
  BEN_TRACE_LINE(21);
  if ((status == static_cast<int64_t>(400LL))) {
    return ben::String("Bad Request");
  }
  BEN_TRACE_LINE(23);
  if ((status == static_cast<int64_t>(401LL))) {
    return ben::String("Unauthorized");
  }
  BEN_TRACE_LINE(25);
  if ((status == static_cast<int64_t>(404LL))) {
    return ben::String("Not Found");
  }
  BEN_TRACE_LINE(27);
  if ((status == static_cast<int64_t>(500LL))) {
    return ben::String("Internal Server Error");
  }
  BEN_TRACE_LINE(29);
  return ben::String("OK");
}

HttpResponse http__http_json(int64_t status, const ben::String& body) {
  BEN_TRACE_FN("http__http_json", "/home/ben/src/benos/benlang/stdlib/http.ben", 31);
  BEN_TRACE_LINE(32);
  return HttpResponse{status, ben::String("application/json; charset=utf-8"), body};
}

HttpResponse http__http_text(int64_t status, const ben::String& body) {
  BEN_TRACE_FN("http__http_text", "/home/ben/src/benos/benlang/stdlib/http.ben", 34);
  BEN_TRACE_LINE(35);
  return HttpResponse{status, ben::String("text/plain; charset=utf-8"), body};
}

HttpResponse http__http_html(int64_t status, const ben::String& body) {
  BEN_TRACE_FN("http__http_html", "/home/ben/src/benos/benlang/stdlib/http.ben", 37);
  BEN_TRACE_LINE(38);
  return HttpResponse{status, ben::String("text/html; charset=utf-8"), body};
}

ben::String http__http_format_response(const HttpResponse& resp) {
  BEN_TRACE_FN("http__http_format_response", "/home/ben/src/benos/benlang/stdlib/http.ben", 41);
  BEN_TRACE_LINE(42);
  auto reason = http__http_reason(ben::RsValue::field_or_status(resp));
  BEN_TRACE_LINE(43);
  auto blen = __ben_field_or_len(resp.body);
  BEN_TRACE_LINE(44);
  return (ben::String("HTTP/1.1 ") + ben::to_str(ben::RsValue::field_or_status(resp)) + ben::String(" ") + ben::to_str(reason) + ben::String("\r\nContent-Type: ") + ben::to_str(resp.content_type) + ben::String("\r\nContent-Length: ") + ben::to_str(blen) + ben::String("\r\nConnection: close\r\n\r\n") + ben::to_str(resp.body));
}

HttpRequest http__http_parse_request(const ben::String& raw) {
  BEN_TRACE_FN("http__http_parse_request", "/home/ben/src/benos/benlang/stdlib/http.ben", 47);
  BEN_TRACE_LINE(48);
  auto parts = ben::str_split(raw, ben::String("\r\n\r\n"));
  BEN_TRACE_LINE(49);
  auto head = ben::get_idx<0>(parts);
  BEN_TRACE_LINE(50);
  auto body = ben::String("");
  BEN_TRACE_LINE(51);
  if ((__ben_field_or_len(parts) > static_cast<int64_t>(1LL))) {
    body = ben::get_idx<1>(parts);
  }
  BEN_TRACE_LINE(53);
  auto lines = ben::str_split(head, ben::String("\r\n"));
  BEN_TRACE_LINE(54);
  auto first = ben::get_idx<0>(lines);
  BEN_TRACE_LINE(55);
  auto words = ben::str_split(first, ben::String(" "));
  BEN_TRACE_LINE(56);
  auto method = ben::String("GET");
  BEN_TRACE_LINE(57);
  auto path = ben::String("/");
  BEN_TRACE_LINE(58);
  if ((__ben_field_or_len(words) >= static_cast<int64_t>(1LL))) {
    method = ben::get_idx<0>(words);
  }
  BEN_TRACE_LINE(60);
  if ((__ben_field_or_len(words) >= static_cast<int64_t>(2LL))) {
    path = ben::get_idx<1>(words);
  }
  BEN_TRACE_LINE(62);
  return HttpRequest{method, path, body};
}


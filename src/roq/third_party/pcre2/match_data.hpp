/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#define PCRE2_CODE_UNIT_WIDTH 8

#include <pcre2.h>

#include <memory>
#include <string_view>

namespace roq {
namespace third_party {
namespace pcre2 {

struct MatchData final {
  using value_type = pcre2_match_data;

  explicit MatchData(pcre2_code const *);

  MatchData(MatchData &&) = delete;
  MatchData(MatchData const &) = delete;

  auto get_ovector_pointer() { return pcre2_get_ovector_pointer(handle_.get()); }

  bool match(pcre2_code const *, std::string_view const &str, PCRE2_SIZE &offset);

 private:
  std::unique_ptr<value_type, void (*)(value_type *)> handle_;
};

}  // namespace pcre2
}  // namespace third_party
}  // namespace roq

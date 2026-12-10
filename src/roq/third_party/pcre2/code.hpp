/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#define PCRE2_CODE_UNIT_WIDTH 8

#include <pcre2.h>

#include <memory>
#include <string_view>

namespace roq {
namespace third_party {
namespace pcre2 {

struct Code final {
  using value_type = pcre2_code;

  explicit Code(std::string_view const &pattern);

  Code(Code &&) = delete;
  Code(Code const &) = delete;

  operator value_type const *() const { return handle_.get(); }

 private:
  std::unique_ptr<value_type, void (*)(value_type *)> handle_;
};

}  // namespace pcre2
}  // namespace third_party
}  // namespace roq

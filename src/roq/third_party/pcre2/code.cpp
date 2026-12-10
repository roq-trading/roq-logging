/* Copyright (c) 2017-2026, Hans Erik Thrane */

#include "roq/third_party/pcre2/code.hpp"

#include "roq/exceptions.hpp"

using namespace std::literals;

namespace roq {
namespace third_party {
namespace pcre2 {

// === CONSTANTS ===

namespace {
uint32_t const OPTIONS = PCRE2_CASELESS | PCRE2_UTF | PCRE2_UCP;
}  // namespace

// === HELPERS ===

namespace {
using value_type = Code::value_type;

void deleter(value_type *ptr) {
  if (ptr != nullptr) {
    pcre2_code_free(ptr);
  }
}

template <typename R>
R create(std::string_view const &pattern) {
  int err = {};
  PCRE2_SIZE erroffset = {};
  R result{pcre2_compile(reinterpret_cast<PCRE2_SPTR>(std::data(pattern)), std::size(pattern), OPTIONS, &err, &erroffset, nullptr), deleter};
  if (!result) {
    PCRE2_UCHAR buffer[256];
    pcre2_get_error_message(err, buffer, sizeof(buffer));
    throw RuntimeError{"pcre2_compile: {}"sv, reinterpret_cast<char const *>(buffer)};
  }
  return result;
}
}  // namespace

// === IMPLEMENTATION ===

Code::Code(std::string_view const &pattern) : handle_{create<decltype(handle_)>(pattern)} {
}

}  // namespace pcre2
}  // namespace third_party
}  // namespace roq

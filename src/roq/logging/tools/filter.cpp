/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include "roq/logging/tools/filter.hpp"

#include <cstring>

using namespace std::literals;

namespace roq {
namespace logging {
namespace tools {

// === HELPERS ===

namespace {
template <typename R>
R create_code(auto &pattern) {
  using value_type = R::element_type;
  return std::make_unique<value_type>(pattern);
}

template <typename R>
R create_match_data(auto &code) {
  using value_type = R::element_type;
  return std::make_unique<value_type>(code);
}
}  // namespace

// === IMPLEMENTATION ===

Filter::Filter(std::string_view const &pattern) : code_{create_code<decltype(code_)>(pattern)}, match_data_{create_match_data<decltype(match_data_)>(*code_)} {
}

void Filter::set(std::string_view const &pattern) {
  code_ = create_code<decltype(code_)>(pattern);
  match_data_ = create_match_data<decltype(match_data_)>(*code_);
}

void Filter::mask_helper(std::string &message) {
  auto ovector = (*match_data_).get_ovector_pointer();
  PCRE2_SIZE offset = 0;
  while ((*match_data_).match(*code_, message, offset)) {
    std::memset(std::data(message) + ovector[0], '*', ovector[1] - ovector[0]);
    offset = (ovector[1] > offset) ? ovector[1] : offset + 1;
  }
}

}  // namespace tools
}  // namespace logging
}  // namespace roq

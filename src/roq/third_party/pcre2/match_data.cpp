/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include "roq/third_party/pcre2/match_data.hpp"

#include "roq/exceptions.hpp"

using namespace std::literals;

namespace roq {
namespace third_party {
namespace pcre2 {

// === HELPERS ===

namespace {
using value_type = MatchData::value_type;

void deleter(value_type *ptr) {
  if (ptr != nullptr) {
    pcre2_match_data_free(ptr);
  }
}

template <typename R>
R create(auto &code) {
  R result{pcre2_match_data_create_from_pattern(code, nullptr), deleter};
  if (!result) {
    throw RuntimeError{"pcre2_match_data_create_from_pattern"sv};
  }
  return result;
}
}  // namespace

// === IMPLEMENTATION ===

MatchData::MatchData(pcre2_code const *code) : handle_{create<decltype(handle_)>(code)} {
}

bool MatchData::match(pcre2_code const *code, std::string_view const &str, PCRE2_SIZE &offset) {
  auto res = pcre2_match(code, reinterpret_cast<PCRE2_SPTR>(std::data(str)), std::size(str), offset, 0, handle_.get(), nullptr);
  return res >= 0;
}

}  // namespace pcre2
}  // namespace third_party
}  // namespace roq

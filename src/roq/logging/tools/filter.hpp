/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#include <string>
#include <string_view>

#include "roq/third_party/pcre2/code.hpp"
#include "roq/third_party/pcre2/match_data.hpp"

namespace roq {
namespace logging {
namespace tools {

struct Filter final {
  Filter() {}
  explicit Filter(std::string_view const &pattern);

  void set(std::string_view const &pattern);

  template <typename Callback>
  void mask(std::string_view const &message, Callback callback) {
    if (!code_) {
      callback(message);
    } else {
      std::string buffer{message};
      mask_helper(buffer);
      callback(buffer);
    }
  }

 protected:
  void mask_helper(std::string &message);

 private:
  std::unique_ptr<third_party::pcre2::Code> code_;
  std::unique_ptr<third_party::pcre2::MatchData> match_data_;
};

}  // namespace tools
}  // namespace logging
}  // namespace roq

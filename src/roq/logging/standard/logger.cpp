/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include "roq/logging/standard/logger.hpp"

#include <fmt/format.h>

#include "roq/logging/shared.hpp"

using namespace std::literals;

namespace roq {
namespace logging {
namespace standard {

// === IMPLEMENTATION ===

Logger::Logger(Settings const &) {
}

void Logger::set_filter(std::string_view const &pattern) {
  filter_.set(pattern);
}

void Logger::operator()(Level level, std::string_view const &message) {
  auto helper = [&](auto &message_2) {
    switch (level) {
      using enum Level;
      case DEBUG:
      case INFO:
      case WARNING:
        fmt::println("{}"sv, message_2);
        break;
      case ERROR:
      case CRITICAL:
        fmt::println("{}"sv, message_2);
        break;
    }
  };
  filter_.mask(message, helper);
}

}  // namespace standard
}  // namespace logging
}  // namespace roq

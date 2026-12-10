/* Copyright (c) 2017-2026, Hans Erik Thrane */

#define USE_UNWIND

#include "roq/logging/handler.hpp"

#include <fmt/format.h>

#include "roq/exceptions.hpp"

#include "roq/logging/shared.hpp"

#include "roq/logging/tools/filter.hpp"

#include "roq/logging/standard/logger.hpp"

using namespace std::literals;

namespace roq {
namespace logging {

// === EXTERN ===

Handler *Handler::INSTANCE = nullptr;

// === HELPERS ===

namespace {
struct Default final : public Handler {
 protected:
  void set_filter(std::string_view const &pattern) override { filter_.set(pattern); }
  void operator()(Level level, std::string_view const &message) override {
    auto helper = [&](auto &message_2) {
      switch (level) {
        using enum Level;
        case DEBUG:
        case INFO:
        case WARNING:
          fmt::println(stdout, "{}"sv, message_2);
          break;
        case ERROR:
        case CRITICAL:
          fmt::println(stderr, "{}"sv, message_2);
          break;
      }
    };
    filter_.mask(message, helper);
  }

 private:
  tools::Filter filter_;
};
}  // namespace

// === CONSTANTS ===

namespace {
size_t COUNT = {};
Default DEFAULT_LOGGER;
}  // namespace

// === IMPLEMENTATION ===

Handler::Handler() {
  if (COUNT >= 2) {
    throw RuntimeError{"Logger is singleton"sv};
  }
  ++COUNT;
  INSTANCE = this;
}

Handler::~Handler() {
  switch (COUNT) {
    case 0:
      assert(false);
      return;
    case 1:
      INSTANCE = nullptr;
      break;
    case 2:
      INSTANCE = &DEFAULT_LOGGER;
      break;
    default:
      assert(false);
      break;
  }
  --COUNT;
}

}  // namespace logging
}  // namespace roq

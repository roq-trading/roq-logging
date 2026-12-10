/* Copyright (c) 2017-2027, Hans Erik Thrane */

#pragma once

#include <spdlog/logger.h>

#include "roq/logging/handler.hpp"
#include "roq/logging/settings.hpp"

#include "roq/logging/tools/filter.hpp"

namespace roq {
namespace logging {
namespace spdlog {

struct Logger final : public Handler {
  explicit Logger(Settings const &);

  ~Logger() override;

 protected:
  void set_filter(std::string_view const &regex) override;

  void operator()(Level, std::string_view const &message) override;

 private:
  tools::Filter filter_;
  ::spdlog::logger *out_ = nullptr;
  ::spdlog::logger *err_ = nullptr;
};

}  // namespace spdlog
}  // namespace logging
}  // namespace roq

/* Copyright (c) 2017-2026, Hans Erik Thrane */

#pragma once

#include "roq/logging/handler.hpp"
#include "roq/logging/settings.hpp"

#include "roq/logging/tools/filter.hpp"

namespace roq {
namespace logging {
namespace standard {

struct Logger final : public Handler {
  explicit Logger(Settings const &);

 protected:
  void set_filter(std::string_view const &regex) override;

  void operator()(Level, std::string_view const &message) override;

 private:
  tools::Filter filter_;
};

}  // namespace standard
}  // namespace logging
}  // namespace roq

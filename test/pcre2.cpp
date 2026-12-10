/* Copyright (c) 2017-2027, Hans Erik Thrane */

#include <catch2/catch_all.hpp>

#include "roq/third_party/pcre2/code.hpp"
#include "roq/third_party/pcre2/match_data.hpp"

using namespace std::literals;

using namespace roq;
using namespace roq::third_party;

TEST_CASE("simple_2", "[pcre2]") {
  auto code = std::make_unique<pcre2::Code>("(?i)this|that"sv);
  auto match_data = std::make_unique<pcre2::MatchData>(*code);
  auto text = "we expect to mask this and that"s;
  auto ovector = (*match_data).get_ovector_pointer();
  PCRE2_SIZE offset = 0;
  while ((*match_data).match(*code, text, offset)) {
    memset(std::data(text) + ovector[0], '*', ovector[1] - ovector[0]);
    offset = (ovector[1] > offset) ? ovector[1] : offset + 1;
  }
  auto expected = "we expect to mask **** and ****"sv;
  CHECK(text == expected);
}

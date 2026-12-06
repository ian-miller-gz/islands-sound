// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "params.overruled.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

auto address(Whole n) -> Address {
  const Vector<RACK::Row> rows = RACK::rows();
  if (n >= rows.size() || RACK::head(rows[n])) return {};
  return RACK::addressed(rows[n]);
}

}  // namespace

auto SOUND::VIEWS::RACK::HELD::overridden(Whole n) -> Flag {
  return CONTROL::overridden(::address(n));
}

void SOUND::VIEWS::RACK::HELD::restore(Whole n) {
  if (overridden(n)) CONTROL::restore(::address(n));
}

auto SOUND::VIEWS::RACK::HELD::scripted(Whole n) -> Flag {
  return CONTROL::SCRIPT::holding(::address(n));
}

void SOUND::VIEWS::RACK::HELD::release(Whole n) {
  if (scripted(n)) COMMANDS::released(::address(n));
}

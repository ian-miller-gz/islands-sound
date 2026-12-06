// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../transport.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SIDES = 2;

}  // namespace

void SOUND::VIEWS::marked(
  SHELL::Session &session, const String &map, Placed placed) {
  const Setting &setting = TRANSPORT::held();
  const Flag ended = setting.ends.to > setting.ends.from;
  session.print(std::format(
    "minimap marks tags {} loops {} ends {} head {:g}", setting.tags.size(),
    setting.loops.size(), ended ? "on" : "off", placed(clock())));
  session.print(std::format(
    "minimap pennants {}", setting.tags.size() +
                             setting.loops.size() * ::SIDES +
                             (ended ? ::SIDES : 0)));
}

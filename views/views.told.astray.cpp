// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../render.hpp"
#include "../text.hpp"
#include "views.file.hpp"
#include "views.told.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot AWAY = "told.output.away";
constexpr STRING::Hot SYSTEM = "settings.device.system";

auto said(const String &away, const String &taken) -> String {
  const Whole room = VIEWS::TOLD::LONGEST - TEXT::fill(::AWAY, "", "").size();
  const String second = VIEWS::FILE::fitted(taken, room / 2 - 1);
  const Whole left = room - std::min(second.size(), room / 2);
  return TEXT::fill(::AWAY, VIEWS::FILE::fitted(away, left - 1), second);
}

}  // namespace

auto SOUND::VIEWS::TOLD::astray() -> String {
  static String told;
  const auto [asked, taken] = RENDER::VOICE::routes();
  if (!RENDER::VOICE::standing()) return {};
  const String away = asked == taken ? String() : asked;
  if (std::exchange(told, away) == away || away.empty()) return {};
  return ::said(away, taken.empty() ? TEXT::get(::SYSTEM) : taken);
}

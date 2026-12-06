// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>

#include "../../plugin.hpp"
#include "rig.typed.hpp"

namespace {
using namespace SOUND;

struct Unit {
  STRING::Hot name, base;
  Float factor = 1.0f;
};

constexpr Unit UNITS[] = {
  {"s", "s", 1.0f},
  {"ms", "s", 0.001f},
  {"hz", "hz", 1.0f},
  {"khz", "hz", 1000.0f}};

constexpr Float KILO = 1000.0f;
constexpr Float HUNDRED = 100.0f;
constexpr STRING::Hot THOUSANDS = "k";
constexpr STRING::Hot PERCENT = "%";

auto lowered(String text) -> String {
  std::ranges::transform(text, text.begin(), [](unsigned char letter) {
    return char(std::tolower(letter));
  });
  return text;
}

auto unit(const String &name) -> const Unit * {
  for (const Unit &one : ::UNITS)
    if (name == one.name) return &one;
  return nullptr;
}

auto shared(const AUDIO::PLUGIN::Control &published, Float percent) -> Float {
  const Float share = percent / ::HUNDRED;
  if (published.most <= published.least) return share;
  if (share < 0.0f || share > 1.0f)
    return published.least + share * (published.most - published.least);
  return PLUGIN::scaled(published, share * PLUGIN::FULL);
}

auto scale(const String &typed, const String &own, Float &by) -> Flag {
  by = 1.0f;
  if (typed.empty() || typed == own) return true;
  by = ::KILO;
  if (typed == ::THOUSANDS) return true;
  if (!own.empty() && own != ::PERCENT && typed == ::THOUSANDS + own)
    return true;
  const Unit *from = ::unit(typed), *to = ::unit(own);
  if (from == nullptr || to == nullptr || String(from->base) != to->base)
    return false;
  by = from->factor / to->factor;
  return true;
}

}  // namespace

auto SOUND::VIEWS::RIG::suffixed(
  const AUDIO::PLUGIN::Control &published, Float number, const String &suffix,
  Float &value) -> Flag {
  const String typed = ::lowered(suffix), own = ::lowered(published.unit);
  if (typed == ::PERCENT && own != ::PERCENT) {
    value = ::shared(published, number);
    return true;
  }
  Float by = 1.0f;
  if (!::scale(typed, own, by)) return false;
  value = number * by / PLUGIN::percent(published);
  return true;
}

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string>

#include "../../text.hpp"
#include "../views.letters.hpp"
#include "params.map.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot CHANNEL = ".channel";
constexpr STRING::Hot DEVICE = ".device";
constexpr STRING::Hot LEAD = "params.map.rows.channel";
constexpr Whole COUNTED = 1;
constexpr Float LETTER = 13.0f;

}  // namespace

auto SOUND::VIEWS::RACK::tuned(Whole channel) -> String {
  return channel == NONE ? String(MIDIIN::ANY)
                         : std::to_string(channel + ::COUNTED);
}

void SOUND::VIEWS::RACK::stamp(
  GUI::Handle page, const String &row, const CONTROL::MAP::Binding &binding) {
  const String id = row + ::DEVICE;
  GUI::set(
    page, id.c_str(),
    GUI::Text{LETTERS::cropped(
      binding.device, GUI::GET::extent(page, id.c_str()).w, ::LETTER)});
  GUI::set(
    page, (row + ::CHANNEL).c_str(),
    GUI::Text{TEXT::fill(::LEAD, tuned(binding.channel))});
}

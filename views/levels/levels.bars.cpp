// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../boards.hpp"
#include "../../stage.hpp"
#include "levels.hpp"

namespace {
using namespace SOUND;
using VIEWS::LEVELS::Heard;
using VIEWS::LEVELS::BARS::Shape;

constexpr STRING::Hot BED = "meterbed";
constexpr Float AIR = 1.0f;
constexpr Float LINE = 2.0f;
constexpr Float PAIR = 2.0f;

struct Part {
  STRING::Hot name, style;
};
constexpr Part PARTS[] = {
  {"left", "meter"},  {"left.hot", "meterhot"},  {"left.hold", "meterhold"},
  {"right", "meter"}, {"right.hot", "meterhot"}, {"right.hold", "meterhold"}};

void lay(
  GUI::Handle page, const String &id, const Shape &shape, Whole channel,
  Float from, Float to) {
  const Flag shown = to > from;
  if (GUI::GET::visibility(page, id.c_str()) != shown)
    GUI::set(page, id.c_str(), GUI::Visibility{shown});
  if (!shown) return;
  const Float deep = shape.across ? shape.size.h : shape.size.w;
  const Float wide = (deep - ::AIR) / ::PAIR;
  const Float side = Float(channel) * (wide + ::AIR);
  GUI::set(
    page, id.c_str(),
    shape.across ? GUI::Position{from, side}
                 : GUI::Position{side, shape.size.h - to});
  GUI::set(
    page, id.c_str(),
    shape.across ? GUI::Extent{to - from, wide} : GUI::Extent{wide, to - from});
}

void channel(
  GUI::Handle page, const String &id, const Shape &shape, Whole at,
  const Heard &heard) {
  const Float run = shape.across ? shape.size.w : shape.size.h;
  const Float hot = run * VIEWS::LEVELS::share(VIEWS::LEVELS::HOT);
  const Float level = run * VIEWS::LEVELS::share(heard.level);
  const Float hold = run * VIEWS::LEVELS::share(heard.hold);
  ::lay(page, id, shape, at, 0.0f, std::min(level, hot));
  ::lay(page, id + ".hot", shape, at, hot, level);
  ::lay(
    page, id + ".hold", shape, at, hold > 0.0f ? hold - ::LINE : 0.0f, hold);
}

}  // namespace

void SOUND::VIEWS::LEVELS::BARS::build(
  GUI::Handle page, const String &parent, const String &id) {
  BOARDS::place(page, parent.c_str(), "panel", id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::BED});
  for (const ::Part &part : ::PARTS) {
    const String one = id + "." + part.name;
    BOARDS::place(page, id.c_str(), "panel", one, {}, {});
    GUI::set(page, one.c_str(), GUI::Style{part.style});
  }
}

void SOUND::VIEWS::LEVELS::BARS::draw(
  GUI::Handle page, const String &id, const Shape &shape, const Meter &meter) {
  GUI::set(page, id.c_str(), shape.size);
  ::channel(page, id + ".left", shape, 0, meter.left);
  ::channel(page, id + ".right", shape, 1, meter.right);
}

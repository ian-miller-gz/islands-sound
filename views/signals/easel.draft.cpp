// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <limits>

#include "../../history.hpp"
#include "easel.draft.hpp"

namespace {
using namespace SOUND;
using VIEWS::SIGNALS::Aim;
using VIEWS::SIGNALS::Point;
using VIEWS::SIGNALS::DRAFT::Node;

constexpr Float FAR = std::numeric_limits<Float>::max();

Vector<Node> drafting;
Whole first = NONE;
Flag arced = false;

auto claimed(Whole at) -> Whole {
  const Whole stood = VIEWS::SIGNALS::aimed(at).stock;
  if (stood != NONE) return stood;
  const Aim opened = ::first == NONE ? Aim{} : VIEWS::SIGNALS::aimed(::first);
  if (VIEWS::SIGNALS::extended(opened, at))
    return VIEWS::SIGNALS::aimed(at).stock;
  return VIEWS::SIGNALS::claimed(at).stock;
}

auto sooner(const Node &node, Whole at) -> Flag { return node.point.at < at; }

}  // namespace

auto SOUND::VIEWS::SIGNALS::DRAFT::nodes() -> Vector<Node> & {
  return ::drafting;
}

auto SOUND::VIEWS::SIGNALS::DRAFT::seated(Whole at) -> Node * {
  const auto slot =
    std::lower_bound(::drafting.begin(), ::drafting.end(), at, ::sooner);
  if (slot != ::drafting.end() && slot->point.at == at) return &*slot;
  if (!::arced) HISTORY::begin();
  ::arced = true;
  const Whole stock = ::claimed(at);
  if (stock == NONE) return nullptr;
  if (::first == NONE) ::first = at;
  return &*::drafting.insert(
    slot, {.point = {.stock = stock, .at = at}, .off = ::FAR});
}

void SOUND::VIEWS::SIGNALS::begun() {
  ::drafting.clear();
  ::first = NONE;
  if (!::arced) return;
  ::arced = false;
  HISTORY::end();
}

void SOUND::VIEWS::SIGNALS::drafted(Vector<Point> &wanted) {
  const Vector<Point> drawn = DRAFT::laid();
  if (drawn.empty()) return;
  const Whole opens = drawn.front().at, closes = drawn.back().at;
  std::erase_if(wanted, [&](const Point &point) {
    return point.at >= opens && point.at <= closes;
  });
  for (Point &point : wanted)
    if (point.at < opens && point.until > opens) point.until = opens;
  const auto after = std::find_if(
    wanted.begin(), wanted.end(),
    [&](const Point &point) { return point.at > closes; });
  wanted.insert(after, drawn.begin(), drawn.end());
}

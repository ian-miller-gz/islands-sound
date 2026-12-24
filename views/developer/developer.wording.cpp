// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "developer.node.hpp"
#include "developer.sheet.hpp"

namespace {
using namespace SOUND;
namespace DEVELOPER = SOUND::VIEWS::DEVELOPER;

auto shared(const String &one, const String &two) -> Whole {
  return Whole(std::ranges::mismatch(one, two).in1 - one.begin());
}

auto source(const String &shown, const String &id) -> String {
  String nearest;
  if (shown.empty()) return nearest;
  for (const String &key : TEXT::GET::sources(shown))
    if (nearest.empty() || ::shared(key, id) > ::shared(nearest, id))
      nearest = key;
  return nearest;
}

}  // namespace

auto SOUND::VIEWS::DEVELOPER::WORDING::label(const Control &control) -> String {
  const String cell = SHEET::cell(control.id);
  if (TEXT::GET::kind(cell) == TEXT::NAME) return cell;
  const String shown =
    GUI::GET::text(DEVELOPER::page(control), control.id.c_str());
  return ::source(shown, cell);
}

auto SOUND::VIEWS::DEVELOPER::WORDING::tooltip(const Control &control)
  -> String {
  const String hint = SHEET::cell(control.id) + GUI::TIP::HINT;
  if (TEXT::GET::kind(hint) == TEXT::TOOLTIP) return hint;
  const GUI::Handle page = DEVELOPER::page(control);
  const String noted = GUI::TIP::GET::note(page, control.id.c_str());
  return ::source(noted, hint);
}

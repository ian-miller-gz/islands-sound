// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../views.menu.acts.hpp"
#include "../views.presets.hpp"
#include "params.bypass.hpp"
#include "params.menu.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot PRESETS = "menu.head.presets";
constexpr STRING::Hot COPIES = "menu.head.copy-settings";
constexpr STRING::Hot PASTES = "menu.head.paste-settings";
constexpr STRING::Hot RESETS = "menu.head.reset-settings";
constexpr STRING::Hot BYPASSES = "menu.head.bypass";
constexpr STRING::Hot ENGAGES = "menu.head.engage";

auto node() -> String {
  const Vector<RACK::Row> rows = RACK::rows();
  const Whole row = RACK::asked();
  if (row >= rows.size() || !RACK::head(rows[row])) return {};
  return rows[row].node;
}

auto dialled(Whole) -> Flag {
  const String held = ::node();
  return !held.empty() && !COMMANDS::PRESETS::plug(held).empty();
}

auto pastes(Whole n) -> Flag {
  return ::dialled(n) && COMMANDS::PRESETS::pastes(::node());
}

void raise(Whole n) {
  if (::dialled(n)) VIEWS::PRESETS::raise(::node());
}

void copy(Whole n) {
  if (::dialled(n)) COMMANDS::PRESETS::copy(::node());
}

void paste(Whole n) {
  if (::pastes(n)) COMMANDS::PRESETS::paste(::node());
}

void reset(Whole n) {
  if (::dialled(n)) COMMANDS::PRESETS::reset(::node());
}

void toggle(Whole) { RACK::toggle(RACK::asked()); }
auto running(Whole) -> Flag { return RACK::running(RACK::asked()); }
auto quiet(Whole) -> Flag { return RACK::bypassed(RACK::asked()); }

}  // namespace

auto SOUND::VIEWS::RACK::plugged() -> Vector<VIEWS::MENU::Act> {
  return {{::BYPASSES, ::toggle, ::running}, {::ENGAGES, ::toggle, ::quiet},
          {::PRESETS, ::raise, ::dialled},   {::COPIES, ::copy, ::dialled},
          {::PASTES, ::paste, ::pastes},     {::RESETS, ::reset, ::dialled}};
}

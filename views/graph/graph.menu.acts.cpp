// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../../timeline.hpp"
#include "../views.presets.hpp"
#include "../views.why.hpp"
#include "graph.menu.hpp"
#include "graph.replace.hpp"

namespace {
using namespace SOUND;
using VIEWS::WIRED::MENU::Act;
using VIEWS::WIRED::MENU::entered;

constexpr STRING::Hot UNSEATS = "menu.graph.delete";
constexpr STRING::Hot APART = "menu.graph.apart.hint";
constexpr STRING::Hot TRACKED = "menu.graph.make-track";
constexpr STRING::Hot BUSSED = "menu.graph.make-bus";
constexpr STRING::Hot PRESETS = "menu.graph.presets";
constexpr STRING::Hot COPIES = "menu.graph.copy-settings";
constexpr STRING::Hot PASTES = "menu.graph.paste-settings";
constexpr STRING::Hot RESETS = "menu.graph.reset-settings";

void replace(const String &node) { VIEWS::WIRED::replacing(node); }
void unseat(const String &node) { VIEWS::WIRED::unseat(node); }
void track(const String &node) { COMMANDS::bussed(entered(node), false); }
void bus(const String &node) { COMMANDS::bussed(entered(node), true); }
void dismiss(const String &node) { VIEWS::WIRED::dismiss(node); }
void paste(const String &node) { COMMANDS::PRESETS::paste(node); }
void reset(const String &node) { COMMANDS::PRESETS::reset(node); }

void why(const String &node) { VIEWS::WHY::raise({.node = node}); }
void routed(const String &node) { VIEWS::WHY::raise({.track = entered(node)}); }

auto dialled(const String &node) -> Flag {
  return !COMMANDS::PRESETS::plug(node).empty() &&
         GRAPH::INSTANCE::parameters(node) != 0;
}

auto foreign(const String &node) -> Flag {
  return node != VIEWS::WIRED::steering();
}

constexpr Act PLUGS[] = {
  {.label = VIEWS::WIRED::REPLACES,
   .act = ::replace,
   .shown = VIEWS::WIRED::replaceable},
  {.label = ::PRESETS, .act = VIEWS::PRESETS::raise, .shown = ::dialled},
  {.label = ::COPIES, .act = COMMANDS::PRESETS::copy, .shown = ::dialled},
  {.label = ::PASTES, .act = ::paste, .shown = COMMANDS::PRESETS::pastes},
  {.label = ::RESETS, .act = ::reset, .shown = ::dialled},
  {.label = ::UNSEATS, .act = ::unseat},
  {.label = VIEWS::WHY::ROW, .act = ::why, .shown = VIEWS::WHY::played}};
constexpr Act ROOTS[] = {
  {.label = ::TRACKED, .act = ::track},
  {.label = ::BUSSED, .act = ::bus},
  {.label = ::UNSEATS, .act = ::dismiss, .shown = ::foreign, .tip = ::APART},
  {.label = VIEWS::WHY::ROW, .act = ::routed}};

}  // namespace

auto SOUND::VIEWS::WIRED::MENU::plugs() -> std::span<const Act> {
  return ::PLUGS;
}

auto SOUND::VIEWS::WIRED::MENU::roots() -> std::span<const Act> {
  return ::ROOTS;
}

auto SOUND::VIEWS::WIRED::MENU::entered(const String &root) -> Whole {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  for (Whole track = 0; track < tracks.size(); ++track)
    if (tracks[track].root == root) return track;
  return NONE;
}

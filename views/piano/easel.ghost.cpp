// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "piano.easel.hpp"
#include "piano.pips.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;

constexpr STRING::Hot BED = "pencil";
constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot DRESS = "pencil";
constexpr STRING::Hot LINE = "pencil pitch {} at {} length {}";
constexpr STRING::Hot OFF = "pencil off";

struct Trace {
  Flag stood = false, shown = false;
  ROLL::Pip pip;
  ROLL::Box box;
};

VIEWS::Sided<Trace> traces;
VIEWS::Sided<Whole> born;

auto named() -> String { return ROLL::board() + "." + ::BED; }

void stand(GUI::Handle page, Trace &trace) {
  const String id = ::named();
  BOARDS::place(page, ROLL::board().c_str(), ::PANEL, id, {}, {});
  GUI::set(page, id.c_str(), GUI::Style{::DRESS});
  GUI::set(page, id.c_str(), GUI::Depth{ROLL::GHOST});
  trace.stood = true;
}

void shown(GUI::Handle page, Trace &trace, Flag seen) {
  if (!trace.stood || trace.shown == seen) return;
  GUI::set(page, ::named().c_str(), GUI::Visibility{seen});
  trace.shown = seen;
}

}  // namespace

void SOUND::VIEWS::ROLL::EASEL::ghost(GUI::Handle page, Flag drawing) {
  Trace &trace = ::traces();
  if (VIEWS::reborn(::born())) trace = {};
  const String board = ROLL::board();
  const GUI::NGA::Ask at = drawing ? asked(page, board) : GUI::NGA::Ask{};
  const Pip pip = at.board.empty() || !fielded(page, at.x) ? Pip{} : penned(at);
  if (pip.length == 0) {
    trace.pip = {};
    return ::shown(page, trace, false);
  }
  if (!trace.stood) ::stand(page, trace);
  const Box box = papered() ? Box{} : boxed(pip);
  if (box != trace.box) {
    GUI::set(page, ::named().c_str(), box.at);
    GUI::set(page, ::named().c_str(), box.size);
  }
  ::shown(page, trace, true);
  trace.pip = pip;
  trace.box = box;
}

void SOUND::VIEWS::ROLL::EASEL::ghost(SHELL::Session &session) {
  const Trace &trace = ::traces();
  if (!trace.shown) return session.print(::OFF);
  session.print(
    std::format(::LINE, trace.pip.pitch, trace.pip.at, trace.pip.length));
}

auto SOUND::VIEWS::ROLL::EASEL::hinted() -> Pip {
  const Trace &trace = ::traces();
  return trace.shown ? trace.pip : Pip{};
}

void SOUND::VIEWS::ROLL::SHED::pencil() {
  Trace &trace = ::traces();
  if (VIEWS::reborn(::born())) trace = {};
  if (trace.stood) BOARDS::drop(document(), ::named());
  trace = {};
}

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/gui/seat.hpp>

#include "../../boards.hpp"
#include "../../inventory.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "../levels/levels.hpp"
#include "../views.letters.hpp"
#include "acts.internal.hpp"
#include "arrangement.face.hpp"
#include "arrangement.internal.hpp"
#include "bands.internal.hpp"
#include "choice.internal.hpp"
#include "grips.internal.hpp"
#include "head.internal.hpp"
#include "minimap.hpp"
#include "notches.internal.hpp"
#include "outtakes.hpp"
#include "ruler.internal.hpp"
#include "sketch.internal.hpp"
#include "stroke.internal.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot NAME = "arrangement";
constexpr STRING::Hot RULER = "ruler";
constexpr STRING::Hot MAPPED = "minimap";
constexpr Float LETTER = 15.0f;
constexpr Float HALF = 0.5f;
constexpr STRING::Hot PLATED = "plate";
constexpr STRING::Hot LABELED = "label";
constexpr STRING::Hot INKED = "boxlabel";
constexpr STRING::Hot CHOSEN = "chosen";
constexpr Float PAD = 4.0f;
constexpr Float NAMED = 160.0f;
constexpr Float ORIGIN = 0.0f;

const CONSTANTS::Constant START{
  "arrangement.zoom.first", "First arranger zoom", 0.2f, 0.02f, 4.0f};

constexpr Float LEVEL = 1.0f;

using VIEWS::ARRANGEMENT::Box;

VIEWS::Lasting<Vector<Box>> shown;
VIEWS::Sided<Vector<String>> worn;
VIEWS::Sided<Flag> parked;
VIEWS::Sided<Flag> stated;

auto laid() -> Vector<Box> {
  Vector<Box> wanted;
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Whole band = 0;
  for (Whole track = 0; track < tracks.size(); ++track)
    for (Whole lane = 0; lane < tracks[track].lanes.size(); ++lane, ++band)
      for (Whole placement = 0;
           placement < tracks[track].lanes[lane].clips.size(); ++placement) {
        const ARRANGEMENT::TRACK::LANE::Clip &span =
          tracks[track].lanes[lane].clips[placement];
        wanted.push_back(
          {track, lane, band, tracks[track].lanes[lane].kind, placement,
           span.stock, span.at, span.from, span.frames});
      }
  return wanted;
}

auto inset() -> Float {
  return VIEWS::ARRANGEMENT::GRIP + VIEWS::ARRANGEMENT::INLAY;
}

auto named(const Box &box) -> String {
  const Inventory &pool = INVENTORY::held();
  const Vector<ARRANGEMENT::TRACK::LANE::Clip> &spans =
    TIMELINE::spans(box.track, box.lane);
  if (box.stock >= pool.stocks.size() || box.placement >= spans.size())
    return "?";
  return TIMELINE::called(pool, spans[box.placement]);
}

void dressed(GUI::Handle page, const String &id, Whole row) {
  const Flag chosen = GUI::NGA::GET::selected(page, id.c_str());
  const String plate = VIEWS::ARRANGEMENT::plated(::shown()[row].kind);
  const String wanted = chosen ? plate + ::CHOSEN : plate;
  if (::worn()[row] == wanted) return;
  GUI::set(page, id.c_str(), GUI::Style{plate.c_str()});
  if (chosen) GUI::set(page, id.c_str(), GUI::Style{::CHOSEN});
  ::worn()[row] = wanted;
}

void lettered(GUI::Handle page, const String &id, Whole row, const Box &laid) {
  const Box &box = ::shown()[row];
  const Float room =
    VIEWS::ARRANGEMENT::across(laid.frames) * VIEWS::ARRANGEMENT::scaled() -
    ::inset() + ::LETTER * VIEWS::LETTERS::ADVANCE * ::HALF;
  GUI::set(
    page, (id + "." + ::LABELED).c_str(),
    GUI::Text{VIEWS::LETTERS::cropped(
      VIEWS::ARRANGEMENT::marked(box.stock, ::named(box)), room, ::LETTER)});
}

void bound() {
  const Flag set = ::parked() || ::stated();
  const Float scale = set ? VIEWS::ARRANGEMENT::scaled() : ::START;
  GUI::NGA::set(
    VIEWS::document(), VIEWS::ARRANGEMENT::board().c_str(),
    GUI::NGA::Bounds{
      -VIEWS::ARRANGEMENT::GUTTER / scale, GUI::NGA::Bounds::NONE, ::ORIGIN,
      VIEWS::ARRANGEMENT::deep()});
}

void park(Flag stated) {
  const GUI::Handle page = VIEWS::document();
  const String board = VIEWS::ARRANGEMENT::board();
  if (!stated)
    GUI::NGA::set(page, board.c_str(), GUI::NGA::Zoom{::START, ::LEVEL});
  const Float scale = stated ? VIEWS::ARRANGEMENT::scaled() : ::START;
  GUI::NGA::set(
    page, board.c_str(),
    GUI::NGA::Pan{-VIEWS::ARRANGEMENT::GUTTER / scale, ::ORIGIN});
}

void restated() {
  ::stated() = true;
  ::bound();
}

void run() {
  const GUI::Handle page = VIEWS::document();
  if (::shown.renewed()) {
    ::worn().clear();
    ::parked() = VIEWS::ARRANGEMENT::regrow();
  }
  VIEWS::ARRANGEMENT::keeping();
  const Flag stated = std::exchange(::stated(), false);
  const Flag opening = !std::exchange(::parked(), ::parked() || stated);
  if (opening && stated) ::park(true);
  ::bound();
  if (!::parked()) {
    ::park(false);
    ::parked() = true;
  }
  VIEWS::ARRANGEMENT::remember();
  VIEWS::ARRANGEMENT::hint();
  VIEWS::ARRANGEMENT::chase();
  VIEWS::ARRANGEMENT::bands();
  VIEWS::ARRANGEMENT::names();
  VIEWS::ARRANGEMENT::revealed();
  VIEWS::ARRANGEMENT::ruler();
  VIEWS::ARRANGEMENT::minimap();
  VIEWS::ARRANGEMENT::head();
  VIEWS::ARRANGEMENT::cover();
  VIEWS::ARRANGEMENT::snap();
  VIEWS::ARRANGEMENT::menu();
  VIEWS::ARRANGEMENT::sung();
  VIEWS::LEVELS::menu(page);
  VIEWS::ARRANGEMENT::keys();
  VIEWS::ARRANGEMENT::choose();
  VIEWS::ARRANGEMENT::added();
  VIEWS::ARRANGEMENT::easel();
  VIEWS::ARRANGEMENT::grips();
  VIEWS::ARRANGEMENT::draft();
  VIEWS::ARRANGEMENT::marquee();
  const Vector<Box> wanted = ::laid();
  const Vector<Whole> rows = VIEWS::ARRANGEMENT::chosen();
  BOARDS::sweep(
    page, VIEWS::ARRANGEMENT::board().c_str(), wanted.size(), ::shown().size());
  for (Whole row = ::shown().size(); row < wanted.size(); ++row) {
    const String id =
      GUI::SAC::SEAT::named(VIEWS::ARRANGEMENT::board().c_str(), row);
    BOARDS::place(
      page, VIEWS::ARRANGEMENT::board().c_str(), "node", id, {}, {});
    GUI::set(page, id.c_str(), GUI::Clipping{true});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::RAISED});
    const String label = id + "." + ::LABELED;
    BOARDS::place(
      page, id.c_str(), "label", label, {::inset(), ::PAD},
      {::NAMED, ::LETTER});
    GUI::set(page, label.c_str(), GUI::Style{::INKED});
    GUI::set(page, label.c_str(), GUI::Size{::LETTER});
    GUI::set(page, label.c_str(), GUI::Depth{VIEWS::ARRANGEMENT::RAISED});
    GUI::NGA::set(
      page, label.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
  }
  const Vector<Box> was = std::exchange(::shown(), wanted);
  VIEWS::ARRANGEMENT::kept(was, rows);
  ::worn().resize(wanted.size());
  const VIEWS::ARRANGEMENT::Sight seen = VIEWS::ARRANGEMENT::sight();
  const Vector<Box> stand = VIEWS::ARRANGEMENT::drawn();
  for (Whole row = 0; row < wanted.size(); ++row) {
    const String id =
      GUI::SAC::SEAT::named(VIEWS::ARRANGEMENT::board().c_str(), row);
    const Box &laid = stand[row];
    GUI::set(
      page, id.c_str(),
      GUI::Position{
        VIEWS::ARRANGEMENT::across(laid.at),
        VIEWS::ARRANGEMENT::inlay(laid.band)});
    GUI::set(
      page, id.c_str(),
      GUI::Extent{
        VIEWS::ARRANGEMENT::across(laid.frames),
        VIEWS::ARRANGEMENT::inlaid(laid.band)});
    ::dressed(page, id, row);
    if (VIEWS::ARRANGEMENT::within(seen, laid)) ::lettered(page, id, row, laid);
  }
  VIEWS::ARRANGEMENT::dropped();
  VIEWS::ARRANGEMENT::found();
  VIEWS::ARRANGEMENT::walk();
  VIEWS::ARRANGEMENT::navigated();
  VIEWS::ARRANGEMENT::sketch(stand);
  VIEWS::ARRANGEMENT::notches(stand);
  VIEWS::ARRANGEMENT::ends(stand);
  VIEWS::pointed(page, VIEWS::ARRANGEMENT::board(), true);
  VIEWS::ARRANGEMENT::outtakes();
  VIEWS::ARRANGEMENT::ghost();
}

void state(SHELL::Session &session) {
  const VIEWS::Axis axis = VIEWS::ARRANGEMENT::axis();
  session.print(
    std::format(
      "arrangement boxes {} playhead {} grain {} pan {} zoom {}",
      ::shown().size(), TRANSPORT::marker().position, axis.grain,
      VIEWS::AXIS::west(axis), VIEWS::AXIS::scaled(axis)));
  VIEWS::ARRANGEMENT::snap(session);
  VIEWS::ARRANGEMENT::easel(session);
  VIEWS::ARRANGEMENT::ruler(session);
  VIEWS::ARRANGEMENT::cycle(session);
  VIEWS::ARRANGEMENT::minimap(session);
  VIEWS::ARRANGEMENT::bands(session);
  VIEWS::ARRANGEMENT::names(session);
  VIEWS::ARRANGEMENT::notches(session);
  VIEWS::ARRANGEMENT::outtakes(session);
  VIEWS::ARRANGEMENT::cover(session);
  VIEWS::ARRANGEMENT::sketch(session);
  for (Whole row = 0; row < ::shown().size(); ++row)
    session.print(
      std::format(
        "box {} track {} lane {} band {} stock {} at {} for {} wears {}", row,
        ::shown()[row].track, ::shown()[row].lane, ::shown()[row].band,
        ::named(::shown()[row]), ::shown()[row].at, ::shown()[row].frames,
        VIEWS::ARRANGEMENT::plated(::shown()[row].kind)));
}

}  // namespace

auto SOUND::VIEWS::ARRANGEMENT::plated(Whole kind) -> String {
  return String(::PLATED) + KIND::spoken(kind);
}

auto SOUND::VIEWS::ARRANGEMENT::face() -> const VIEWS::View & {
  static const View unit = {
    .name = ::NAME,
    .flat = true,
    .least = least,
    .most = most,
    .bound = ::restated,
    .controls = {ZOOM, PAN},
    .run = ::run,
    .state = ::state,
    .shed = shed};
  return unit;
}

auto SOUND::VIEWS::ARRANGEMENT::board() -> String {
  return String(::NAME) + "." + BOARD;
}

auto SOUND::VIEWS::ARRANGEMENT::boxes() -> const Vector<Box> & {
  return ::shown();
}

auto SOUND::VIEWS::ARRANGEMENT::strip() -> String {
  return String(::NAME) + "." + ::RULER;
}

auto SOUND::VIEWS::ARRANGEMENT::map() -> String {
  return String(::NAME) + "." + ::MAPPED;
}

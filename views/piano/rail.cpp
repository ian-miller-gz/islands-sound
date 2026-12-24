// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/gui/nga.hpp>

#include "../../boards.hpp"
#include "../../history.hpp"
#include "../../inventory.hpp"
#include "../../score.hpp"
#include "../../text.hpp"
#include "../../transport.hpp"
#include "piano.aim.hpp"
#include "piano.bench.hpp"
#include "piano.keys.hpp"
#include "piano.ledger.hpp"
#include "piano.notation.hpp"
#include "piano.notice.hpp"
#include "piano.rail.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot STEM = "rail", TIP = "piano.rail";
constexpr STRING::Hot LABELED = "label", INK = "muted";
constexpr Float LETTER = 12.0f;
constexpr Float INSET = 6.0f, PAD = 1.0f;
constexpr Float ORIGIN = 0.0f;
constexpr STRING::Hot ADRIFT = "piano.notice.adrift", WROTE = "write";
constexpr STRING::Hot LANELESS = "piano.notice.laneless";

VIEWS::Sided<Whole> stood;
VIEWS::Sided<Whole> born;
VIEWS::Sided<Whole> rowed;
VIEWS::Sided<Vector<Key>> worn;
VIEWS::Sided<Vector<Float>> stands;

auto key(Whole section, Whole pitch) -> String {
  return VIEWS::ROLL::sectioned(::STEM, section, pitch);
}

auto cell(const String &id) -> String { return id + "." + ::LABELED; }

void said(GUI::Handle page, const String &text) {
  GUI::set(page, VIEWS::ROLL::NOTICE, GUI::Text{text});
}

auto unaimed() -> String {
  const Whole lane = VIEWS::ROLL::laned(VIEWS::ATTENTION::attended());
  return TEXT::get(lane == NONE ? ::LANELESS : ::ADRIFT);
}

void redress(GUI::Handle page, Whole section, const Key &key) {
  for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch) {
    const String id = ::key(section, pitch);
    GUI::set(
      page, id.c_str(), GUI::Style{VIEWS::ROLL::dressed(pitch, key).c_str()});
    GUI::set(
      page, ::cell(id).c_str(),
      GUI::Text{VIEWS::ROLL::ROWS::lettered(pitch, key)});
  }
}

void seat(GUI::Handle page, Whole section, Whole opens) {
  for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch) {
    const String id = ::key(section, pitch);
    BOARDS::place(
      page, VIEWS::ROLL::board().c_str(), "button", id,
      {::ORIGIN, VIEWS::ROLL::ROWS::lane(pitch, opens)},
      {VIEWS::ROLL::RAILED, VIEWS::ROLL::STEP});
    GUI::set(page, id.c_str(), GUI::Depth{VIEWS::ROLL::RAISED});
    VIEWS::TOOLTIPS::note(page, id, ::TIP);
    GUI::NGA::set(page, id.c_str(), GUI::NGA::Pinned{GUI::NGA::Pinned::ACROSS});
    BOARDS::place(
      page, id.c_str(), "label", ::cell(id), {::INSET, ::PAD},
      {VIEWS::ROLL::RAILED, ::LETTER});
    GUI::set(page, ::cell(id).c_str(), GUI::Style{::INK});
    GUI::set(page, ::cell(id).c_str(), GUI::Size{::LETTER});
  }
}

void strike(GUI::Handle page, Whole section) {
  for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch) {
    const String id = ::key(section, pitch);
    BOARDS::drop(page, ::cell(id));
    BOARDS::drop(page, id);
  }
}

void relaid(GUI::Handle page, const Vector<VIEWS::ROLL::Keyed> &sections) {
  for (Whole section = sections.size(); section < ::stood(); ++section)
    ::strike(page, section);
  for (Whole section = ::stood(); section < sections.size(); ++section)
    ::seat(page, section, sections[section].key.at);
  for (Whole section = 0; section < sections.size(); ++section)
    ::redress(page, section, sections[section].key);
  ::stood() = sections.size();
  ::stands().clear();
}

auto placed(
  const Vector<VIEWS::ROLL::Keyed> &sections, Whole section, Float pan,
  Float zoom) -> Float {
  const Float natural = (sections[section].from - pan) * zoom;
  Float at = section == 0 ? ::ORIGIN : std::max(::ORIGIN, natural);
  if (section + 1 < sections.size())
    at = std::min(
      at, (sections[section + 1].from - pan) * zoom - VIEWS::ROLL::RAILED);
  return at;
}

void laid(GUI::Handle page, const Vector<VIEWS::ROLL::Keyed> &sections) {
  const Float pan = GUI::NGA::GET::pan(page, VIEWS::ROLL::board().c_str()).x;
  const Float zoom = VIEWS::ROLL::scaled();
  ::stands().resize(sections.size(), -VIEWS::ROLL::RAILED - 1.0f);
  for (Whole section = 0; section < sections.size(); ++section) {
    const Float at = ::placed(sections, section, pan, zoom);
    if (at == ::stands()[section]) continue;
    ::stands()[section] = at;
    VIEWS::ROLL::ROWS::railed(
      page, ::STEM, section, sections[section].key.at, at,
      at > -VIEWS::ROLL::RAILED);
  }
}

void wrote(GUI::Handle page, Whole pitch) {
  const VIEWS::ROLL::Bench bench = VIEWS::ROLL::bench();
  const Whole pulse =
    VIEWS::ROLL::laid(VIEWS::ROLL::marked(), bench.free ? 0 : bench.snap);
  const VIEWS::ROLL::Aim aim = VIEWS::ROLL::claimed(pulse);
  if (aim.stock == NONE) return ::said(page, ::unaimed());
  Score score = INVENTORY::held().stocks[aim.stock].score;
  const Whole at = VIEWS::ROLL::inside(aim, pulse);
  const Whole length =
    std::min(bench.length * bench.snap, VIEWS::ROLL::room(aim, pulse));
  if (length == 0 || SCORE::covering(score, pitch, at, length) != NONE)
    return ::said(page, TEXT::get(VIEWS::ROLL::COVERED));
  SCORE::write(
    score, {.pitch = pitch,
            .at = at,
            .length = length,
            .velocity = bench.loud / VIEWS::ROLL::FULL});
  VIEWS::ROLL::took(aim.stock);
  INVENTORY::score(aim.stock, score);
  HISTORY::wrote(::WROTE, aim.stock, INVENTORY::held().stocks[aim.stock]);
  ::said(page, "");
}

void pressed(GUI::Handle page) {
  for (Whole section = 0; section < ::stood(); ++section)
    for (Whole pitch = 0; pitch <= VIEWS::ROLL::HIGHEST; ++pitch)
      if (GUI::GET::clicked(page, ::key(section, pitch).c_str()))
        return ::wrote(page, pitch);
}

}  // namespace

void SOUND::VIEWS::ROLL::SHED::rail() {
  if (VIEWS::reborn(::born())) {
    ::stood() = 0;
    ::worn().clear();
    return;
  }
  ::relaid(document(), {});
}

void SOUND::VIEWS::ROLL::rail() {
  const GUI::Handle page = document();
  if (VIEWS::reborn(::born())) {
    ::stood() = 0;
    ::worn().clear();
  }
  const Vector<Keyed> sections = keyed(::ORIGIN);
  const Flag moved = ROWS::moved(::rowed());
  if (::stood() == 0 || rekeyed(::worn()) || moved) ::relaid(page, sections);
  ::laid(page, sections);
  ::pressed(page);
}

auto SOUND::VIEWS::ROLL::stood(Whole section) -> Float {
  return section < ::stands().size() ? ::stands()[section] : -RAILED;
}

void SOUND::VIEWS::ROLL::rail(SHELL::Session &session) {
  session.print(
    std::format(
      "rail keys {} held west notice {}",
      ::stood() == 0 ? 0 : GET::railed().size(),
      GUI::GET::text(document(), NOTICE)));
  const GUI::Handle page = document();
  const Vector<Keyed> sections = keyed(::ORIGIN);
  const Float pan = GUI::NGA::GET::pan(page, board().c_str()).x;
  const Float zoom = GUI::NGA::GET::zoom(page, board().c_str()).value;
  for (Whole section = 1; section < sections.size(); ++section)
    session.print(
      std::format(
        "rail {} at {} stands {:g}", section, sections[section].key.at,
        ::placed(sections, section, pan, zoom)));
  aimed(session);
}

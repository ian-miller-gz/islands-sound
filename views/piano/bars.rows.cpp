// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../transport.hpp"
#include "../views.choose.hpp"
#include "../views.flags.marks.hpp"
#include "piano.bars.shown.hpp"

namespace {
using namespace SOUND;
namespace BARS = SOUND::VIEWS::ROLL::BARS;
namespace SHOWN = SOUND::VIEWS::ROLL::BARS::SHOWN;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace MARKS = SOUND::VIEWS::MARKS;
using BARS::Bar;

template <CHOOSE::Kind kind>
void ask(const Bar &bar) {
  CHOOSE::raise(kind, bar.from);
}

template <auto (*erased)(Whole at)->Flag>
void erase(const Bar &bar) {
  erased(bar.from);
}

void unbound(const Bar &) { COMMANDS::ended(0, 0); }

constexpr auto KEYS = &Setting::keys;
constexpr auto METRES = &Setting::metres;
constexpr auto TEMPOS = &Setting::tempos;
constexpr auto TAGS = &Setting::tags;

constexpr BARS::Row ROWS[] = {
  {"menu.marks.key-here", "menu.marks.key-here.hint", ::ask<CHOOSE::KEY>,
   SHOWN::bare<::KEYS>},
  {"menu.bar.key-change", "menu.bar.key-change.hint", ::ask<CHOOSE::KEY>,
   SHOWN::stands<::KEYS>},
  {"menu.bar.key-delete", "menu.bar.key-delete.hint", ::erase<COMMANDS::keyed>,
   SHOWN::later<::KEYS>},
  {"menu.marks.metre-here", "menu.marks.metre-here.hint", ::ask<CHOOSE::METRE>,
   SHOWN::bare<::METRES>},
  {"menu.bar.metre-change", "menu.bar.metre-change.hint", ::ask<CHOOSE::METRE>,
   SHOWN::stands<::METRES>},
  {"menu.bar.metre-delete", "menu.bar.metre-delete.hint",
   ::erase<COMMANDS::metred>, SHOWN::later<::METRES>},
  {"menu.marks.tempo-here", "menu.marks.tempo-here.hint", ::ask<CHOOSE::TEMPO>,
   SHOWN::bare<::TEMPOS>},
  {"menu.bar.tempo-change", "menu.bar.tempo-change.hint", ::ask<CHOOSE::TEMPO>,
   SHOWN::stands<::TEMPOS>},
  {"menu.bar.tempo-delete", "menu.bar.tempo-delete.hint",
   ::erase<COMMANDS::paced>, SHOWN::later<::TEMPOS>},
  {"menu.marks.tag-here", "menu.marks.tag-here.hint", MARKS::tagged,
   SHOWN::bare<::TAGS>},
  {"menu.bar.tag-rename", "menu.bar.tag-rename.hint", ::ask<CHOOSE::MARKER>,
   SHOWN::stands<::TAGS>},
  {"menu.bar.tag-delete", "menu.bar.tag-delete.hint",
   ::erase<COMMANDS::flagged>, SHOWN::stands<::TAGS>},
  {"menu.marks.loop-here", "menu.bar.loop-here.hint", MARKS::looped,
   SHOWN::unlooped},
  {"menu.bar.loop-rename", "menu.bar.loop-rename.hint", ::ask<CHOOSE::LOOP>,
   SHOWN::looping},
  {"menu.bar.loop-delete", "menu.bar.loop-delete.hint",
   ::erase<COMMANDS::looped>, SHOWN::looping},
  {"menu.marks.start-here", "menu.marks.start-here.hint", MARKS::opened,
   SHOWN::unopened},
  {"menu.marks.end-here", "menu.bar.end-here.hint", MARKS::closed,
   SHOWN::unclosed},
  {"menu.bar.ends-delete", "menu.bar.ends-delete.hint", ::unbound,
   SHOWN::ended}};

}  // namespace

auto SOUND::VIEWS::ROLL::BARS::offered(const Bar &bar) -> Vector<Row> {
  Vector<Row> rows;
  for (const Row &row : ::ROWS)
    if (row.shown(bar)) rows.push_back(row);
  return rows;
}

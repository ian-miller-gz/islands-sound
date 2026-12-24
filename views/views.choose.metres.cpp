// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"
#include "views.choose.internal.hpp"

namespace {
using namespace SOUND;
namespace CHOOSE = SOUND::VIEWS::CHOOSE;
namespace CHANGES = SOUND::VIEWS::CHANGES;

constexpr STRING::Hot OTHER = "menu.metre.other";
constexpr STRING::Hot HINT = "menu.marks.metre-here.hint";

struct Beat {
  Whole numerator = METRE, denominator = METRE;
};

constexpr Beat USUAL[] = {{2, 4},  {3, 4}, {4, 4}, {5, 4}, {6, 4},
                          {3, 8},  {5, 8}, {6, 8}, {7, 8}, {9, 8},
                          {12, 8}, {2, 2}, {3, 2}};

auto same(const Beat &beat, const Metre &held) -> Flag {
  return beat.numerator == held.numerator &&
         beat.denominator == held.denominator;
}

void raise() {
  const Metre held = TRANSPORT::metred(CHOOSE::held().at);
  Vector<String> rows, tips;
  Whole ticked = std::size(::USUAL);
  for (const Beat &beat : ::USUAL) {
    if (::same(beat, held)) ticked = rows.size();
    rows.push_back(CHANGES::worded(Metre{0, beat.numerator, beat.denominator}));
    tips.push_back(TEXT::get(::HINT));
  }
  rows.push_back(TEXT::get(::OTHER));
  tips.push_back(VIEWS::TOOLTIPS::filled(::OTHER));
  CHOOSE::listed(CHOOSE::LISTS::METRES, rows, tips, ticked);
}

void took(Whole row) {
  if (row >= std::size(::USUAL)) return CHOOSE::FIELD::raise();
  const Whole at = CHOOSE::held().at;
  const Beat &beat = ::USUAL[row];
  const Setting &setting = TRANSPORT::held();
  if (
    ::same(beat, TRANSPORT::metred(at)) && CHANGES::stands(setting.metres, at))
    return;
  COMMANDS::metred(at, beat.numerator, beat.denominator);
}

}  // namespace

const CHOOSE::List CHOOSE::LISTS::METRES{"choose.metres", ::raise, ::took};

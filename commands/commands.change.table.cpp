// SPDX-License-Identifier: AGPL-3.0-or-later
#include "commands.aim.hpp"
#include "commands.change.hpp"
#include "commands.change.laid.hpp"
#include "commands.channel.hpp"
#include "commands.colour.hpp"
#include "commands.events.hpp"
#include "commands.force.hpp"
#include "commands.group.hpp"
#include "commands.hush.hpp"
#include "commands.internal.hpp"
#include "commands.quiet.hpp"

namespace SOUND::COMMANDS {
namespace {

struct Word {
  STRING::Hot word;
  String (*read)(const Change &);
  Flag (*write)(const Change &, const String &);
  Flag relays = false;
};

const Word WORDS[] = {
  {HISTORY::WORD::NAME, CHANGE::named, CHANGE::named},
  {HISTORY::WORD::BUS, CHANGE::bussed, CHANGE::bussed},
  {HISTORY::WORD::HOME, CHANGE::homed, CHANGE::homed},
  {HISTORY::WORD::QUIET, CHANGE::quieted, CHANGE::quieted},
  {HISTORY::WORD::SCRIPT, CHANGE::scripted, CHANGE::scripted},
  {HISTORY::WORD::CHANNEL, CHANGE::channelled, CHANGE::channelled},
  {HISTORY::WORD::FORCE, CHANGE::forced, CHANGE::forced},
  {HISTORY::WORD::GROUP, CHANGE::grouped, CHANGE::grouped},
  {HISTORY::WORD::TEMPO, CHANGE::paced, CHANGE::paced, true},
  {HISTORY::WORD::METRE, CHANGE::metred, CHANGE::metred},
  {HISTORY::WORD::SCALE, CHANGE::keyed, CHANGE::keyed},
  {HISTORY::WORD::TAG, CHANGE::flagged, CHANGE::flagged},
  {HISTORY::WORD::EVENT, CHANGE::evented, CHANGE::evented},
  {HISTORY::WORD::LOOP, CHANGE::looped, CHANGE::looped},
  {HISTORY::WORD::ENDS, CHANGE::ended, CHANGE::ended},
  {HISTORY::WORD::DIAL, CHANGE::dialled, CHANGE::dialled},
  {HISTORY::WORD::LENGTH, CHANGE::lengthened, CHANGE::lengthened},
  {HISTORY::WORD::COLOUR, CHANGE::coloured, CHANGE::coloured},
  {HISTORY::WORD::AIM, CHANGE::aimed, CHANGE::aimed},
  {HISTORY::WORD::ADMIT, CHANGE::admitted, CHANGE::admitted},
  {HISTORY::WORD::BYPASS, CHANGE::bypassed, CHANGE::bypassed},
  {HISTORY::WORD::KIND, CHANGE::kinded, CHANGE::kinded},
  {HISTORY::WORD::MUTE, CHANGE::muted, CHANGE::muted},
  {HISTORY::WORD::SOLO, CHANGE::soloed, CHANGE::soloed},
  {HISTORY::WORD::ORDER, CHANGE::ordered, CHANGE::ordered}};

auto meant(const String &said) -> const Word * {
  for (const Word &one : WORDS)
    if (said == one.word) return &one;
  return nullptr;
}

}  // namespace
}  // namespace SOUND::COMMANDS

auto SOUND::COMMANDS::CHANGE::relays(const Change &change) -> Flag {
  const auto &[said, at, now, stood] = change;
  const Word *row = meant(said);
  return row != nullptr && row->relays;
}

auto SOUND::COMMANDS::stated(const Change &change) -> String {
  const Word *word = meant(change.word);
  return word == nullptr ? String() : word->read(change);
}

auto SOUND::COMMANDS::state(const Change &change, const String &value) -> Flag {
  const Word *word = meant(change.word);
  return word != nullptr && word->write(change, value);
}

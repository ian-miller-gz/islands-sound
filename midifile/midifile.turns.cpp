// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "midifile.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::MIDIFILE;

constexpr Whole CLEAR = 127;
constexpr Float CENTS = 100.0f;

struct Listing {
  Whole coarse = ::CLEAR, fine = ::CLEAR;
  Float semitones = RANGE, cents = 0.0f;

  void turn(const Edge &edge) {
    if (edge.first == LISTING) coarse = edge.second;
    if (edge.first == LISTED) fine = edge.second;
    if (edge.first == UNLISTED || edge.first == UNLISTED + 1)
      coarse = fine = ::CLEAR;
    if (coarse != 0 || fine != 0) return;
    if (edge.first == DATA) semitones = Float(edge.second);
    if (edge.first == FINE) cents = Float(edge.second) / ::CENTS;
  }

  auto bent(const Edge &edge) const -> Float {
    const Whole value = (edge.second << SEVEN) | edge.first;
    return (Float(value) - Float(CENTRE)) / Float(CENTRE) * (semitones + cents);
  }
};

auto answered(Whole number) -> Flag {
  return number == DATA || number == FINE ||
         (number >= STEPPED && number <= LISTING) || number >= SILENCE;
}

void kept(Vector<Turn> &turns, Vector<Whole> &last, const Turn &turn) {
  Whole &place = last[turn.number];
  if (place != NONE && turns[place].at == turn.at)
    return void(turns[place].value = turn.value);
  if (place != NONE && turns[place].value == turn.value) return;
  place = turns.size();
  turns.push_back(turn);
}

}  // namespace

auto SOUND::MIDIFILE::bends(const Vector<Edge> &edges, const Clock &clock)
  -> Vector<Turn> {
  Listing listing;
  Vector<Turn> turns;
  Vector<Whole> last(1, NONE);
  for (const Edge &edge : edges) {
    if (edge.status == CONTROL) listing.turn(edge);
    if (edge.status == BEND)
      ::kept(turns, last, {.at = clock(edge.at), .value = listing.bent(edge)});
  }
  const auto bent = [](const Turn &turn) { return turn.value != 0.0f; };
  if (std::ranges::none_of(turns, bent)) turns.clear();
  return turns;
}

auto SOUND::MIDIFILE::turns(const Vector<Edge> &edges, const Clock &clock)
  -> Vector<Turn> {
  Vector<Turn> turns;
  Vector<Whole> last(SILENCE, NONE);
  for (const Edge &edge : edges)
    if (edge.status == CONTROL && !::answered(edge.first))
      ::kept(
        turns, last,
        {.at = clock(edge.at),
         .number = edge.first,
         .value = Float(edge.second)});
  return turns;
}

auto SOUND::MIDIFILE::choices(const Vector<Edge> &edges, const Clock &clock)
  -> Vector<Choice> {
  Vector<Choice> choices;
  for (const Edge &edge : edges) {
    if (edge.status != PROGRAM) continue;
    const Choice choice{.at = clock(edge.at), .program = edge.first};
    if (!choices.empty() && choices.back().at == choice.at)
      choices.back() = choice;
    else if (choices.empty() || choices.back().program != choice.program)
      choices.push_back(choice);
  }
  return choices;
}

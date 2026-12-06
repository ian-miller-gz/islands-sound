// SPDX-License-Identifier: AGPL-3.0-or-later
#include <sstream>

#include "session.store.internal.hpp"
#include "session.store.trailing.hpp"

namespace {
using namespace SOUND;

void taken(std::istringstream &line, Stock &stock) {
  stock.take.path = SESSION::rest(line);
}

void sized(std::istringstream &line, Stock &stock) { line >> stock.length; }

void noted(std::istringstream &line, Stock &stock) {
  Note note;
  line >> note.pitch >> note.at >> note.length >> note.velocity;
  stock.score.notes.push_back(note);
}

void aimed(std::istringstream &line, Stock &stock) {
  line >> stock.curve.address.parameter;
  stock.curve.address.node = SESSION::rest(line);
}

void plotted(std::istringstream &line, Stock &stock) {
  Point point;
  line >> point.at >> point.value;
  SESSION::trailing(line, point.shape);
  SESSION::trailing(line, point.bend);
  stock.curve.points.push_back(point);
}

void turned(std::istringstream &line, Stock &stock) {
  Turn move;
  line >> move.at >> move.number >> move.value;
  SESSION::trailing(line, move.shape);
  SESSION::trailing(line, move.bend);
  stock.turns.push_back(move);
}

void chosen(std::istringstream &line, Stock &stock) {
  Choice choice;
  line >> choice.at >> choice.program;
  stock.choices.push_back(choice);
}

void cued(std::istringstream &line, Stock &stock) {
  Event event;
  line >> event.at >> event.kind;
  event.text = SESSION::rest(line);
  if (event.kind < std::size(EVENT::NAMES)) stock.events.push_back(event);
}

struct Row {
  STRING::Hot tag;
  void (*hang)(std::istringstream &line, Stock &stock);
};

const Row ROWS[] = {{"w", ::taken},   {"s", ::sized},
                    {"n", ::noted},   {"a", ::aimed},
                    {"v", ::plotted}, {"u", ::turned},
                    {"g", ::chosen},  {SESSION::TAG::EVENT, ::cued}};

auto row(const String &tag) -> const Row * {
  for (const Row &one : ::ROWS)
    if (tag == one.tag) return &one;
  return nullptr;
}

}  // namespace

void SOUND::SESSION::hung(
  const String &tag, std::istringstream &line, Stock &stock) {
  const ::Row *found = ::row(tag);
  if (found != nullptr) found->hang(line, stock);
}

auto SOUND::SESSION::spoken(const String &tag) -> Flag {
  return ::row(tag) != nullptr;
}

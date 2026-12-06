// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.stocks.hpp"
#include "session.store.trailing.hpp"

namespace {
using namespace SOUND;

auto headed(const Stock &stock) -> String {
  String text = std::format("c {} {}\n", stock.kind, stock.name);
  if (stock.length != 0) text += std::format("s {}\n", stock.length);
  if (!stock.take.path.empty()) text += std::format("w {}\n", stock.take.path);
  for (const Note &note : stock.score.notes)
    text += std::format(
      "n {} {} {} {}\n", note.pitch, note.at, note.length, note.velocity);
  if (stock.kind == KIND::LOGIC)
    text += std::format(
      "a {} {}\n", stock.curve.address.parameter, stock.curve.address.node);
  return text;
}

auto rowed(const Stock &stock) -> String {
  String text;
  for (const Point &point : stock.curve.points)
    text += std::format(
      "v {} {} {}{}\n", point.at, point.value, point.shape,
      SESSION::bent(point.bend));
  for (const Turn &move : stock.turns)
    text += std::format(
      "u {} {} {} {}{}\n", move.at, move.number, move.value, move.shape,
      SESSION::bent(move.bend));
  for (const Choice &choice : stock.choices)
    text += std::format("g {} {}\n", choice.at, choice.program);
  for (const Event &event : stock.events)
    text += std::format(
      "{} {} {} {}\n", SESSION::TAG::EVENT, event.at, event.kind, event.text);
  return text;
}

}  // namespace

auto SOUND::SESSION::written(const Inventory &pool) -> String {
  String text;
  for (const Stock &stock : pool.stocks)
    text += ::headed(stock) + ::rowed(stock);
  return text;
}

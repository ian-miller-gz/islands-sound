// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../shape.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;

template <typename Node>
auto said(const Node &node) -> String {
  return std::format(
    "value {:g} shape {} bend {:g}", node.value, SHAPE::spoken(node.shape),
    node.bend);
}

}  // namespace

void SOUND::COMMANDS::rows(SHELL::Session &session, const Stock &stock) {
  for (Whole row = 0; row < stock.turns.size(); ++row)
    session.print(std::format(
      "turn {} at {} number {} {}", row, stock.turns[row].at,
      stock.turns[row].number, ::said(stock.turns[row])));
  for (Whole row = 0; row < stock.curve.points.size(); ++row)
    session.print(std::format(
      "point {} at {} {}", row, stock.curve.points[row].at,
      ::said(stock.curve.points[row])));
  for (Whole row = 0; row < stock.choices.size(); ++row)
    session.print(std::format(
      "choice {} at {} program {}", row, stock.choices[row].at,
      stock.choices[row].program));
}

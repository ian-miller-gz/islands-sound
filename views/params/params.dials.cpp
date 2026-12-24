// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../control.hpp"
#include "../../graph.hpp"
#include "params.internal.hpp"
#include "params.overruled.hpp"
#include "params.paced.hpp"

namespace {
using namespace SOUND;
using VIEWS::RACK::Row;
using VIEWS::RACK::Standing;

auto said(const Row &row, const Standing &standing) -> String {
  if (standing.paced) return VIEWS::RACK::spoken(standing.published);
  const String reading = GRAPH::INSTANCE::reading(row.node, row.parameter);
  if (standing.value == GRAPH::INSTANCE::held(row.node, row.parameter))
    return reading;
  return VIEWS::RIG::worded(standing.published, standing.value, reading);
}

void beside(
  GUI::Handle page, const String &cell, const Row &row, Standing &standing) {
  using namespace VIEWS::RACK;
  mark(page, cell, standing.published);
  bound(page, cell, row, standing);
  arm(page, cell, row, standing);
  if (overruled(page, cell, row, standing)) standing = read(row);
  scripted(page, cell, row, standing);
  if (typed(page, cell, row, standing)) standing = read(row);
}

}  // namespace

auto SOUND::VIEWS::RACK::described(const Row &row) -> AUDIO::PLUGIN::Control {
  return GRAPH::INSTANCE::described(row.node, row.parameter);
}

auto SOUND::VIEWS::RACK::titled(const Row &row) -> String {
  return GRAPH::INSTANCE::named(row.node, row.parameter);
}

auto SOUND::VIEWS::RACK::read(const Row &row) -> Standing {
  Standing standing = {
    .published = described(row),
    .binding = CONTROL::MAP::bound(row),
    .value = COMMANDS::sounded(row, VIEWS::instant()).value,
    .paced = paced(row)};
  standing.said = ::said(row, standing);
  return standing;
}

void SOUND::VIEWS::RACK::moved(const Row &row, Float value) {
  CONTROL::SCRIPT::release(row);
  using CONTROL::Hand;
  if (COMMANDS::played(row.node, row.parameter, value, Hand::STAYS)) return;
  COMMANDS::dialled(row.node, row.parameter, value);
  COMMANDS::overrule(row.node, row.parameter);
}

void SOUND::VIEWS::RACK::turn(
  GUI::Handle page, const String &cell, const Row &row, Standing &standing) {
  if (standing.paced) return pace(page, cell, standing);
  const String dial = cell + "." + DIALLED;
  GUI::set(page, dial.c_str(), RIG::dressed(page, standing.published));
  ::beside(page, cell, row, standing);
  if (GUI::GET::dialled(page, dial.c_str())) {
    const Float held = GUI::GET::value(page, dial.c_str());
    const Flag rested = RIG::rested(page, dial);
    (rested ? moved : RACK::dial)(row, RIG::read(standing.published, held));
    standing = read(row);
    if (!RIG::typing(page, dial)) return;
    return RIG::fill(page, dial, fitted(page, cell, standing));
  }
  const Flag choice = RIG::listed(standing.published);
  RIG::draw(
    page, cell,
    {.published = standing.published,
     .value = standing.value,
     .choice = choice,
     .said = standing.said});
  if (!choice) follows(page, cell, row);
}

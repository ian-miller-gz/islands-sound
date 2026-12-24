// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "../../graph.hpp"
#include "../rig/rig.hpp"
#include "params.overruled.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

auto under(const RACK::Row &row) -> Float {
  CONTROL::Offer offer = COMMANDS::offered(row, VIEWS::instant());
  offer.memory = CONTROL::resting(row, offer.memory);
  return CONTROL::SCRIPT::under(row, offer).value;
}

}  // namespace

void SOUND::VIEWS::RACK::scripted(
  GUI::Handle page, const String &cell, const Row &row,
  const Standing &standing) {
  const Flag held = CONTROL::SCRIPT::holding(row);
  const String id = cell + "." + RIG::SET;
  GUI::set(page, id.c_str(), GUI::Visibility{held});
  if (!held) return;
  const String reading = GRAPH::INSTANCE::reading(row.node, row.parameter);
  GUI::set(
    page, id.c_str(),
    GUI::Text{RIG::worded(standing.published, ::under(row), reading)});
}

void SOUND::VIEWS::RACK::scripted(SHELL::Session &session) {
  for (const Address &address : CONTROL::SCRIPT::holds())
    session.print(std::format(
      "scripted {} {} {:.3f} {:.3f}", address.node, address.parameter,
      CONTROL::SCRIPT::held(address), ::under(address)));
}

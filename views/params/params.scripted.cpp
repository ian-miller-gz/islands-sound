// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../graph.hpp"
#include "params.overruled.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

auto under(const RACK::Row &row) -> Float {
  const Address address = RACK::addressed(row);
  CONTROL::Offer offer = RACK::offered(row);
  offer.memory = CONTROL::resting(address, offer.memory);
  return CONTROL::SCRIPT::under(address, offer).value;
}

auto reading(const RACK::Row &row) -> String {
  const AUDIO::PLUGIN::Plug &surface = *GRAPH::offered(row.node)->surface;
  const String standing =
    surface.reading == nullptr
      ? String()
      : surface.reading(GRAPH::instance(row.node), row.parameter);
  return VIEWS::RIG::worded(RACK::described(row), ::under(row), standing);
}

}  // namespace

void SOUND::VIEWS::RACK::scripted(
  GUI::Handle page, const String &cell, const Row &row) {
  const Flag held = CONTROL::SCRIPT::holding(addressed(row));
  const String id = cell + "." + RIG::SET;
  GUI::set(page, id.c_str(), GUI::Visibility{held});
  if (held) GUI::set(page, id.c_str(), GUI::Text{::reading(row)});
}

void SOUND::VIEWS::RACK::scripted(SHELL::Session &session) {
  for (const Address &address : CONTROL::SCRIPT::holds()) {
    const Row row = {.node = address.node, .parameter = address.parameter};
    session.print(std::format(
      "scripted {} {} {:.3f} {:.3f}", address.node, address.parameter,
      CONTROL::SCRIPT::held(address), ::under(row)));
  }
}

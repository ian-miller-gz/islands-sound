// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../commands.hpp"
#include "../../control.hpp"
#include "../../graph.hpp"
#include "../../render.hpp"
#include "../../timeline.hpp"
#include "../../transport.hpp"
#include "params.internal.hpp"
#include "params.overruled.hpp"

namespace {
using namespace SOUND;

auto instant() -> Whole {
  const TRANSPORT::Marker marker = TRANSPORT::marker();
  return marker.playing ? marker.position : TRANSPORT::mark();
}

void rested(
  GUI::Handle page, const String &cell, const String &dial,
  const VIEWS::RACK::Row &row) {
  if (String(GUI::GET::editing(page)) != dial || !GUI::GET::seated(page))
    return;
  const String run = VIEWS::RACK::fitted(page, cell, row);
  GUI::set(page, dial.c_str(), GUI::Text{run});
  GUI::set(page, dial.c_str(), GUI::Caret{.at = run.size(), .from = 0});
}

}  // namespace

auto SOUND::VIEWS::RACK::described(const Row &row) -> AUDIO::PLUGIN::Control {
  const AUDIO::PLUGIN::Plug &surface = *GRAPH::offered(row.node)->surface;
  AUDIO::PLUGIN::Control published;
  if (
    surface.control == nullptr ||
    !surface.control(GRAPH::instance(row.node), row.parameter, published))
    return {};
  return published;
}

void SOUND::VIEWS::RACK::moved(const Row &row, Float value) {
  CONTROL::SCRIPT::release(addressed(row));
  COMMANDS::dialled(row.node, row.parameter, value);
  COMMANDS::overrule(row.node, row.parameter);
}

auto SOUND::VIEWS::RACK::offered(const Row &row) -> CONTROL::Offer {
  const TIMELINE::Governed governed =
    RENDER::governed(addressed(row), ::instant());
  return {
    .governed = governed.stated,
    .curve = governed.value,
    .memory = GRAPH::remembered(row.node, row.parameter)};
}

auto SOUND::VIEWS::RACK::held(const Row &row) -> Float {
  return CONTROL::sounding(addressed(row), offered(row)).value;
}

auto SOUND::VIEWS::RACK::shown(const Row &row) -> String {
  const AUDIO::PLUGIN::Plug &surface = *GRAPH::offered(row.node)->surface;
  void *instance = GRAPH::instance(row.node);
  const Float value = held(row);
  const Float adopted = GRAPH::remembered(row.node, row.parameter);
  const String reading = surface.reading == nullptr
                           ? String()
                           : surface.reading(instance, row.parameter);
  return value == adopted ? reading
                          : RIG::worded(described(row), value, reading);
}

void SOUND::VIEWS::RACK::turn(
  GUI::Handle page, const String &cell, const Row &row) {
  if (head(row)) return;
  const String dial = cell + "." + DIALLED;
  const AUDIO::PLUGIN::Control published = described(row);
  GUI::set(page, dial.c_str(), RIG::dressed(page, published));
  mark(page, cell, published);
  bound(page, cell, row);
  arm(page, cell, row);
  overruled(page, cell, row);
  scripted(page, cell, row);
  typed(page, cell, row);
  if (GUI::GET::dialled(page, dial.c_str())) {
    RACK::dial(row, RIG::read(published, GUI::GET::value(page, dial.c_str())));
    return ::rested(page, cell, dial, row);
  }
  RIG::stand(page, dial, published, held(row));
  if (RIG::chosen(page, cell, published, held(row))) return;
  if (String(GUI::GET::editing(page)) != dial || !GUI::GET::seated(page))
    GUI::set(
      page, dial.c_str(),
      GUI::Text{RIG::lamped(published, held(row), fitted(page, cell, row))});
}

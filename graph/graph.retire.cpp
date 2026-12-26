// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <deque>

#include "graph.internal.hpp"

namespace {
using namespace SOUND;

using Pool = std::deque<GRAPH::Stand>;

struct Retiree {
  GRAPH::Stand *stand = nullptr;
  Whole stamp = 0;
};

Pool pool;
Vector<GRAPH::Stand *> spares;
Vector<Retiree> retirees;

void destroyed(GRAPH::Stand &stand) {
  if (stand.offer != nullptr && stand.instance != nullptr && !stand.lent)
    stand.offer->surface->destroy(stand.instance);
  stand = {};
  ::spares.push_back(&stand);
}

}  // namespace

auto SOUND::GRAPH::slot(const Stand &stand) -> Stand & {
  if (::spares.empty()) ::spares.push_back(&::pool.emplace_back());
  Stand &spare = *::spares.back();
  ::spares.pop_back();
  spare = stand;
  PLAN::reseat();
  spare.born = PLAN::written();
  spare.shaped = NONE;
  spare.kept = nullptr;
  spare.lent = false;
  return spare;
}

void SOUND::GRAPH::retire(Stand &stand) {
  PLAN::reseat();
  ::retirees.push_back({.stand = &stand, .stamp = PLAN::written()});
}

void SOUND::GRAPH::reap(Whole adopted) {
  std::erase_if(::retirees, [&](const Retiree &retiree) {
    if (retiree.stamp >= adopted) return false;
    ::destroyed(*retiree.stand);
    return true;
  });
}

void SOUND::GRAPH::reap() {
  for (const Retiree &retiree : ::retirees) ::destroyed(*retiree.stand);
  ::retirees.clear();
}

auto SOUND::GRAPH::retired() -> Whole { return ::retirees.size(); }

void SOUND::GRAPH::rest() {
  for (Whole at = 0; at < held().nodes.size(); ++at) {
    Stand &half = stand(at);
    half.stood.clear();
    half.heard = 0;
    if (half.offer == nullptr) continue;
    if (half.instance != nullptr) half.offer->surface->destroy(half.instance);
    half.instance = half.offer->surface->create(RATE, CHANNELS);
    half.kept = half.instance;
  }
  rebind();
}

void SOUND::GRAPH::supplied() {
  for (const Stand *half : stands())
    if (half->offer != nullptr && half->offer->supply != nullptr)
      half->offer->supply(half->instance);
}

auto SOUND::GRAPH::restore(const String &node, Whole parameter, Float value)
  -> Flag {
  if (vetted(node, parameter)[0] != '\0') return false;
  Vector<AUDIO::PLUGIN::Event> &stood = stand(at(node)).stood;
  for (AUDIO::PLUGIN::Event &turn : stood)
    if (turn.index == parameter) return turn.value = value, true;
  stood.push_back({AUDIO::PLUGIN::Event::CONTROLLER, 0, parameter, value});
  return true;
}

auto SOUND::GRAPH::give(const String &node, Whole parameter, Float value)
  -> Flag {
  if (vetted(node, parameter)[0] != '\0') return false;
  if (stand(at(node)).born == PLAN::written())
    return restore(node, parameter, value);
  return hand(node, parameter, value)[0] == '\0';
}

auto SOUND::GRAPH::PLAN::stood(Whole node) -> Vector<AUDIO::PLUGIN::Event> * {
  const Vector<Stand *> &stands = played().stands;
  return node < stands.size() ? &stands[node]->stood : nullptr;
}

auto SOUND::GRAPH::PLAN::heard(Whole node) -> Whole * {
  const Vector<Stand *> &stands = played().stands;
  return node < stands.size() ? &stands[node]->heard : nullptr;
}

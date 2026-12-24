// SPDX-License-Identifier: AGPL-3.0-or-later
#include "graph.internal.hpp"

namespace {
using namespace SOUND;

auto reached(const String &node, Whole out) -> GRAPH::Run * {
  if (!GRAPH::rooted(node)) return nullptr;
  Vector<GRAPH::Run> &runs = GRAPH::written(GRAPH::stand(GRAPH::at(node))).runs;
  return out < runs.size() ? &runs[out] : nullptr;
}

auto consumed(const String &node, Whole out) -> const GRAPH::Run * {
  if (!GRAPH::rooted(node)) return nullptr;
  const Vector<GRAPH::Run> &runs =
    GRAPH::published(GRAPH::stand(GRAPH::at(node))).runs;
  return out < runs.size() ? &runs[out] : nullptr;
}

}  // namespace

auto SOUND::GRAPH::worn(const String &node, Whole kind) -> Whole {
  const Vector<Port> &outs = standing().nodes[at(node)].outs;
  for (Whole out = 0; out < outs.size(); ++out)
    if (outs[out].kind == kind) return out;
  return NONE;
}

auto SOUND::GRAPH::develop(
  const String &node, Whole out, Whole at, Whole pitch, Float velocity,
  Whole length) -> Flag {
  Run *run = ::reached(node, out);
  if (run == nullptr) return false;
  run->developed.push_back(
    {AUDIO::PLUGIN::Event::NOTE_ON, at, pitch, velocity});
  run->developed.push_back(
    {AUDIO::PLUGIN::Event::NOTE_OFF, at + length, pitch, 0});
  return true;
}

auto SOUND::GRAPH::develop(
  const String &node, Whole out, const AUDIO::PLUGIN::Event &edge) -> Flag {
  Run *run = ::reached(node, out);
  if (run == nullptr) return false;
  ordered(run->developed, edge);
  return true;
}

auto SOUND::GRAPH::develop(
  const String &node, Whole out, Whole at, const Vector<Excerpt> &excerpts)
  -> Flag {
  Run *run = ::reached(node, out);
  if (run == nullptr) return false;
  for (const Excerpt &excerpt : excerpts) {
    run->laid.push_back(excerpt);
    run->laid.back().at += at;
  }
  return true;
}

auto SOUND::GRAPH::developed(const String &node, Whole out)
  -> const Vector<AUDIO::PLUGIN::Event> & {
  static const Vector<AUDIO::PLUGIN::Event> nothing;
  const Run *run = ::consumed(node, out);
  return run == nullptr ? nothing : run->developed;
}

void SOUND::GRAPH::clear(const String &node) {
  const Whole stood = at(node);
  if (stood == NONE) return;
  Tape &tape = written(stand(stood));
  for (Run &run : tape.runs) run = {};
  tape.dialled.clear();
}

auto SOUND::GRAPH::hand(
  const String &node, const AUDIO::PLUGIN::Event &edge, Whole arrived) -> Flag {
  if (!rooted(node)) return false;
  const Whole out = worn(node, KIND::NOTES);
  return out != NONE && hand(node, out, edge, arrived);
}

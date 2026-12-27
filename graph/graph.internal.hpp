// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "graph.hpp"
#include "graph.faults.hpp"
#include "graph.plan.hpp"
#include "graph.retire.hpp"
#include "graph.vetted.hpp"

namespace SOUND::GRAPH {

struct Run {
  Vector<AUDIO::PLUGIN::Event> developed;
  Vector<Excerpt> laid;
};

struct Tape {
  Vector<Run> runs;
  Vector<AUDIO::PLUGIN::Event> dialled;
  Whole stamp = 0;
};

constexpr Whole FACES = 3;

struct Stand {
  const PLUGIN::Offer *offer = nullptr;
  void *instance = nullptr;
  Tape tapes[2];
  Intake held;
  Intake intakes[FACES];
  std::shared_ptr<Mark> mark;
  Vector<AUDIO::PLUGIN::Event> stood;
  Whole stamps[FACES] = {};
  Whole heard = 0;
  Whole stirred = 1;
  Whole born = 0;
  Whole shaped = NONE;
  void *kept = nullptr;
  Flag lacking = false;
  Flag lent = false;
};

auto standing() -> Graph &;
auto stand(Whole at) -> Stand &;
auto stands() -> Vector<Stand *> &;

auto slot(const Stand &stand) -> Stand &;

void retire(Stand &stand);
void retire(Whole at);

auto renew(Whole at) -> Stand &;

void reap();

auto added(const Node &node, const Stand &stand) -> String;

void append(Stand &stand, const Handed &entry);

void stir();

void reckon();

auto written(Stand &stand) -> Tape &;
auto walked(const Stand &stand) -> const Tape &;

auto published(const Stand &stand) -> const Tape &;

void sort(Stand &stand);

void ordered(
  Vector<AUDIO::PLUGIN::Event> &run, const AUDIO::PLUGIN::Event &edge);

auto stamped(const String &word) -> String;

auto mirrored(const Port &port) -> Port;

auto worn(const String &node, Whole kind) -> Whole;

auto noted(const String &node, Whole out) -> Flag;

auto circled(const Wire &candidate) -> Flag;

void rebind();

auto surfaced(const Node &node) -> Flag;

void shed(const Wire &drawn);
void shed(const String &gone);

void unprobed();

}  // namespace SOUND::GRAPH

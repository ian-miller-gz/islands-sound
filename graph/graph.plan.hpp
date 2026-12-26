// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.hpp"
#include "graph.group.hpp"
#include "graph.routes.hpp"

namespace SOUND::GRAPH {

struct Stand;

struct Cut {
  String root;
  Whole number = NONE;
  Whole lane = NONE;
};

struct Exit {
  Whole root = NONE;
  Flag metered = false;
};

struct Plan {
  Vector<Node> nodes;
  Vector<Wire> wires;
  Vector<Whole> sources;
  Vector<Vector<Whole>> feeds;
  Vector<Vector<Hearing>> hearings;
  Vector<Exit> exits;
  Vector<Whole> devices;
  Vector<Vector<Cut>> cuts;
  Vector<Stand *> stands;
  Vector<Whole> order;
  ROUTES::Table routes;
  Flag whole = false;
  Whole count = 0;
};

auto played() -> const Plan &;

void plan(const Vector<Whole> &order, Flag whole);

void cuts(const Plan &before, Plan &after);

void staged(Plan &plan);

namespace GET {

auto seated() -> const Vector<Stand *> &;

}  // namespace GET

namespace PLAN {

constexpr Whole SIDES = 2;

void owe();

auto spare() -> Whole;

void adopt();

auto adopted() -> Whole;

auto written() -> Whole;

void reseat();

auto due() -> Whole;

auto side() -> Whole;

auto at(const String &name) -> Whole;

auto offered(Whole node) -> const PLUGIN::Offer *;

auto instance(Whole node) -> void *;

auto developed(Whole node, Whole out) -> const Vector<AUDIO::PLUGIN::Event> &;

auto laid(Whole node, Whole out) -> const Vector<Excerpt> &;

auto dialled(Whole node) -> const Vector<AUDIO::PLUGIN::Event> &;

auto taken(Whole node) -> const Intake &;

auto stood(Whole node) -> Vector<AUDIO::PLUGIN::Event> *;

auto heard(Whole node) -> Whole *;

}  // namespace PLAN

}  // namespace SOUND::GRAPH

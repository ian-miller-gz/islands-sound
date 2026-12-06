// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include "../commands.hpp"
#include "../control.hpp"
#include "../history.hpp"
#include "../master.hpp"
#include "commands.held.hpp"

namespace SOUND::HISTORY::WORD {

constexpr STRING::Hot DIAL = "dial";
constexpr STRING::Hot LENGTH = "length";
constexpr STRING::Hot COLOUR = "colour";
constexpr STRING::Hot ADMIT = "admit";
constexpr STRING::Hot BYPASS = "bypass";
constexpr STRING::Hot KIND = "kind";

}  // namespace SOUND::HISTORY::WORD

namespace SOUND::COMMANDS {

namespace CHANGE {

auto named(const Change &change) -> String;
auto named(const Change &change, const String &value) -> Flag;

auto bussed(const Change &change) -> String;
auto bussed(const Change &change, const String &value) -> Flag;

auto homed(const Change &change) -> String;
auto homed(const Change &change, const String &value) -> Flag;

auto quieted(const Change &change) -> String;
auto quieted(const Change &change, const String &value) -> Flag;

auto scripted(const Change &change) -> String;
auto scripted(const Change &change, const String &value) -> Flag;

auto paced(const Change &change) -> String;
auto paced(const Change &change, const String &value) -> Flag;

auto metred(const Change &change) -> String;
auto metred(const Change &change, const String &value) -> Flag;

auto keyed(const Change &change) -> String;
auto keyed(const Change &change, const String &value) -> Flag;

auto flagged(const Change &change) -> String;
auto flagged(const Change &change, const String &value) -> Flag;

auto looped(const Change &change) -> String;
auto looped(const Change &change, const String &value) -> Flag;

auto ended(const Change &change) -> String;
auto ended(const Change &change, const String &value) -> Flag;

auto dialled(const Change &change) -> String;
auto dialled(const Change &change, const String &value) -> Flag;

auto lengthened(const Change &change) -> String;
auto lengthened(const Change &change, const String &value) -> Flag;

auto admitted(const Change &change) -> String;
auto admitted(const Change &change, const String &value) -> Flag;

auto bypassed(const Change &change) -> String;
auto bypassed(const Change &change, const String &value) -> Flag;

auto kinded(const Change &change) -> String;
auto kinded(const Change &change, const String &value) -> Flag;

auto relays(const Change &change) -> Flag;
auto laid(const Change &change, Flag shelved = false) -> Vector<Placement>;
auto relaid(Vector<Placement> laid, Flag shelved = false)
  -> Vector<Placement>;

struct Carry {
  Vector<Tempo> stood;
  Vector<ARRANGEMENT::TRACK::LANE::Clip> rulers;
};

auto carrying(const Change &change) -> Carry;

void carried(const Carry &carry, Flag written);

}  // namespace CHANGE

auto stated(const Change &change) -> String;

auto state(const Change &change, const String &value) -> Flag;

auto kept(Change change, const String &said = String()) -> Flag;

void landed(const CONTROL::Take &take);

void dialled(const CONTROL::Take &take);

auto reeled() -> String;

void rows(SHELL::Session &session, const Stock &stock);

void loops(SHELL::Session &session);

auto lined(Whole index, const Edit &edit) -> String;

void rowed(const Edit &edit, Flag standing);

void rewrote(const Edit &edit, Flag back);

auto berthed(const String &page) -> Vector<Change>;

auto shedding() -> Edit &;
void rehanded(const Edit &taken, Flag back);
void rewired(SHELL::Session &session, const Edit &edit, Flag back, Edit &shed);

auto walked(SHELL::Session &session, Flag back) -> String;

struct Asked {
  Whole words = 0, at = 0;
  Flag placed = false, off = false;
};

auto asked(const SHELL::Session &session) -> Asked;

auto spanned() -> Span;

auto bounced(
  const Vector<MASTER::Source> &sources, Span span,
  Vector<Vector<Float>> &lanes) -> Flag;

void route(const String &root);

auto leaving(const String &root) -> Vector<MASTER::Source>;

auto unnamed(Vector<String> paths) -> Vector<String>;

void orphaned();

auto checkpointed() -> Whole;

struct Gathered : SHELL::Session {
  Vector<String> lines;
  void print(const String &line) override { lines.push_back(line); }
  void clear() override {}
  void close() override {}
};

}  // namespace SOUND::COMMANDS

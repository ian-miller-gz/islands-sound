// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common/fields.hpp>

#include "session.hpp"

namespace SOUND::SESSION {

auto held() -> const Session &;

void seated(const String &plugin);

void adopt(const Session &document);

auto save(
  const String &name, const Setting &setting, const Arrangement &tracks,
  const Inventory &pool, const Graph &wiring, const Vector<Value> &values,
  const History &history) -> Flag;

auto open(const String &name) -> STRING::Hot;

auto recovered(const String &name) -> Flag;

auto recover(
  const String &name, const Setting &setting, const Arrangement &tracks,
  const Inventory &pool, const Graph &wiring, const Vector<Value> &values,
  const History &history) -> Flag;

auto restore(const String &name) -> STRING::Hot;

void primed();

void forget(const String &name);

auto rewritten() -> Whole;

auto husks() -> Vector<Husk>;

void unhusked();

auto names() -> Vector<String>;

auto exists(const String &name) -> Flag;

auto stale(const String &name) -> Flag;

auto takes(const String &name) -> Vector<String>;

auto erase(const String &name) -> Flag;

auto rename(const String &from, const String &to) -> Flag;

void retitle(const String &name);

void moved(const String &from, const String &to);

void keep(const String &name, const FIELDS::Map &face);

auto kept(const String &name, FIELDS::Map &face) -> Flag;

void settle(const String &key, const FIELDS::Map &row);

auto settled(const String &key, FIELDS::Map &row) -> Flag;

auto favourites() -> const Vector<String> &;

auto favour(const String &plugin, Flag on) -> Flag;

void close();

}  // namespace SOUND::SESSION

namespace SOUND::SESSION::PRESETS {

auto names(const String &plugin) -> Vector<String>;
auto read(const String &plugin, const String &name, Vector<Float> &values)
  -> Flag;
void keep(
  const String &plugin, const String &name, const Vector<Float> &values);
auto drop(const String &plugin, const String &name) -> Flag;

}  // namespace SOUND::SESSION::PRESETS

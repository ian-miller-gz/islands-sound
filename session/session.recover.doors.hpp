// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "session.hpp"

namespace SOUND::SESSION {

auto recovered(const String &name) -> Flag;

auto recover(
  const String &name, const Setting &setting, const Arrangement &tracks,
  const Inventory &pool, const Graph &wiring, const Vector<Value> &values,
  const History &history) -> Flag;

auto restore(const String &name, const String &key) -> STRING::Hot;

void primed();

void forget(const String &name);

void forgotten(const String &key);

void part(const String &name);

auto waiting(const String &name) -> Vector<String>;

auto parted(const String &key) -> String;

auto recoverable() -> Vector<String>;

void moved(const String &from, const String &to);

}  // namespace SOUND::SESSION

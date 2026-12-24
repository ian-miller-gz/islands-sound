// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "inventory.doors.hpp"
#include "inventory.riff.hpp"

namespace SOUND::INVENTORY {

auto standing() -> Inventory &;

constexpr STRING::Hot UNREADABLE = "unreadable";

auto refused(std::istream &file, RIFF::Shape &shape) -> STRING::Hot;

auto berth(const String &session) -> String;

auto home() -> String;

auto finished(const String &part, const String &path) -> Flag;

auto filed(const Take &take, const String &path) -> Flag;

auto named(const String &from, const String &path) -> Flag;

auto copied(const String &session, Housed &told) -> Flag;

auto written(const Vector<Vector<Float>> &lanes, const String &path) -> Flag;

auto whole(const Take &take) -> Flag;

auto loose(const Stock &stock) -> Flag;

void stir();
void stir(Whole stock);

void landed(Whole stock);

}  // namespace SOUND::INVENTORY

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads/shared.hpp>

#include "scan.hpp"

namespace SOUND::PLUGIN::SCAN {

using Halt = THREADS::Shared<Flag>;

auto homes(const Halt &halted) -> Vector<String>;

void standing(Vector<String> &roots, const String &root, const Halt &halted);

auto pin() -> Flag;

auto walk(const Vector<String> &own, const Halt &halted) -> Report;

auto kept() -> Report &;

auto keep(Report &&walked) -> Flag;

}  // namespace SOUND::PLUGIN::SCAN

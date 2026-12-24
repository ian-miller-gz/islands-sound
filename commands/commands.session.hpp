// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>

namespace SOUND::COMMANDS {

auto unnamed(Vector<String> paths) -> Vector<String>;

void orphaned();

auto reread(SHELL::Session &told) -> Vector<String>;

auto absented(const Vector<String> &missing, const String &notice) -> String;

namespace OWED {
void settled();
void put();
}  // namespace OWED

namespace LEAVING {
void settled(Flag lacking);
}  // namespace LEAVING

auto secured() -> Flag;

auto checkpointed() -> Whole;

}  // namespace SOUND::COMMANDS

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"
#include "../inventory.hpp"

namespace SOUND::COMMANDS {

struct Sent {
  Whole out = 0;
  Event event;
};

void fire();
auto deliver(const String &node, Whole in, const Event &event) -> Vector<Sent>;
auto executed(const String &node, Whole in, const Event &event) -> Vector<Sent>;
void executed(SHELL::Session &session);
auto gated(const String &node, Whole in, const Event &event) -> Vector<Sent>;
void gated(SHELL::Session &session);

}  // namespace SOUND::COMMANDS

namespace SOUND::COMMANDS::LOOP {

void wrap(Flag on);
void restore();
void forget();

}  // namespace SOUND::COMMANDS::LOOP

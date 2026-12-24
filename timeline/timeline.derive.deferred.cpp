// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "timeline.derive.hpp"

namespace {
Whole depth = 0;
}  // namespace

SOUND::TIMELINE::DERIVE::Deferred::Deferred() { ++::depth; }
SOUND::TIMELINE::DERIVE::Deferred::~Deferred() { --::depth; }

SOUND::TIMELINE::DERIVE::Waited::Waited() : depth(std::exchange(::depth, 0)) {}
SOUND::TIMELINE::DERIVE::Waited::~Waited() { ::depth = depth; }

auto SOUND::TIMELINE::DERIVE::deferred() -> Flag { return ::depth != 0; }

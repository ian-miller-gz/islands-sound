// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads/shared.hpp>

#include "journal.push.hpp"

namespace SOUND::JOURNAL {

constexpr Whole EPOCH = Whole(1) << 40;

struct Ring {
  Vector<Float> samples;
  Vector<Block> blocks;
  THREADS::Shared<Whole> written{0}, read{0};
  THREADS::Shared<Whole> filled{0}, freed{0};
  THREADS::Shared<Whole> stood{EPOCH}, lost{0};
  THREADS::Shared<Whole> counts[SOURCES] = {};
};

auto ring(Feed feed) -> Ring &;

}  // namespace SOUND::JOURNAL

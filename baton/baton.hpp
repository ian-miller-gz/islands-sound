// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <chrono>

#include <common.hpp>
#include <threads.hpp>

namespace SOUND {

struct Baton {
  THREADS::Signal back{THREADS::READY};
  THREADS::Shared<Flag> given{true};
};

}  // namespace SOUND

namespace SOUND::BATON {

void pass(Baton &baton);

auto taken(Baton &baton) -> Flag;

void wait(Baton &baton);

auto wait(Baton &baton, std::chrono::milliseconds most) -> Flag;

}  // namespace SOUND::BATON

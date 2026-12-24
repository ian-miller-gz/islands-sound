// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.take.hpp"

namespace SOUND::CONTROL {

auto moved(Whole at, Integer by) -> Whole;

auto passed(const Take &take, Whole elapsed) -> Whole;

auto ended(const Take &take, Whole pass) -> Whole;

auto placed(const Take &take, Whole elapsed) -> Whole;

auto spanned(const Take &take) -> Span;

}  // namespace SOUND::CONTROL

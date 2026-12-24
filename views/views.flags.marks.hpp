// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::VIEWS::MARKS {

void tagged(const Span &at);

void looped(const Span &at);

void opened(const Span &at);

void closed(const Span &at);

}  // namespace SOUND::VIEWS::MARKS

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "dress.colour.hpp"
#include "dress.hpp"

namespace SOUND::DRESS {

struct Span {
  Float least = 0.0f, most = 0.0f;
};

auto span(GUI::Theme shade, Main which) -> Span;

auto keyed(GUI::Theme shade, Main which) -> Float;

}  // namespace SOUND::DRESS

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "contour.hpp"

namespace SOUND::CONTOUR::DESK {

struct Source {
  Samples lanes;
  Float ratio = 0.0f;
  Integer cents = 0;
  Flag unread = false;
  auto operator==(const Source &other) const -> Flag;
};

auto kept(const Source &source) -> const Vector<Found> *;

auto found(const Source &source) -> const Vector<Found> *;

void tend();

auto reading() -> Flag;

void close();

}  // namespace SOUND::CONTOUR::DESK

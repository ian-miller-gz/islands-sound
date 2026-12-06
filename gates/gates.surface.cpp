// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "gates.internal.hpp"

namespace {
using namespace SOUND::GATES;

constexpr STRING::Hot ROW = "Op";

auto sane(void *instance, Whole index) -> Flag {
  return instance != nullptr && index == OP;
}

auto step(void *instance) -> Whole {
  return static_cast<Whole>(std::lround(SURFACE::held(instance, OP)));
}

}  // namespace

auto SOUND::GATES::SURFACE::parameters(void *instance) -> Whole {
  return instance == nullptr ? 0 : ROWS;
}

auto SOUND::GATES::SURFACE::name(void *instance, Whole index) -> String {
  return ::sane(instance, index) ? ROW : String();
}

auto SOUND::GATES::SURFACE::held(void *instance, Whole index) -> Float {
  if (!::sane(instance, index)) return LEAST;
  return *static_cast<const Float *>(instance);
}

auto SOUND::GATES::SURFACE::reading(void *instance, Whole index) -> String {
  return ::sane(instance, index) ? OPS[::step(instance)] : String();
}

auto SOUND::GATES::SURFACE::control(
  void *instance, Whole index, AUDIO::PLUGIN::Control &out) -> Flag {
  if (!::sane(instance, index)) return false;
  out = {
    .steps = COUNT - 1,
    .labels = {std::begin(OPS), std::end(OPS)},
    .resting = RESTING,
    .least = LEAST,
    .most = MOST};
  return true;
}

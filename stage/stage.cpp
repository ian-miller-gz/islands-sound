// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stage.internal.hpp"

#include <algorithm>
#include <cmath>
#include <format>

namespace {
using namespace SOUND;
using STAGE::Level;

struct Row {
  STRING::Hot name = "", unit = "";
  Float resting = 0.0f, least = 0.0f, most = 0.0f;
};

constexpr Row ROWS[STAGE::PARAMETERS] = {
  {"Volume", "dB", STAGE::UNITY, STAGE::SILENT, STAGE::LOUDEST},
  {"Pan", "", STAGE::CENTRE, STAGE::LEFT, STAGE::RIGHT}};

constexpr STRING::Hot NOTHING = "-inf", MIDDLE = "C";
constexpr Float NIL = 0.05f, HALF = 0.5f;

auto level(void *instance) -> Level & {
  return *static_cast<Level *>(instance);
}

auto sane(void *instance, Whole parameter) -> Flag {
  return instance != nullptr && parameter < STAGE::PARAMETERS;
}

auto create(Whole, Whole) -> void * { return new Level; }

void destroy(void *instance) { delete static_cast<Level *>(instance); }

auto parameters(void *) -> Whole { return STAGE::PARAMETERS; }

auto name(void *instance, Whole parameter) -> String {
  return ::sane(instance, parameter) ? ::ROWS[parameter].name : "";
}

auto held(void *instance, Whole parameter) -> Float {
  if (!::sane(instance, parameter)) return 0.0f;
  return ::level(instance).held[parameter].load();
}

auto reading(void *instance, Whole parameter) -> String {
  return STAGE::spoken(parameter, ::held(instance, parameter));
}

auto control(void *instance, Whole parameter, AUDIO::PLUGIN::Control &out)
  -> Flag {
  if (!::sane(instance, parameter)) return false;
  const Row &row = ::ROWS[parameter];
  out = {
    .unit = row.unit,
    .resting = row.resting,
    .least = row.least,
    .most = row.most};
  return true;
}

const AUDIO::PLUGIN::Plug SURFACE = {
  .create = ::create,
  .destroy = ::destroy,
  .parameters = ::parameters,
  .name = ::name,
  .reading = ::reading,
  .held = ::held,
  .control = ::control};

const PLUGIN::Offer OFFER = {.name = "stage", .surface = &::SURFACE};

}  // namespace

auto SOUND::STAGE::offer() -> const PLUGIN::Offer & { return ::OFFER; }

auto SOUND::STAGE::clamped(Whole parameter, Float value) -> Float {
  return std::clamp(value, ::ROWS[parameter].least, ::ROWS[parameter].most);
}

auto SOUND::STAGE::spoken(Whole parameter, Float value) -> String {
  if (parameter == VOLUME) {
    if (value <= SILENT) return ::NOTHING;
    return std::format("{:.1f}", std::abs(value) < ::NIL ? UNITY : value);
  }
  if (std::abs(value) < ::HALF) return ::MIDDLE;
  return std::format("{:.0f} {}", std::abs(value), value < CENTRE ? "L" : "R");
}

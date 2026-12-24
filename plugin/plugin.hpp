// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/plugin.hpp>

#include "panel.hpp"

namespace SOUND::PLUGIN {

constexpr Whole ROOM = 512;

constexpr STRING::Hot NATIVE = "native";
constexpr STRING::Hot VST3 = "vst3";

constexpr STRING::Hot MONO = "mono";
constexpr STRING::Hot POLY = "poly";
constexpr STRING::Hot PERCUSSION = "percussion";
constexpr STRING::Hot LOGIC = "logic";

constexpr Whole NOTHING = static_cast<Whole>(-1);

struct Pace {
  Whole tempo = NOTHING, follow = NOTHING;
};

struct Offer {
  STRING::Hot name = "";
  STRING::Hot from = NATIVE;
  STRING::Hot type = "";
  STRING::Hot voicing = "";
  const AUDIO::PLUGIN::Plug *surface = nullptr;
  auto (*answer)(
    void *instance, const AUDIO::PLUGIN::Event *events, Whole count,
    AUDIO::PLUGIN::Event *out, Whole room) -> Whole = nullptr;
  void (*listen)(void *instance) = nullptr;
  auto (*bind)(void *instance, const String &device, Whole lane)
    -> Flag = nullptr;
  std::span<const PANEL::Run> panels = {};
  Flag clocked = false;
  Pace pace = {};
  Whole needs = NOTHING;
  void (*supply)(void *instance) = nullptr;
};

namespace TRANSPORT {
constexpr Whole STOPPED = 0, PLAYING = 1, POSITION = 2;
}  // namespace TRANSPORT

auto offer(const Offer &row) -> Flag;

auto catalog() -> const Vector<Offer> &;

auto found(const String &name) -> const Offer *;
auto bound(const String &name) -> Flag;

constexpr Float FULL = 127.0f;

namespace TAPER {
enum : Whole { STRAIGHT, CURVED, RATIO };
constexpr Float WIDE = 8.0f;
constexpr Float POWER = 3.0f;
}  // namespace TAPER

auto taper(const AUDIO::PLUGIN::Control &described) -> Whole;

auto scaled(const AUDIO::PLUGIN::Control &described, Float drawn) -> Float;
auto placed(const AUDIO::PLUGIN::Control &described, Float value) -> Float;
auto linear(const AUDIO::PLUGIN::Control &described, Float drawn) -> Float;

namespace SHARE {
constexpr STRING::Hot UNIT = "%";
constexpr Float MOST = 2.0f;
constexpr Float WHOLE = 100.0f;
}  // namespace SHARE

auto percent(const AUDIO::PLUGIN::Control &described) -> Float;

}  // namespace SOUND::PLUGIN

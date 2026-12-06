// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../kind.hpp"
#include "../../plugin.hpp"

namespace SOUND::MIDIIN {

constexpr STRING::Hot NAME = "midiin";
constexpr STRING::Hot TYPE = "device";
constexpr Whole CHANNEL = 0;
constexpr Whole CHANNELS = KIND::CHANNELS;
constexpr STRING::Hot ANY = "any";

namespace LABEL {
constexpr STRING::Hot CHANNEL = "Channel";
constexpr STRING::Hot NOTES = "notes";
constexpr STRING::Hot CONTROL = "control";
constexpr STRING::Hot PROGRAM = "program";
}  // namespace LABEL

struct Midiin {
  String device;
  Float channel = 0.0f;
};

auto said(Whole channel) -> String;

auto listen(void *instance, const String &device, Whole lane) -> Flag;

}  // namespace SOUND::MIDIIN

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <island/audio.hpp>
#include <string>

#include "../render.hpp"
#include "../score.hpp"
#include "../text.hpp"
#include "views.offset.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;
namespace VOICE = SOUND::RENDER::VOICE;

constexpr STRING::Hot KEY = "buffer", DEVICE = "settings.device";
constexpr STRING::Hot BUTTON = "settings.buffer.{}";
constexpr STRING::Hot TIMES = "settings.buffer.{}.time";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";
constexpr STRING::Hot SPAN = "settings.buffer.span";
constexpr STRING::Hot FIGURE = "{:.1f}";
constexpr STRING::Hot READING = "settings.device.reading";
constexpr STRING::Hot ABSENT = "settings.device.absent";
constexpr Float MILLI = 1000.0f;

Whole chosen = VOICE::RESTING;
Whole timed = NONE;

auto button(Whole size) -> String { return std::format(::BUTTON, size); }

auto rate() -> Whole {
  const ::AUDIO::Report report = ::AUDIO::GET::report();
  return report.driver.empty() ? RATE : report.rate;
}

auto span(Whole size, Whole rate) -> String {
  return TEXT::fill(
    ::SPAN, std::format(::FIGURE, Float(size) * ::MILLI / Float(rate)));
}

void spans(GUI::Handle page) {
  const Whole rate = ::rate();
  if (rate == ::timed) return;
  ::timed = rate;
  for (Whole size : VOICE::SIZES)
    GUI::set(
      page, std::format(::TIMES, size).c_str(), GUI::Text{::span(size, rate)});
}

void dressed(GUI::Handle page) {
  for (Whole size : VOICE::SIZES) {
    const STRING::Hot dress = size == ::chosen ? ::LIT : ::PLAIN;
    GUI::set(page, ::button(size).c_str(), GUI::Style{dress});
  }
}

void fetched(GUI::Handle page) {
  ::spans(page);
  const ::AUDIO::Report report = ::AUDIO::GET::report();
  const String text = report.driver.empty()
                        ? TEXT::get(::ABSENT)
                        : TEXT::fill(
                            ::READING, VIEWS::AUDIO::SYSTEM::named(),
                            report.granted, report.rate);
  GUI::set(page, ::DEVICE, GUI::Text{text});
}

void taken(GUI::Handle page, Whole size) {
  ::chosen = size;
  VOICE::buffer(size);
  VIEWS::KEPT::put(::KEY, std::to_string(size));
  ::dressed(page);
  GUI::edit(page, ::button(size).c_str());
}

}  // namespace

void SOUND::VIEWS::AUDIO::settled() {
  SYSTEM::settled();
  const String kept = KEPT::get(::KEY);
  ::chosen = VOICE::RESTING;
  for (Whole size : VOICE::SIZES)
    if (kept == std::to_string(size)) ::chosen = size;
  VOICE::buffer(::chosen);
  DEVICES::settled();
  STORAGE::settled();
}

void SOUND::VIEWS::AUDIO::stood(GUI::Handle page) {
  SYSTEM::stood(page);
  ::dressed(page);
  ::timed = NONE;
  ::fetched(page);
  DEVICES::turned(page);
  OFFSET::stood(page);
  STORAGE::stood(page);
}

void SOUND::VIEWS::AUDIO::turned(GUI::Handle page) {
  SYSTEM::turned(page);
  for (Whole size : VOICE::SIZES)
    if (GUI::GET::clicked(page, ::button(size).c_str())) ::taken(page, size);
  ::fetched(page);
  DEVICES::turned(page);
  OFFSET::turned(page);
  STORAGE::turned(page);
}

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cache.hpp"
#include "../text.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;
using SOUND::CACHE::Bits;

constexpr STRING::Hot KEY = "cache", CLEAR = "settings.cache.clear";
constexpr STRING::Hot USED = "settings.cache.used";
constexpr STRING::Hot LIT = "selected", PLAIN = "place";
constexpr STRING::Hot MEGA = "settings.cache.used.mega";
constexpr STRING::Hot GIGA = "settings.cache.used.giga";
constexpr STRING::Hot FIGURE = "{:.1f}", COUNT = "{}";
constexpr Bits MILLION = 1000000, BILLION = 1000 * MILLION;

struct Limit {
  STRING::Hot id, kept;
  Bits bytes;
};

constexpr Limit LIMITS[] = {
  {"settings.cache.off", "off", 0},
  {"settings.cache.1", "1", BILLION},
  {"settings.cache.4", "4", 4 * BILLION},
  {"settings.cache.16", "16", 16 * BILLION}};
constexpr Whole RESTING = 2;

auto figure(Bits bytes) -> String {
  if (bytes < BILLION)
    return TEXT::fill(::MEGA, std::format(::COUNT, bytes / MILLION));
  return TEXT::fill(
    ::GIGA, std::format(::FIGURE, Exact(bytes) / Exact(BILLION)));
}

void written(GUI::Handle page) {
  for (const Limit &most : ::LIMITS) {
    const Flag on = CACHE::GET::limit() == most.bytes;
    GUI::set(page, most.id, GUI::Style{on ? ::LIT : ::PLAIN});
  }
  GUI::set(page, ::USED, GUI::Text{::figure(CACHE::GET::used())});
}

}  // namespace

void SOUND::VIEWS::STORAGE::settled() {
  const String kept = KEPT::get(::KEY);
  Bits bytes = ::LIMITS[::RESTING].bytes;
  for (const Limit &most : ::LIMITS)
    if (kept == most.kept) bytes = most.bytes;
  CACHE::limit(bytes);
}

void SOUND::VIEWS::STORAGE::stood(GUI::Handle page) {
  CACHE::survey();
  ::written(page);
}

void SOUND::VIEWS::STORAGE::turned(GUI::Handle page) {
  for (const Limit &most : ::LIMITS) {
    if (!GUI::GET::clicked(page, most.id)) continue;
    KEPT::put(::KEY, most.kept);
    CACHE::limit(most.bytes);
    GUI::edit(page, most.id);
  }
  if (GUI::GET::clicked(page, ::CLEAR)) CACHE::clear();
  ::written(page);
}

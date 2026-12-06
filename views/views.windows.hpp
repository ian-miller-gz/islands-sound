// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/graphics/backend/passes.hpp>
#include <island/gui/gui.hpp>

namespace SOUND::VIEWS::WINDOWS {

constexpr Whole HOME = 0, AWAY = 1;
constexpr STRING::Hot NAMES[] = {"home", "away"};
constexpr Whole COUNT = 2;

auto current() -> Whole;

struct Stand {
  explicit Stand(Whole window);
  ~Stand();
  Stand(const Stand &) = delete;
  auto operator=(const Stand &) -> Stand & = delete;
  Whole before = HOME;
};

template <typename Held>
struct Each {
  Held each[COUNT] = {};
  Each() = default;
  explicit Each(const Held &first) {
    for (Held &one : each) one = first;
  }
  auto operator()() -> Held & { return each[current()]; }
  auto operator()() const -> const Held & { return each[current()]; }
};

auto claimant() -> GUI::Handle;

auto unclaimed() -> INPUT::KEYS::Event;

void mount(STRING::Hot assets);

auto standing() -> Flag;

auto asked() -> Flag;

auto number() -> Whole;

void open(Whole row);

auto pop(Whole region) -> Flag;

void doors();

void settle();

void shut();

void frame(Vector<GFX::Pass> &passes);

auto generation() -> Whole;

auto face() -> GUI::Handle;

auto fronted() -> Whole;

void front(Whole window);

void fronting();

void keyed();

struct Regional {
  Regional();
  ~Regional();
  Regional(const Regional &) = delete;
  auto operator=(const Regional &) -> Regional & = delete;
  Flag before = false;
};

auto hushed() -> Flag;

}  // namespace SOUND::VIEWS::WINDOWS

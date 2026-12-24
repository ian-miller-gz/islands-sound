// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <threads.hpp>

#include "../counted.hpp"
#include "transport.hpp"

namespace SOUND::TRANSPORT {

struct Reading {
  Whole position = 0;
  Whole locates = 0;
  Whole wraps = 0;
  Whole counts = 0;
  Whole origin = 0;
  Flag rolling = false;
  Whole made = 0;
};

auto torn() -> THREADS::Shared<Whole> &;

template <class Kind>
struct Relay {
  static constexpr Whole FRESH = 4, ROW = 3;
  Kind rows[3];
  THREADS::Shared<Whole> marks[3] = {};
  THREADS::Shared<Whole> middle{1};
  Whole back = 0, front = 2;

  void publish(const Kind &stated) {
    marks[back].fetch_add(1, std::memory_order_acq_rel);
    rows[back] = stated;
    marks[back].fetch_add(1, std::memory_order_acq_rel);
    back = middle.exchange(back | FRESH, std::memory_order_acq_rel) & ROW;
  }

  auto read() -> Kind {
    if ((middle.load(std::memory_order_acquire) & FRESH) != 0)
      front = middle.exchange(front, std::memory_order_acq_rel) & ROW;
    if (!COUNTED) return rows[front];
    const Whole mark = marks[front].load(std::memory_order_acquire);
    const Kind row = rows[front];
    if (mark % 2 != 0 || marks[front].load(std::memory_order_acquire) != mark)
      torn().fetch_add(1);
    return row;
  }
};

using Mirror = Relay<Reading>;
using Deck = Relay<Statement>;

struct Clockwork {
  Setting setting;
  Statement want;
  Deck deck;
  Mirror mirror;
  Statement taken;
  Whole position = 0;
  Whole started = 0;
  Whole locates = 0;
  Whole wraps = 0;
  Whole counts = 0, left = 0, ticked = NONE;
  Whole origin = 0;
  Flag rolling = false;
  Whole made = 0;
};

auto clockwork() -> Clockwork &;

void state();

auto clicked(Whole pulse, const Click &stood) -> Click;

}  // namespace SOUND::TRANSPORT

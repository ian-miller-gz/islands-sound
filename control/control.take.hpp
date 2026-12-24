// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../journal.hpp"
#include "../stock.hpp"

namespace SOUND::CONTROL {

struct Arm {
  Whole track = NONE, lane = NONE;
  auto operator==(const Arm &) const -> Bool = default;
};

struct Seat {
  String root;
  Whole track = NONE, lane = NONE, kind = NONE, source = NONE;
  auto operator==(const Seat &) const -> Bool = default;
};

struct Played {
  Whole seat = 0, pitch = 0;
  Whole at = 0, length = 0;
  Float velocity = 0.0f;
};

struct Turned {
  Address address;
  Whole at = 0;
  Float value = 0.0f;
  Flag lifted = false;
};

struct Dialled {
  Whole seat = 0, number = 0;
  Whole at = 0;
  Float value = 0.0f;
};

struct Pass {
  Whole elapsed = 0;
  Whole at = 0;
};

struct Take {
  Vector<Seat> seats;
  Vector<Played> notes, held;
  Vector<Turned> turned;
  Vector<Dialled> dialled;
  JOURNAL::Sound sound;
  Whole at = 0;
  Whole frames = 0;
  Whole lead = 0;
  Whole heard = 0, tapped = 0;
  Integer shift = 0, lag = 0;
  Vector<Pass> passes;
};

struct Entry {
  enum Kind : Whole {
    STRUCK,
    LIFTED,
    TURNED,
    LEFT,
    DIALLED,
    PASSED,
    REACHED,
    SHIFTED
  };
  Whole kind = REACHED;
  Whole seat = 0, number = 0, at = 0;
  Float value = 0.0f;
  String node;
};

void put(Take &take, const Entry &entry);

void sealed(Take &take);

namespace TAKE {

auto said(const Entry &entry) -> String;
auto read(const String &line) -> Entry;

auto headed(const Take &take) -> String;

auto rebuilt(JOURNAL::Document &document) -> Take;

}  // namespace TAKE

}  // namespace SOUND::CONTROL

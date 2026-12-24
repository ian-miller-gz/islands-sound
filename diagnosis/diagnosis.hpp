// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../graph.hpp"
#include "../score.hpp"
#include "../stock.hpp"

namespace SOUND::DIAGNOSIS {

struct Subject {
  Whole track = NONE, lane = NONE, placement = NONE;
  String node;
};

enum Repair : Whole {
  NOTHING,
  UNMUTE,
  UNSOLO,
  ENGAGE,
  ADMIT,
  LISTEN,
  CONNECT,
  RAISE,
  REPAIRS
};

enum Place : Whole {
  NOWHERE,
  CLIP,
  TRACK,
  DEVICE,
  AUTOMATION,
  SETTINGS,
  PLACES
};

struct Cause {
  STRING::Hot key = "";
  Vector<String> said;
  Whole repair = NOTHING, place = NOWHERE;
  Subject at;
  Wire wire;
  Whole channel = NONE;
  Flag heard = false, rolling = false;
};

void ask(const Subject &subject);

void ask();

auto running() -> Flag;

auto awaiting() -> Flag;

auto found() -> const Cause &;

auto about() -> String;

auto mend() -> Flag;

void tend();

void close();

}  // namespace SOUND::DIAGNOSIS

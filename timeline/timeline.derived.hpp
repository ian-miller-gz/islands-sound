// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../arrangement.hpp"
#include "../peaks.hpp"
#include "../stock.hpp"

namespace SOUND::TIMELINE {

struct Derived {
  const Take *take = nullptr;
  const PEAKS::Level *level = nullptr;
  Flag pending = false;
};

auto derived(Whole stock, const ARRANGEMENT::TRACK::LANE::Clip &clip)
  -> Derived;

auto derive(Whole stock, const ARRANGEMENT::TRACK::LANE::Clip &clip) -> Derived;

namespace DERIVE {

struct Deferred {
  Deferred();
  ~Deferred();
  Deferred(const Deferred &) = delete;
  auto operator=(const Deferred &) -> Deferred & = delete;
};

struct Waited {
  Waited();
  ~Waited();
  Waited(const Waited &) = delete;
  auto operator=(const Waited &) -> Waited & = delete;

 private:
  Whole depth = 0;
};

auto deferred() -> Flag;

void tend(Whole edits, Whole head);

void first(const Vector<ARRANGEMENT::TRACK::LANE::Clip> &clips);

auto pending() -> Whole;
auto made() -> Whole;

void close();

}  // namespace DERIVE

auto placed(
  const ARRANGEMENT::TRACK::LANE::Clip &clip, const Vector<Whole> &frames)
  -> Vector<Whole>;

}  // namespace SOUND::TIMELINE

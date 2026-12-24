// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>
#include <threads.hpp>

#include "cache.hpp"

namespace SOUND::CACHE {

using Path = std::filesystem::path;

struct Kept {
  Path path;
  Bits size = 0;
  std::filesystem::file_time_type used;
};

struct Counts {
  THREADS::Shared<Bits> used{0};
  THREADS::Shared<Whole> files{0}, read{0}, written{0};

  THREADS::Shared<Flag> refused{false};
};

auto counts() -> Counts &;

enum class Act { COUNT, WRITE, EMPTY };

struct Job {
  Act act = Act::COUNT;
  Key key = {};
  Samples lanes = {};
  String run = {};
};

void worked(const Job &job, const THREADS::Shared<Flag> &halted);

auto home() -> const Path &;

auto seated(const Key &key) -> Path;
auto part(const Key &key, const String &run) -> Path;

auto kept() -> Vector<Kept>;

void swept();

auto roomy(Bits need) -> Flag;

void emptied();

auto weight(const Samples &lanes) -> Bits;

auto written(
  const Key &key, const Samples &lanes, const String &run,
  const THREADS::Shared<Flag> &halted) -> Flag;

}  // namespace SOUND::CACHE

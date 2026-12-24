// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.sound.hpp"

namespace SOUND::JOURNAL {

enum Feed : Whole { DEVICE, MIX };
constexpr Whole FEEDS = 2;

constexpr Whole SOURCES = 64;

enum class Fault { NONE, FULL, BARRED };

struct Opening {
  String session;
  Whole at = 0, lead = 0;
  String head;
};

void stand();

void forget();

void open(const Opening &opening);

void post(const String &entry);

void close();

void strike(const Stroke &stroke);

auto closed(Sound &sound) -> Flag;

void settle(Flag kept);

void part();

void spend(const String &path);

void retire();

void spare();

auto secure(const String &path) -> Flag;

void shut();

auto waiting() -> Vector<String>;

auto read(const String &path, Document &into) -> Flag;

auto drop(const String &path) -> Flag;

namespace RUN {

auto named() -> const String &;

auto held(const String &run) -> Flag;

void shut();

}  // namespace RUN

namespace GET {

auto frames(Feed feed, Whole source = 0) -> Whole;

auto stood() -> Whole;
auto opened() -> Whole;

auto lost() -> Whole;

auto fault() -> Fault;

}  // namespace GET

}  // namespace SOUND::JOURNAL

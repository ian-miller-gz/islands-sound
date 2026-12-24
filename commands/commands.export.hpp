// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "commands.exports.form.hpp"
#include "commands.internal.hpp"

namespace SOUND::COMMANDS {

auto spanned() -> Span;

auto bounced(
  const Vector<MASTER::Source> &sources, Span span,
  Vector<Vector<Float>> &lanes) -> Flag;

namespace TAIL {

constexpr Whole ROOMS = 2;

auto bounded() -> Flag;

auto room(Whole index, Flag bounded) -> Whole;

auto rung(Vector<Vector<Float>> &lanes, Whole frames, Whole index, Flag bounded)
  -> Flag;

}  // namespace TAIL

namespace EXPORTS {

constexpr STRING::Hot BARE = "export.told.bare";
constexpr STRING::Hot UNMADE = "export.told.unmade";

struct Tally {
  Whole made = 0, clipped = 0, silent = 0, softened = 0;
  String refusals;
};

void refuse(Tally &tally, Whole track, STRING::Hot why);

auto resting() -> Whole;

struct Paper {
  String path, part;
  Form form;
  Flag last = false;
};

auto posed(Whole track, const String &path, const Form &form) -> Paper;

auto written(
  const Paper &paper, Vector<Vector<Float>> &lanes, Flag (*halted)() = nullptr)
  -> Export;

namespace PAPER {

void begin(const Paper &paper, Vector<Vector<Float>> lanes);
auto standing() -> Flag;

void cancel();

auto ended(Export &told, Flag wait = false) -> Flag;

}  // namespace PAPER

void add(Tally &tally, Whole track, const Export &told);

auto said(const Tally &tally, Flag cancelled) -> String;
auto said(Whole track, Whole made, Whole asked) -> String;

constexpr Whole CENT = 100;

}  // namespace EXPORTS

}  // namespace SOUND::COMMANDS

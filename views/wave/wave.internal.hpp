// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/ladder.hpp>
#include <island/gui/stroke.hpp>

#include "../../arrangement.hpp"
#include "../../peaks.hpp"
#include "../views.axis.hpp"
#include "../views.changes.hpp"
#include "wave.face.hpp"
#include "wave.held.hpp"
#include "wave.placed.hpp"

namespace SOUND::VIEWS::WAVE {

constexpr STRING::Hot NAME = "wave";
constexpr STRING::Hot RULER = "ruler";
constexpr STRING::Hot PLATE = "waveclip";
constexpr STRING::Hot PEAK = "wave";
constexpr STRING::Hot ZERO = "wavezero";
constexpr STRING::Hot SLIP = "slip";
constexpr STRING::Hot PANEL = "panel";
constexpr STRING::Hot LABEL = "label";
constexpr STRING::Hot GRIP = "wavefade";
constexpr STRING::Hot LINED = "waveline";
constexpr STRING::Hot HANDLE = "wavestretch";
constexpr STRING::Hot STRETCHED = "stretched";
constexpr STRING::Hot ONSET = "waveonset";

constexpr Float ORIGIN = 0.0f;
constexpr Float HALF = 0.5f;
constexpr Float HAIR = 1.0f;
constexpr Float COLUMN = 2.0f;

auto board() -> String;
auto strip() -> String;

auto axis() -> VIEWS::Axis;

auto scaled() -> Float;
auto tape() -> VIEWS::CHANGES::Tape;
auto window() -> Float;
auto deep() -> Float;
auto least() -> Float;

void clips();
void clips(SHELL::Session &session);
void peaks();
auto peak(const Clip &clip, Whole opens, Whole frames) -> PEAKS::Peak;
void ruler();
auto rung() -> Whole;
auto marks() -> Vector<GUI::SAC::LADDER::Mark>;
void hands();

auto grip(Whole row, Whole end) -> String;
auto gripped() -> GUI::Extent;
auto west(const Clip &clip, Whole end) -> Float;
auto shown(const Clip &clip) -> Flag;
void grips();
auto fade(const Vector<Clip> &seated, const GUI::SAC::STROKE::Gesture &gesture)
  -> Held;
void menu();
struct Asked {
  Whole row = NONE, end = NONE;
};

auto worded(Whole end) -> Vector<String>;
auto hinted(Whole end) -> Vector<String>;
auto shapes(const Asked &asked) -> Whole;
void shaped(const Asked &asked, Whole taken);
void lines();
auto onsets(const Clip &clip, Float sense) -> Vector<Whole>;
void onsets();
void onsets(SHELL::Session &session);

auto handle(Whole row) -> String;
auto handled() -> GUI::Extent;
auto stretch(
  const Vector<Clip> &seated, const GUI::SAC::STROKE::Gesture &gesture) -> Held;
void handles();
void say();
void shifts();
auto under(const Vector<Clip> &seated, Float at) -> Whole;
void choose(const GUI::SAC::STROKE::Gesture &gesture);
void keyed();

auto overview() -> Overview;

namespace SHED {

void clips();
void peaks();
void ruler();
void grips();
void lines();
void handles();
void reading();
void shifts();
void onsets();
void band();

}  // namespace SHED

}  // namespace SOUND::VIEWS::WAVE

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "piano.internal.hpp"

namespace SOUND::VIEWS::ROLL {

void loudness();
void loudness(SHELL::Session &session);

void loudness(Flag on);

namespace SHED {
void loudness();
}  // namespace SHED

namespace LOUDNESS {

constexpr STRING::Hot STRIP = "piano.loudness";
constexpr STRING::Hot STEMS = "piano.loudness.stem";
constexpr STRING::Hot HEADS = "piano.loudness.head";
constexpr STRING::Hot VALUE = "piano.loudness.value";
constexpr Float SOFTEST = 1.0f / FULL;
constexpr Float LOUDEST = 1.0f;
constexpr Float HEAD = 10.0f;
constexpr Float MARGIN = 3.0f;
constexpr Float HAIR = 1.0f;
constexpr Whole NOTCH = 4;
constexpr Whole FINE = 1;

struct Stem {
  Whole row = NONE, stock = NONE, index = NONE;
  Float across = 0.0f;
};

auto gathered() -> const Vector<Stem> &;

auto moved(GUI::Handle page) -> Flag;
void cleared();

void seat(GUI::Handle page, const Vector<Stem> &stems);

void inset(GUI::Handle page, Flag open);

void bare(GUI::Handle page);

auto stems() -> const Vector<Stem> &;

auto deep() -> Float;

auto tall(GUI::Handle page) -> Float;

void edge(GUI::Handle page, Flag open);

auto reach() -> Float;

auto height(const Stem &stem) -> Float;

auto boarded(GUI::Handle page, Float face) -> Float;

auto grasped(GUI::Handle page, const Vector<Stem> &stems, Float x, Float y)
  -> const Stem *;

void crown(GUI::Handle page, const Vector<Stem> &stems, Whole seats);

void stroke(GUI::Handle page, const Vector<Stem> &stems);

auto velocity(const Stem &stem) -> Float;

struct Touch {
  Whole stock = NONE, index = NONE;
  Float from = 0.0f, velocity = 0.0f;
};

struct Hold {
  Flag standing = false, relative = false;
  Whole row = NONE;
  Float x = 0.0f, y = 0.0f;
  Vector<Touch> touched;
};

auto clamped(Float velocity) -> Float;
auto scored(Whole stock, Whole index) -> Float;

auto touch(Hold &hold, Whole stock, Whole index) -> Touch &;
void touch(GUI::Handle page, Hold &hold, const Stem &stem);

void wrote(const Hold &hold);

void wheel(GUI::Handle page, const Vector<Stem> &stems);
void rested();

void toggle();

void door();

auto loud(Float velocity) -> Whole;

auto edited(GUI::Handle page) -> Vector<Whole>;
void edited(SHELL::Session &session);

void value(GUI::Handle page, const Vector<Stem> &stems);
void value(SHELL::Session &session);

void watch(GUI::Handle page);

namespace GET {
auto system() -> Whole;
auto opened() -> Flag;
auto grasp() -> Whole;
auto held() -> Flag;
auto wheeled() -> Whole;
auto turning() -> Whole;
}  // namespace GET

}  // namespace LOUDNESS

}  // namespace SOUND::VIEWS::ROLL

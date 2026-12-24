// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <deque>

#include "../views.hpp"
#include "../views.tools.hpp"
#include "lane.kept.hpp"
#include "lane.scope.hpp"

namespace SOUND::ARRANGEMENT {

struct Track;

}  // namespace SOUND::ARRANGEMENT

namespace SOUND::ARRANGEMENT::TRACK {

struct Lane;

}  // namespace SOUND::ARRANGEMENT::TRACK

namespace SOUND::VIEWS::LANE {

auto faced() -> const View *;

auto faced(Whole kind) -> const View *;

auto field() -> String;

auto field(Whole kind) -> String;

auto windowed() -> Float;

auto map() -> String;
auto slide() -> String;

constexpr Float RATIO = 0.1f;

void minimap();

void minimap(SHELL::Session &session);

void slider();

void fitted(GUI::Handle page, const String &id, const Overview &read);

void strolled(GUI::Handle page, const String &id);

void dashed(
  GUI::Handle page, const String &bed, const Overview &read, Float scale,
  Flag fresh);

auto stored() -> Mark &;

auto records() -> std::deque<Face> &;

auto owns(const Face &one, const SOUND::ARRANGEMENT::Track &track) -> Flag;

void migrate(const FIELDS::Map &face, Whole n, Face &one);

void keep(FIELDS::Map &face, Whole n, Face &one);

void restore(const FIELDS::Map &face, Whole n, Face &one);

void keep(FIELDS::Map &face, const String &stem, const Vector<Added> &added);

void restore(const FIELDS::Map &face, const String &stem, Vector<Added> &added);

void swap(Whole kind);

void record();

void forget();

auto held() -> Face *;

auto lane(const Face &one) -> const SOUND::ARRANGEMENT::TRACK::Lane *;

void bound();

void returned(GUI::Handle page, Face &one);

constexpr STRING::Hot DRESS = "scopeboard";

void dress(Flag scoped);

void dim();
void dim(const Clip &clip, const Overview &read, Float rail);

auto spanned(GUI::Handle page, const String &id, Float wide) -> Flag;

void scoped(SHELL::Session &session);

namespace REALS {

void keep(FIELDS::Map &face, Whole n, Face &one);

void restore(const FIELDS::Map &face, Whole n, Face &one);

}  // namespace REALS

namespace SHED {

void minimap();

}  // namespace SHED

}  // namespace SOUND::VIEWS::LANE

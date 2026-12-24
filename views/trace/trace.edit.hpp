// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../kind.hpp"
#include "trace.internal.hpp"

namespace SOUND::VIEWS::TRACE::EDIT {

constexpr STRING::Hot PANEL = "trace.edit";
constexpr STRING::Hot NAMED = "trace.edit.name";
constexpr STRING::Hot NOTE = "trace.edit.note";
constexpr STRING::Hot ADMITS = "trace.edit.admit.admits";
constexpr STRING::Hot SHUT = "trace.edit.admit.shut";

struct Sheet {
  Whole track = NONE, lane = NONE;
  String called;
  Flag admitting = false;
  Whole kind = KIND::AUDIO;
  Flag fresh = false;
  Force force;
  Whole channel = NONE;
  Map<String, Flag> wired;
};

auto sheet() -> Sheet &;

auto standing(GUI::Handle page) -> Flag;

auto held() -> const ARRANGEMENT::TRACK::Lane *;

auto admits() -> Flag;

void lowered(GUI::Handle page);

void accepted(GUI::Handle page);

auto worded(GUI::Handle page) -> Flag;

void forced(GUI::Handle page);

void laid(GUI::Handle page);

auto spoken(Whole channel) -> String;

auto channelling(GUI::Handle page) -> Flag;

void routed(GUI::Handle page);

void rewired();

auto forcing(GUI::Handle page) -> Flag;

}  // namespace SOUND::VIEWS::TRACE::EDIT

namespace SOUND::VIEWS::TRACE {

auto routing(GUI::Handle page) -> Flag;

}  // namespace SOUND::VIEWS::TRACE

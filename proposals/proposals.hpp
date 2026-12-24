// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::PROPOSALS {

constexpr STRING::Hot NODE = "node";
constexpr STRING::Hot TEXT = "text";
constexpr STRING::Hot STYLE = "style";
constexpr STRING::Hot CONSTANT = "constant";

struct Change {
  String what;
  String dress;
  String id;
  String key;
  String before;
  String after;
  String where;
  String when;
  auto matches(const Change &other) const -> Flag;
};

auto held() -> const Vector<Change> &;

auto found(const Change &change) -> const Change *;

void propose(const Change &change);

void settle();

auto undo() -> Flag;
auto redo() -> Flag;

void restore(Whole row);
void restore();

auto stamp() -> Whole;

void open();

auto path() -> String;

auto exported() -> String;

}  // namespace SOUND::PROPOSALS

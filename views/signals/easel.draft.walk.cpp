// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "easel.draft.hpp"

namespace {
using namespace SOUND;
namespace SIGNALS = SOUND::VIEWS::SIGNALS;
namespace DRAFT = SOUND::VIEWS::SIGNALS::DRAFT;

constexpr Float STILL = 3.0f;

struct Sample {
  Float frame = 0.0f, value = 0.0f;
};

Sample last;
Whole under = NONE;
Flag spanning = false;

auto sampled(const GUI::Position &at) -> Sample {
  return {std::fmax(0.0f, at.x) * Float(SIGNALS::GRAIN), SIGNALS::level(at.y)};
}

auto value(const Sample &from, const Sample &to, Float line) -> Float {
  const Float run = to.frame - from.frame;
  if (run == 0.0f) return to.value;
  const Float part = std::clamp((line - from.frame) / run, 0.0f, 1.0f);
  return from.value + (to.value - from.value) * part;
}

void crossed(const Sample &from, const Sample &to) {
  const Whole step = SIGNALS::division();
  const Float east = std::fmax(from.frame, to.frame);
  Whole line =
    VIEWS::WARP::ceiled(Whole(std::fmin(from.frame, to.frame)), step);
  while (Float(line) <= east) {
    DRAFT::Node *node = DRAFT::seated(line);
    if (node != nullptr) {
      node->kept = node->point.value = ::value(from, to, Float(line));
      node->off = 0.0f;
    }
    line = VIEWS::WARP::ceiled(line + 1, step);
  }
}

void followed(const Sample &to) {
  const Whole at = DRAFT::stepped(Whole(to.frame));
  DRAFT::Node *left =
    ::under == at || ::under == NONE ? nullptr : DRAFT::seated(::under);
  if (left != nullptr) left->point.value = left->kept;
  DRAFT::Node *node = DRAFT::seated(at);
  ::under = node == nullptr ? NONE : at;
  if (node == nullptr) return;
  const Float off =
    std::fabs(to.frame - Float(at)) / Float(SIGNALS::GRAIN) * SIGNALS::scaled();
  if (off <= node->off + ::STILL) node->kept = to.value;
  node->off = std::fmin(node->off, off);
  node->point.value = to.value;
}

void grounded(Whole at) {
  if (SIGNALS::aimed(at).stock != NONE) return;
  if (DRAFT::seated(DRAFT::stepped(at)) != nullptr) DRAFT::nodes().clear();
}

}  // namespace

void SOUND::VIEWS::SIGNALS::DRAFT::open(const GUI::Position &at) {
  ::under = NONE;
  ::spanning = false;
  ::last = ::sampled(at);
  ::grounded(Whole(::last.frame));
  ::followed(::last);
}

void SOUND::VIEWS::SIGNALS::DRAFT::walk(const GUI::Position &to) {
  const Sample next = ::sampled(to);
  if (next.frame != ::last.frame) ::crossed(::last, next);
  ::followed(next);
  ::last = next;
}

void SOUND::VIEWS::SIGNALS::DRAFT::span(
  const GUI::Position &from, const GUI::Position &to) {
  nodes().clear();
  open(from);
  ::followed(::sampled(to));
  ::spanning = true;
}

auto SOUND::VIEWS::SIGNALS::DRAFT::spans() -> Flag { return ::spanning; }

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../kind.hpp"
#include "../../timeline.hpp"
#include "../views.kinds.hpp"
#include "graph.seat.internal.hpp"

namespace {
using namespace SOUND;

constexpr Float ROOTED = 11.0f;
constexpr STRING::Hot FORM = "{} {}";
constexpr STRING::Hot ID = "{}.{}";
constexpr Whole FIRST = 1;

auto track(const String &root) -> const ARRANGEMENT::Track * {
  for (const ARRANGEMENT::Track &each : TIMELINE::held().tracks)
    if (each.root == root) return &each;
  return nullptr;
}

auto numbered(const String &name, Whole channel) -> String {
  return channel >= KIND::CHANNELS
           ? name
           : std::format(::FORM, name, channel + ::FIRST);
}

auto said(GUI::Handle page, const String &id, const String &name, Whole channel)
  -> String {
  if (channel >= KIND::CHANNELS) return name;
  const String number = std::to_string(channel + ::FIRST);
  const String whole = ::numbered(name, channel);
  if (VIEWS::LETTERS::fits(page, id.c_str(), whole)) return whole;
  const Float letter = GUI::GET::size(page, id.c_str());
  const Float tail = Float(UNICODE::columns(std::format(::FORM, "", number))) *
                     VIEWS::LETTERS::ADVANCE * letter;
  const Float room = VIEWS::LETTERS::run(page, id.c_str()) - tail;
  return std::format(
    ::FORM, VIEWS::LETTERS::cropped(name, room, letter), number);
}

}  // namespace

void SOUND::VIEWS::WIRED::laned(Whole index, const String &box) {
  const Node &node = GRAPH::held().nodes[index];
  const ARRANGEMENT::Track *track = ::track(node.name);
  if (node.seat != Node::ROOT || track == nullptr) return;
  const GUI::Handle page = VIEWS::document();
  const Whole outs = std::min(node.outs.size(), track->lanes.size());
  Vector<String> names, wholes;
  for (Whole out = 0; out < outs; ++out) {
    const ARRANGEMENT::TRACK::Lane &lane = track->lanes[out];
    names.push_back(
      VIEWS::KINDS::called(
        lane.name.empty() ? node.outs[out].name : lane.name, lane.kind));
    wholes.push_back(::numbered(names.back(), lane.channel));
  }
  ranged(node, box, wholes, ::ROOTED);
  for (Whole out = 0; out < outs; ++out) {
    const String id = std::format(::ID, socket(box, OUT, out), SEAT::LABELLED);
    GUI::set(page, id.c_str(), GUI::Size{::ROOTED});
    const Whole channel = track->lanes[out].channel;
    LETTERS::fit(page, id.c_str(), ::said(page, id, names[out], channel));
  }
}

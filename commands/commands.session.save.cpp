// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../journal.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../views.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot SAVED = "told.session.saved";
constexpr STRING::Hot LONG = "told.session.saved.long";
constexpr STRING::Hot FULL = "told.session.saved.full";
constexpr STRING::Hot BARRED = "told.session.saved.barred";
constexpr STRING::Hot MISSED = "told.session.saved.missing";
constexpr STRING::Hot FAILED = "told.session.unsaved";
constexpr STRING::Hot UNCOPIED = "told.session.uncopied";

auto why(INVENTORY::Refusal refusal) -> STRING::Hot {
  if (refusal == INVENTORY::Refusal::LONG) return ::LONG;
  return refusal == INVENTORY::Refusal::FULL ? ::FULL : ::BARRED;
}

auto missed(const Vector<String> &files, const String &name)
  -> COMMANDS::Answer {
  String line = std::format("saved {}", name);
  for (const String &file : files) line += "\ntake missing: " + file;
  return {line, TEXT::fill(::MISSED, name, files.size())};
}

auto barred(const String &file, const String &name) -> COMMANDS::Answer {
  const String leaf = std::filesystem::path(file).filename().string();
  return {
    "save refused: take not copied: " + file,
    TEXT::fill(::UNCOPIED, name, leaf), false};
}

auto told(const INVENTORY::Housed &housed) -> COMMANDS::Answer {
  const String &name = SESSION::held().name;
  const String line = std::format("saved {}", name);
  if (housed.lost == 0 && !housed.missed.empty())
    return ::missed(housed.missed, name);
  if (housed.lost == 0) return {line, TEXT::fill(::SAVED, name)};
  return {
    line + std::format("\ntake refused: {} not written", housed.lost),
    TEXT::fill(::why(housed.why), name, housed.lost), false};
}

auto stored(const String &name) -> Flag {
  return SESSION::save(
    name, TRANSPORT::held(), TIMELINE::held(), INVENTORY::held(), GRAPH::held(),
    CONTROL::held(), HISTORY::held());
}

void forgotten(const String &before, const String &name) {
  if (before != name) SESSION::part(name);
  SESSION::forget(before);
  SESSION::forget(name);
}

}  // namespace

auto SOUND::COMMANDS::save(const String &name) -> Answer {
  const Answer fit = COMMANDS::unfit(name);
  if (!fit.done)
    return {std::format("save refused: {}", fit.line), fit.notice, false};
  owed();
  const String before = SESSION::held().name;
  const INVENTORY::Housed housed = INVENTORY::house(name, name != before);
  if (!housed.barred.empty()) return ::barred(housed.barred, name);
  const Vector<String> gone =
    name == before ? SESSION::takes(name) : housed.left;
  if (!::stored(name))
    return {
      "save refused: store write failed", TEXT::fill(::FAILED, name), false};
  SESSION::keep(SESSION::held().name, VIEWS::kept());
  ::forgotten(before, name);
  if (before.empty() || name == before) shed(unnamed(gone));
  settled(housed.lost != 0);
  if (housed.lost == 0) JOURNAL::retire();
  OWED::put();
  return ::told(housed);
}

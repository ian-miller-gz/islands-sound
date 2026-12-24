// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <format>
#include <fstream>

#include "../commands.hpp"
#include "../control.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "commands.song.leaving.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::COMMANDS;

constexpr STRING::Hot HOME = "exports", UNNAMED = "unnamed", SUFFIX = ".mid";
constexpr STRING::Hot EXPORTED = "told.song.exported",
                      WHOLE = "told.song.whole";
constexpr STRING::Hot UNWRITTEN = "file not written";

auto refused(STRING::Hot why) -> Answer {
  return {std::format("export refused: {}", why), why, false};
}

auto located(const String &path) -> String {
  const String name = SESSION::held().name;
  if (path.empty())
    return std::format(
      "{}/{}{}", ::HOME, name.empty() ? String(::UNNAMED) : name, ::SUFFIX);
  return SONG::named(path) ? path : path + ::SUFFIX;
}

auto stored(const String &path, const Vector<Byte> &bytes) -> Flag {
  std::error_code error;
  std::filesystem::create_directories(
    std::filesystem::path(path).parent_path(), error);
  std::ofstream out(path, std::ios::binary);
  out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
  out.close();
  return out.good();
}

auto rooted() -> Vector<String> {
  Vector<String> roots;
  for (const ARRANGEMENT::Track &track : TIMELINE::held().tracks)
    if (!track.root.empty()) roots.push_back(track.root);
  return roots;
}

auto parted() -> Vector<SONG::Leaving> {
  const Vector<String> roots = ::rooted();
  const Inventory &pool = INVENTORY::held();
  const Whole ends = TIMELINE::ended();
  Vector<SONG::Leaving> parts = SONG::leaving(
    TIMELINE::roll(pool, 0, ends, TRANSPORT::held().tempos, roots));
  SONG::governed(parts, TIMELINE::send(pool, 0, ends, CONTROL::GRAIN, roots));
  for (SONG::Leaving &leaving : parts) SONG::rested(leaving);
  SONG::channelled(parts);
  return parts;
}

void left(SHELL::Session &session) {
  session.print(
    SONG::exported(
      session.arguments.size() > 1 ? session.arguments[1] : String())
      .line);
}

[[maybe_unused]] const Flag offered =
  COMMANDS::offer({{"midi", "", ::left}});

}  // namespace

auto SOUND::COMMANDS::SONG::exported(const String &path) -> Answer {
  const Setting &setting = TRANSPORT::held();
  MIDIFILE::File file;
  file.name = SESSION::held().name;
  file.tempos = setting.tempos;
  file.metres = setting.metres;
  file.keys = setting.keys;
  file.tags = setting.tags;
  file.length = TRANSPORT::pulsed(TIMELINE::ended());
  Flag hushed = false;
  for (Leaving &leaving : ::parted()) {
    hushed |= leaving.muted;
    file.parts.push_back(std::move(leaving.part));
  }
  if (file.parts.empty()) return ::refused(MIDIFILE::REFUSAL::EMPTY);
  const String where = ::located(path);
  if (!::stored(where, MIDIFILE::write(file))) return ::refused(::UNWRITTEN);
  return {
    std::format("exported {} tracks {}", where, file.parts.size()),
    TEXT::fill(
      hushed ? ::WHOLE : ::EXPORTED,
      std::filesystem::path(where).filename().string())};
}

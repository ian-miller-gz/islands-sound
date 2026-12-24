// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>

#include "../inventory.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "../commands.hpp"
#include "commands.session.hpp"

namespace {
using namespace SOUND;
using COMMANDS::Answer;

constexpr Whole LONGEST = 64;
constexpr STRING::Hot EMPTY = "told.name.empty";
constexpr STRING::Hot OUTER = "told.name.outer";
constexpr STRING::Hot LONG = "told.name.long";
constexpr STRING::Hot BROKEN = "told.name.broken";
constexpr STRING::Hot TAKEN = "told.name.taken";
constexpr STRING::Hot GONE = "told.session.gone";
constexpr STRING::Hot STANDING = "told.session.standing";
constexpr STRING::Hot UNWRITTEN = "told.session.unwritten";
constexpr STRING::Hot DELETED = "told.session.deleted";
constexpr STRING::Hot RENAMED = "told.session.renamed";

auto named() -> Vector<String> {
  Vector<String> paths = SESSION::recoverable();
  for (const String &name : SESSION::names()) {
    const Vector<String> more = SESSION::takes(name);
    paths.insert(paths.end(), more.begin(), more.end());
  }
  return paths;
}

auto refused(STRING::Hot act, STRING::Hot why, const String &notice) -> Answer {
  return {std::format("{} refused: {}", act, why), notice, false};
}

}  // namespace

auto SOUND::COMMANDS::unfit(const String &name) -> Answer {
  if (name.find_first_not_of(' ') == String::npos)
    return {"name needed", TEXT::get(::EMPTY), false};
  if (name.front() == ' ' || name.back() == ' ')
    return {"outer spaces refused", TEXT::get(::OUTER), false};
  if (name.size() > ::LONGEST)
    return {"name too long", TEXT::get(::LONG), false};
  for (const char letter : name)
    if (static_cast<unsigned char>(letter) < ' ')
      return {"one line only", TEXT::get(::BROKEN), false};
  return {};
}

void SOUND::COMMANDS::shed(Vector<String> paths) {
  std::erase_if(
    paths, [](const String &path) { return !INVENTORY::owned(path); });
  if (paths.empty()) return;
  const Vector<String> kept = ::named();
  std::erase_if(paths, [&kept](const String &path) {
    return std::ranges::contains(kept, path);
  });
  std::error_code slip;
  for (const String &path : paths) std::filesystem::remove(path, slip);
}

auto SOUND::COMMANDS::erase(const String &name) -> Answer {
  if (!SESSION::exists(name))
    return ::refused("drop", "no such session", TEXT::fill(::GONE, name));
  if (SESSION::held().name == name)
    return ::refused("drop", "session open", TEXT::fill(::STANDING, name));
  const Vector<String> own = unnamed(SESSION::takes(name));
  if (!SESSION::erase(name))
    return ::refused(
      "drop", "store write failed", TEXT::fill(::UNWRITTEN, name));
  shed(own);
  return {std::format("dropped {}", name), TEXT::fill(::DELETED, name)};
}

auto SOUND::COMMANDS::rename(const String &from, const String &to) -> Answer {
  const Answer unfit = COMMANDS::unfit(to);
  if (!unfit.done) return ::refused("rename", unfit.line.c_str(), unfit.notice);
  if (!SESSION::exists(from))
    return ::refused("rename", "no such session", TEXT::fill(::GONE, from));
  if (SESSION::exists(to))
    return ::refused("rename", "name taken", TEXT::fill(::TAKEN, to));
  if (!SESSION::rename(from, to))
    return ::refused(
      "rename", "store write failed", TEXT::fill(::UNWRITTEN, from));
  return {
    std::format("renamed {} as {}", from, to), TEXT::fill(::RENAMED, from, to)};
}

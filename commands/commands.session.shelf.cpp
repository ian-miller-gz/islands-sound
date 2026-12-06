// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>

#include "../inventory.hpp"
#include "../session.hpp"
#include "../commands.hpp"
#include "commands.internal.hpp"
#include "commands.offer.hpp"

namespace {
using namespace SOUND;

constexpr Whole LONGEST = 64;
constexpr STRING::Hot DROP = "drop";
constexpr STRING::Hot RENAME = "rename";
constexpr STRING::Hot AS = " as ";

auto rest(const SHELL::Session &session, Whole from) -> String {
  String name;
  for (Whole at = from; at < session.arguments.size(); ++at)
    name += (name.empty() ? "" : " ") + session.arguments[at];
  return name;
}

auto elsewhere(const String &but) -> Vector<String> {
  Vector<String> paths;
  for (const String &name : SESSION::names()) {
    if (name == but) continue;
    const Vector<String> more = SESSION::takes(name);
    paths.insert(paths.end(), more.begin(), more.end());
  }
  for (const Stock &stock : INVENTORY::held().stocks)
    paths.push_back(stock.take.path);
  return paths;
}

void shelved(SHELL::Session &session) {
  const Whole count = session.arguments.size();
  if (count > 2 && session.arguments[1] == ::DROP)
    return session.print(COMMANDS::erase(::rest(session, 2)));
  const String asked = ::rest(session, 2);
  const Whole cut = asked.rfind(::AS);
  if (count > 4 && session.arguments[1] == ::RENAME && cut != String::npos)
    return session.print(COMMANDS::rename(
      asked.substr(0, cut), asked.substr(cut + String(::AS).size())));
  COMMANDS::saved(session);
}

[[maybe_unused]] const Flag offered = COMMANDS::offer(
  {{"sessions", "", ::shelved},
   {"unsaved", "", COMMANDS::unsaved}});

}  // namespace

auto SOUND::COMMANDS::unfit(const String &name) -> STRING::Hot {
  if (name.find_first_not_of(' ') == String::npos) return "name needed";
  if (name.front() == ' ' || name.back() == ' ')
    return "outer spaces refused";
  if (name.size() > ::LONGEST) return "name too long";
  for (const char letter : name)
    if (static_cast<unsigned char>(letter) < ' ')
      return "one line only";
  return "";
}

void SOUND::COMMANDS::shed(const Vector<String> &paths) {
  std::error_code slip;
  for (const String &path : paths)
    if (INVENTORY::owned(path)) std::filesystem::remove(path, slip);
}

auto SOUND::COMMANDS::erase(const String &name) -> String {
  if (!SESSION::exists(name)) return "drop refused: no such session";
  if (SESSION::held().name == name) return "drop refused: session open";
  Vector<String> own = SESSION::takes(name);
  const Vector<String> kept = ::elsewhere(name);
  std::erase_if(own, [&kept](const String &path) {
    return std::find(kept.begin(), kept.end(), path) != kept.end();
  });
  if (!SESSION::erase(name)) return "drop refused: store write failed";
  shed(own);
  return std::format("dropped {}", name);
}

auto SOUND::COMMANDS::rename(const String &from, const String &to) -> String {
  const STRING::Hot unfit = COMMANDS::unfit(to);
  if (unfit[0] != '\0') return std::format("rename refused: {}", unfit);
  if (!SESSION::exists(from)) return "rename refused: no such session";
  if (SESSION::exists(to)) return "rename refused: name taken";
  if (!SESSION::rename(from, to)) return "rename refused: store write failed";
  return std::format("renamed {} as {}", from, to);
}

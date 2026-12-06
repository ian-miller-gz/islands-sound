// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "session.doors.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KEY = "favourites";
constexpr STRING::Hot FIELD = "plugins";
constexpr char APART = '\n';

Vector<String> kept;
Flag read = false;

auto split(const String &joined) -> Vector<String> {
  Vector<String> names;
  for (Whole from = 0; from < joined.size();) {
    const Whole at = std::min(joined.find(::APART, from), joined.size());
    if (at > from) names.push_back(joined.substr(from, at - from));
    from = at + 1;
  }
  return names;
}

auto held() -> Vector<String> & {
  if (::read) return ::kept;
  ::read = true;
  FIELDS::Map row;
  if (!SESSION::settled(::KEY, row)) return ::kept;
  const auto at = row.find(::FIELD);
  if (at == row.end()) return ::kept;
  if (const String *joined = std::get_if<String>(&at->second))
    ::kept = ::split(*joined);
  return ::kept;
}

void written() {
  String joined;
  for (const String &name : ::kept)
    joined += (joined.empty() ? String() : String(1, ::APART)) + name;
  SESSION::settle(::KEY, FIELDS::Map{{::FIELD, FIELDS::Value{joined}}});
}

}  // namespace

auto SOUND::SESSION::favourites() -> const Vector<String> & { return ::held(); }

auto SOUND::SESSION::favour(const String &plugin, Flag on) -> Flag {
  Vector<String> &names = ::held();
  const auto at = std::ranges::find(names, plugin);
  if (plugin.empty() || on == (at != names.end())) return false;
  if (on)
    names.push_back(plugin);
  else
    names.erase(at);
  ::written();
  return true;
}

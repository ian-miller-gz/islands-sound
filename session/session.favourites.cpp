// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "session.doors.hpp"
#include "session.lists.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot KEY = "favourites";
constexpr STRING::Hot FIELD = "plugins";
constexpr char APART = '\n';

Vector<String> kept;
Flag known = false;

auto held() -> Vector<String> & {
  if (!std::exchange(::known, true))
    ::kept = SESSION::LISTS::kept(::KEY, ::FIELD, ::APART);
  return ::kept;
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
  LISTS::keep(::KEY, ::FIELD, names, ::APART);
  return true;
}

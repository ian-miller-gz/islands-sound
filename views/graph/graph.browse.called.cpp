// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "graph.browse.called.hpp"
#include "graph.browse.favourites.hpp"
#include "graph.browse.starters.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::VIEWS::WIRED::BROWSE;
namespace WIRED = SOUND::VIEWS::WIRED;

constexpr STRING::Hot FOLDER = "graph.browse.folder";
constexpr STRING::Hot GAP = " ";
constexpr Char SPACE = ' ', DASH = '-';
constexpr STRING::Hot OWNED[] = {PLUGIN::NATIVE, PLUGIN::VST3,   FAVOURITES,
                                 FILES,          STARTERS,       WIRED::BUSES,
                                 WIRED::TRACKS,  WIRED::SOURCES, WIRED::SINKS,
                                 WIRED::NOTED,   WIRED::INPUTS};

auto filed(const String &name) -> Flag {
  const String within(WITHIN), sought = within + name + within;
  return std::ranges::any_of(FILED, [&](const Filing &one) {
    return (within + one.path + within).find(sought) != String::npos;
  });
}

auto owned(const String &name) -> Flag {
  return std::ranges::contains(::OWNED, name) ||
         std::ranges::contains(SHELVES, name) || ::filed(name);
}

auto folder(const String &name) -> String {
  if (!::owned(name)) return name;
  String key = std::format("{}.{}", ::FOLDER, name);
  std::ranges::replace(key, ::SPACE, ::DASH);
  return TEXT::get(key);
}

}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::called(const String &path) -> String {
  const String within(WITHIN);
  String said;
  Whole from = 0;
  for (Whole at = path.find(within); at != String::npos;
       from = at + within.size(), at = path.find(within, from))
    said += ::folder(path.substr(from, at - from)) + within;
  return said + ::folder(path.substr(from));
}

auto SOUND::VIEWS::WIRED::BROWSE::voiced(const Vector<Whole> &kinds) -> String {
  String said;
  for (const Whole kind : kinds)
    said +=
      (said.empty() ? String() : String(::GAP)) + TEXT::get(KIND::shown(kind));
  return said.empty() ? String(NOTHING) : said;
}

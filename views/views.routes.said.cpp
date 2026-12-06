// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "views.letters.hpp"
#include "views.routes.hpp"

namespace {
using namespace SOUND;
using Named = auto (*)(const Vector<String> &) -> String;
using Step = auto (*)(const VIEWS::Route &) -> String;

constexpr STRING::Hot HEARD = ": ";
constexpr STRING::Hot TO = "→ ";
constexpr STRING::Hot APART = " ";
constexpr STRING::Hot LISTED = ", ";
constexpr STRING::Hot MORE = "{} +{}";
constexpr Whole ONE = 1;

auto listed(const Vector<String> &names) -> String {
  String run;
  for (const String &name : names)
    run += (run.empty() ? String() : String(::LISTED)) + name;
  return run;
}

auto first(const Vector<String> &names) -> String {
  if (names.size() <= ::ONE) return ::listed(names);
  return std::format(::MORE, names.front(), names.size() - ::ONE);
}

auto counted(const Vector<String> &names) -> String {
  return std::to_string(names.size());
}

auto joined(const String &west, const String &east) -> String {
  if (west.empty() || east.empty()) return west + east;
  return west + ::APART + east;
}

auto told(const VIEWS::Route &route, Named part) -> String {
  String heard = route.channel;
  if (!route.holders.empty()) heard += ::HEARD + part(route.holders);
  const String wired =
    route.wires.empty() ? String() : ::TO + part(route.wires);
  return ::joined(heard, wired);
}

auto whole(const VIEWS::Route &route) -> String { return told(route, listed); }

auto leading(const VIEWS::Route &route) -> String { return told(route, first); }

auto numbered(const VIEWS::Route &route) -> String {
  return told(route, counted);
}

auto alone(const VIEWS::Route &route) -> String {
  if (!route.channel.empty() || route.wires.empty()) return route.channel;
  return ::TO + ::counted(route.wires);
}

constexpr Step LADDER[] = {whole, leading, numbered, alone};

}  // namespace

auto SOUND::VIEWS::said(const Route &route) -> String { return ::whole(route); }

auto SOUND::VIEWS::said(const Route &route, GUI::Handle page, STRING::Hot id)
  -> String {
  String text;
  for (const ::Step step : ::LADDER) {
    text = step(route);
    if (LETTERS::fits(page, id, text)) break;
  }
  return text;
}

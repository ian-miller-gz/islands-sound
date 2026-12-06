// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>
#include <format>

#include "../history.hpp"
#include "../transport.hpp"
#include "views.changes.hpp"

namespace {
using namespace SOUND;

constexpr char SLASH = '/';
constexpr STRING::Hot KIND = "metre";
constexpr STRING::Hot FORM = "beats over a note, as 6/8";

auto read(const String &run, Whole &value) -> Flag {
  const char *end = run.data() + run.size();
  const auto [last, fault] = std::from_chars(run.data(), end, value);
  return fault == std::errc() && last == end && value > 0;
}

auto split(const String &run, Metre &row) -> Flag {
  const auto slash = run.find(::SLASH);
  return slash != String::npos && ::read(run.substr(0, slash), row.numerator) &&
         ::read(run.substr(slash + 1), row.denominator);
}

}  // namespace

auto SOUND::VIEWS::CHANGES::worded(const Metre &row) -> String {
  return std::format("{}{}{}", row.numerator, ::SLASH, row.denominator);
}

void SOUND::VIEWS::CHANGES::dressed(
  GUI::Handle, const String &, const Metre &) {}

auto SOUND::VIEWS::CHANGES::taken(
  GUI::Handle page, const String &id, const Metre &row) -> Flag {
  if (!GUI::GET::committed(page, id.c_str())) return false;
  Metre typed = row;
  const String run = GUI::GET::text(page, id.c_str());
  if (::split(run, typed))
    COMMANDS::metred(row.at, typed.numerator, typed.denominator);
  else
    unread(::KIND, run, ::FORM);
  GUI::edit(page, "");
  return true;
}

auto SOUND::VIEWS::CHANGES::metred(Whole from, Whole to) -> Flag {
  if (stands(TRANSPORT::held().metres, to)) return refused(::KIND);
  const Metre held = TRANSPORT::metred(from);
  HISTORY::begin();
  const Flag carried = COMMANDS::metred(to, held.numerator, held.denominator) &&
                       COMMANDS::metred(from);
  filed(std::format("{} {}", ::KIND, worded(held)), from, to);
  HISTORY::end();
  return carried;
}

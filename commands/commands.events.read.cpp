// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdlib>
#include <sstream>

#include "commands.events.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot TRUTHS[] = {"true", "false", "on", "off"};
constexpr STRING::Hot UNREAD = "unread";

auto tokens(const String &text) -> Vector<String> {
  std::istringstream said(text);
  Vector<String> parts;
  for (String part; said >> part;) parts.push_back(part);
  return parts;
}

auto numeric(const Vector<String> &parts) -> Flag {
  if (parts.size() != 1) return false;
  char *end = nullptr;
  std::strtod(parts[0].c_str(), &end);
  return end != parts[0].c_str() && *end == '\0';
}

auto truthful(const Vector<String> &parts) -> Flag {
  return parts.size() == 1 &&
         std::ranges::find(::TRUTHS, parts[0]) != std::end(::TRUTHS);
}

auto listed(const Vector<String> &parts) -> Flag {
  for (STRING::Hot act : COMMANDS::ACTS) {
    const Vector<String> row = ::tokens(act);
    if (
      parts.size() >= row.size() &&
      std::equal(row.begin(), row.end(), parts.begin()))
      return true;
  }
  return false;
}

auto unnamed(const Vector<String> &parts) -> Flag {
  return parts.size() == 1 && !COMMANDS::known(parts[0]);
}

struct Rule {
  Whole kind;
  Flag (*meets)(const Vector<String> &parts);
};

const Rule RULES[] = {
  {EVENT::NUMBER, ::numeric},
  {EVENT::TRUTH, ::truthful},
  {EVENT::ACT, ::listed},
  {EVENT::SYMBOL, ::unnamed}};

}  // namespace

auto SOUND::COMMANDS::read(const String &text) -> Whole {
  const Vector<String> parts = ::tokens(text);
  for (const Rule &rule : ::RULES)
    if (rule.meets(parts)) return rule.kind;
  return NONE;
}

auto SOUND::COMMANDS::known(const String &token) -> Flag {
  return std::ranges::any_of(table(), [&token](const SHELL::Command &command) {
    return token == command.name;
  });
}

auto SOUND::COMMANDS::unread(const String &text) -> String {
  const Vector<String> parts = ::tokens(text);
  return !parts.empty() && known(parts[0]) ? parts[0] : String(::UNREAD);
}

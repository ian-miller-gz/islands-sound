// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <sstream>

#include "session.store.internal.hpp"

using namespace SOUND;

namespace {

constexpr STRING::Hot VALUE = "v";
constexpr STRING::Hot OVERRIDE = "o";
constexpr STRING::Hot KEPT = "kv";
constexpr STRING::Hot OVERKEPT = "ko";
constexpr STRING::Hot PLACED = "kp";

}  // namespace

auto SOUND::SESSION::written(const Vector<Value> &values) -> String {
  String text;
  for (const Value &value : values)
    text += std::format(
      "{} {} {} {}\n", value.overridden ? ::OVERRIDE : ::VALUE,
      value.address.parameter, value.value, value.address.node);
  return text;
}

void SOUND::SESSION::taken(
  const String &text, Vector<Value> &values, Vector<Husk> &husks) {
  std::istringstream lines(text);
  Whole at = 0;
  for (String held; std::getline(lines, held); ++at) {
    std::istringstream line(held);
    String tag;
    line >> tag;
    if (tag != ::VALUE && tag != ::OVERRIDE) {
      husked(held, at, husks);
      continue;
    }
    Value value = {.overridden = tag == ::OVERRIDE};
    line >> value.address.parameter >> value.value;
    value.address.node = rest(line);
    if (!value.address.node.empty()) values.push_back(value);
  }
}

auto SOUND::SESSION::kept(const Edit &edit) -> String {
  String text;
  for (const Value &value : edit.kept.values)
    text += std::format(
      "{} {} {} {}\n", value.overridden ? ::OVERKEPT : ::KEPT,
      value.address.parameter, value.value, value.address.node);
  for (const Placed &one : edit.kept.places)
    text += std::format("{} {} {}\n", ::PLACED, one.place, one.node);
  return text;
}

auto SOUND::SESSION::kept(
  const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (tag == ::PLACED) {
    Placed one;
    line >> one.place;
    one.node = rest(line);
    if (!one.node.empty()) edit.kept.places.push_back(one);
    return true;
  }
  if (tag != ::KEPT && tag != ::OVERKEPT) return false;
  Value value = {.overridden = tag == ::OVERKEPT};
  line >> value.address.parameter >> value.value;
  value.address.node = rest(line);
  if (!value.address.node.empty()) edit.kept.values.push_back(value);
  return true;
}

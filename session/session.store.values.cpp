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
constexpr STRING::Hot STRUNG = "kw";
constexpr STRING::Hot LOOSE = "kl";
constexpr STRING::Hot ONTO = "kt";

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
  for (const Strung &one : edit.strung)
    text += std::format(
      "{} {} {} {} {}\n{} {}\n", one.loose ? ::LOOSE : ::STRUNG, one.place,
      one.wire.out, one.wire.in, one.wire.from, ::ONTO, one.wire.to);
  return text;
}

auto SOUND::SESSION::strung(
  const String &tag, std::istringstream &line, Edit &edit) -> Flag {
  if (tag == ::STRUNG || tag == ::LOOSE) {
    Strung one = {.loose = tag == ::LOOSE};
    line >> one.place >> one.wire.out >> one.wire.in;
    one.wire.from = rest(line);
    edit.strung.push_back(one);
    return true;
  }
  if (tag != ::ONTO || edit.strung.empty()) return false;
  edit.strung.back().wire.to = rest(line);
  return true;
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

// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.kept.hpp"
#include "lane.internal.hpp"

namespace {
using namespace SOUND;
namespace LANE = SOUND::VIEWS::LANE;
namespace KEPT = SOUND::VIEWS::KEPT;

constexpr STRING::Hot FACES = "lane.faces";
constexpr STRING::Hot MAPPED = "mapped";
constexpr STRING::Hot ADDED = "added";

template <typename Type>
struct Row {
  STRING::Hot leaf = "";
  Type &(*field)(LANE::Face &) = nullptr;
};

constexpr Row<String> WORDS[] = {
  {"track", [](LANE::Face &one) -> String & { return one.track; }},
  {"lane", [](LANE::Face &one) -> String & { return one.lane; }},
  {"root", [](LANE::Face &one) -> String & { return one.root; }}};

constexpr Row<Whole> COUNTS[] = {
  {"number", [](LANE::Face &one) -> Whole & { return one.number; }},
  {"notation", [](LANE::Face &one) -> Whole & { return one.notation; }},
  {"presentation", [](LANE::Face &one) -> Whole & { return one.presentation; }},
  {"clip", [](LANE::Face &one) -> Whole & { return one.clip; }},
  {"onsets", [](LANE::Face &one) -> Whole & { return one.onsets; }},
  {"notes", [](LANE::Face &one) -> Whole & { return one.notes; }},
  {"loudness", [](LANE::Face &one) -> Whole & { return one.loudness; }},
  {"level", [](LANE::Face &one) -> Whole & { return one.level; }},
  {"spectrum", [](LANE::Face &one) -> Whole & { return one.spectrum; }},
  {"size", [](LANE::Face &one) -> Whole & { return one.size; }},
  {"scale", [](LANE::Face &one) -> Whole & { return one.scale; }},
  {"map", [](LANE::Face &one) -> Whole & { return one.map; }}};

auto read(const FIELDS::Map &face, const String &key, String &value) -> Flag {
  return KEPT::text(face, key, value);
}

template <typename Type>
auto read(const FIELDS::Map &face, const String &key, Type &value) -> Flag {
  return KEPT::number(face, key, value);
}

template <typename Type, Whole Size>
void write(
  FIELDS::Map &face, Whole n, LANE::Face &one, const Row<Type> (&rows)[Size]) {
  for (const Row<Type> &row : rows)
    face[KEPT::join(::FACES, n, row.leaf)] = row.field(one);
}

template <typename Type, Whole Size>
void read(
  const FIELDS::Map &face, Whole n, LANE::Face &one,
  const Row<Type> (&rows)[Size]) {
  for (const Row<Type> &row : rows)
    ::read(face, KEPT::join(::FACES, n, row.leaf), row.field(one));
}

}  // namespace

void SOUND::VIEWS::LANE::keep(FIELDS::Map &face, Whole n, Face &one) {
  ::write(face, n, one, ::WORDS);
  REALS::keep(face, n, one);
  ::write(face, n, one, ::COUNTS);
  const String mapped = KEPT::join(::FACES, n, ::MAPPED);
  face[mapped] = one.mapped.size();
  for (Whole m = 0; m < one.mapped.size(); ++m)
    face[KEPT::join(mapped, m)] = one.mapped[m];
  keep(face, KEPT::join(::FACES, n, ::ADDED), one.added);
}

void SOUND::VIEWS::LANE::restore(const FIELDS::Map &face, Whole n, Face &one) {
  ::read(face, n, one, ::WORDS);
  REALS::restore(face, n, one);
  ::read(face, n, one, ::COUNTS);
  const String mapped = KEPT::join(::FACES, n, ::MAPPED);
  Whole count = 0;
  KEPT::number(face, mapped, count);
  for (Whole m = 0; m < count; ++m) {
    String name;
    if (KEPT::text(face, KEPT::join(mapped, m), name))
      one.mapped.push_back(name);
  }
  restore(face, KEPT::join(::FACES, n, ::ADDED), one.added);
}

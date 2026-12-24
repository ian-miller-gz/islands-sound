// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "midifile.internal.hpp"

namespace SOUND::MIDIFILE {

struct Written {
  enum Rank : Whole { TITLE, RELEASED, GOVERNED, STRUCK };
  Whole at = 0;
  Whole rank = TITLE;
  Vector<Byte> bytes;
};

auto before(const Written &one, const Written &other) -> Flag;

void varied(Vector<Byte> &bytes, Whole value);

auto meta(Whole kind, const Vector<Byte> &body) -> Vector<Byte>;
auto text(Whole kind, const String &body) -> Vector<Byte>;

auto mapped(const File &file) -> Vector<Written>;

auto played(const Part &part) -> Vector<Written>;

}  // namespace SOUND::MIDIFILE

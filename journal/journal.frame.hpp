// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::JOURNAL {

namespace FRAME {

enum Kind : Whole { HEAD = 1, ENTRY, HEARD, MIXED, STRUCK };

struct Header {
  Whole kind = 0, size = 0, sum = 0;
};

auto summed(const Byte *from, Whole size) -> Whole;

void put(Vector<Byte> &into, Whole value);
void put(Vector<Byte> &into, const String &text);
void put(
  Vector<Byte> &into, const Vector<Vector<Float>> &lanes, Whole from, Whole to);

void framed(Vector<Byte> &into, Whole kind, const Vector<Byte> &entry);

}  // namespace FRAME

}  // namespace SOUND::JOURNAL

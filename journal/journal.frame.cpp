// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole SEED = 0xcbf29ce484222325, PRIME = 0x100000001b3;

}  // namespace

auto SOUND::JOURNAL::FRAME::summed(const Byte *from, Whole size) -> Whole {
  Whole sum = ::SEED;
  Whole at = 0;
  for (; at + sizeof(Whole) <= size; at += sizeof(Whole)) {
    Whole piece = 0;
    std::copy_n(from + at, sizeof piece, reinterpret_cast<Byte *>(&piece));
    sum = (sum ^ piece) * ::PRIME;
  }
  for (; at < size; ++at)
    sum = (sum ^ static_cast<unsigned char>(from[at])) * ::PRIME;
  return sum;
}

void SOUND::JOURNAL::FRAME::put(Vector<Byte> &into, Whole value) {
  const Byte *from = reinterpret_cast<const Byte *>(&value);
  into.insert(into.end(), from, from + sizeof value);
}

void SOUND::JOURNAL::FRAME::put(Vector<Byte> &into, const String &text) {
  put(into, text.size());
  into.insert(into.end(), text.begin(), text.end());
}

void SOUND::JOURNAL::FRAME::put(
  Vector<Byte> &into, const Vector<Vector<Float>> &lanes, Whole from,
  Whole to) {
  for (const Vector<Float> &lane : lanes) {
    const Byte *samples = reinterpret_cast<const Byte *>(lane.data() + from);
    into.insert(into.end(), samples, samples + (to - from) * sizeof(Float));
  }
}

void SOUND::JOURNAL::FRAME::framed(
  Vector<Byte> &into, Whole kind, const Vector<Byte> &entry) {
  put(into, kind);
  put(into, entry.size());
  put(into, summed(entry.data(), entry.size()));
  into.insert(into.end(), entry.begin(), entry.end());
}

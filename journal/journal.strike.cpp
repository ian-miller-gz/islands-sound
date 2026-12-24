// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using std::memory_order_acquire;
using std::memory_order_relaxed;
using std::memory_order_release;

constexpr Whole ROOM = 2048;

JOURNAL::Stroke strokes[ROOM];
THREADS::Shared<Whole> written{0}, taken{0};

}  // namespace

void SOUND::JOURNAL::strike(const Stroke &stroke) {
  const Whole wrote = ::written.load(memory_order_relaxed);
  if (wrote - ::taken.load(memory_order_acquire) >= ::ROOM) return;
  ::strokes[wrote % ::ROOM] = stroke;
  ::written.store(wrote + 1, memory_order_release);
}

void SOUND::JOURNAL::struck(Vector<Byte> *into) {
  const Whole wrote = ::written.load(memory_order_acquire);
  for (Whole at = ::taken.load(memory_order_relaxed); at < wrote; ++at) {
    const Stroke stroke = ::strokes[at % ::ROOM];
    ::taken.store(at + 1, memory_order_release);
    if (into == nullptr) continue;
    Vector<Byte> entry;
    for (const Whole part :
         {stroke.arrived, stroke.kind, stroke.first, stroke.second})
      FRAME::put(entry, part);
    FRAME::framed(*into, FRAME::STRUCK, entry);
  }
}

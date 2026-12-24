// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <fstream>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;

struct Page {
  Vector<Byte> bytes;
  Whole at = 0;
  auto left() const -> Whole { return bytes.size() - at; }
  auto whole() -> Whole {
    Whole value = 0;
    take(reinterpret_cast<Byte *>(&value), sizeof value);
    return value;
  }
  auto text() -> String {
    String said(std::min(whole(), left()), '\0');
    take(said.data(), said.size());
    return said;
  }
  void take(Byte *into, Whole size) {
    if (size > left()) return void(at = bytes.size());
    std::copy_n(bytes.data() + at, size, into);
    at += size;
  }
};

void laned(Page &page, Vector<Vector<Float>> &lanes, Whole frames) {
  if (page.left() != frames * CHANNELS * sizeof(Float)) return;
  lanes.resize(CHANNELS);
  for (Vector<Float> &lane : lanes) {
    const Whole stood = lane.size();
    lane.resize(stood + frames);
    page.take(
      reinterpret_cast<Byte *>(lane.data() + stood), frames * sizeof(Float));
  }
}

void mixed(Page &page, Vector<Run> &runs) {
  const Whole run = page.whole();
  const Run fresh = {.source = page.whole(), .at = page.whole()};
  const Whole frames = page.whole();
  if (run > runs.size()) return;
  if (run == runs.size()) runs.push_back(fresh);
  ::laned(page, runs[run].lanes, frames);
}

void headed(Page &page, Document &into) {
  into.session = page.text();
  into.at = page.whole();
  into.head = page.text();
}

void struck(Page &page, Vector<Stroke> &strokes) {
  strokes.push_back({page.whole(), page.whole(), page.whole(), page.whole()});
}

void entered(Page &page, Whole kind, Document &into) {
  if (kind == FRAME::HEAD) return ::headed(page, into);
  if (kind == FRAME::HEARD)
    return ::laned(page, into.sound.heard, page.whole());
  if (kind == FRAME::MIXED) return ::mixed(page, into.sound.mixed);
  if (kind == FRAME::STRUCK) return ::struck(page, into.strokes);
  into.entries.emplace_back(page.bytes.begin(), page.bytes.end());
}

}  // namespace

auto SOUND::JOURNAL::read(const String &path, Document &into) -> Flag {
  std::ifstream file(path, std::ios::binary | std::ios::ate);
  if (!file) return false;
  Whole left = Whole(file.tellg());
  file.seekg(0);
  Flag headed = false;
  FRAME::Header header;
  while (left >= sizeof header &&
         file.read(reinterpret_cast<Byte *>(&header), sizeof header)) {
    left -= sizeof header;
    if (header.size > left || (!headed && header.kind != FRAME::HEAD)) break;
    left -= header.size;
    Page page{Vector<Byte>(header.size)};
    file.read(page.bytes.data(), std::streamsize(header.size));
    if (FRAME::summed(page.bytes.data(), header.size) != header.sum) break;
    ::entered(page, header.kind, into);
    headed = true;
  }
  return headed;
}

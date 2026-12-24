// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdint>
#include <istream>

#include "inventory.riff.hpp"

namespace {
using namespace SOUND::INVENTORY::RIFF;
using std::uint64_t;

constexpr Whole TAG = 4, WIDE = 4, PAIR = 2, SPAN = 8;
constexpr Whole LEAD = 12, SPEC = 16, BITS = 8;
constexpr Whole EXTENSIBLE = 0xfffe;
constexpr Whole SUBFORMAT = 24;
constexpr Whole EXTENDED = 40;

constexpr Whole CHUNKS = 65536;

auto tagged(const Vector<Byte> &bytes, Whole at, STRING::Hot tag) -> Flag {
  return std::equal(tag, tag + TAG, bytes.begin() + Integer(at));
}

auto taken(std::istream &file, uint64_t at, Whole size) -> Vector<Byte> {
  Vector<Byte> bytes(size);
  file.clear();
  file.seekg(std::streamoff(at));
  file.read(bytes.data(), std::streamsize(size));
  bytes.resize(Whole(file.gcount()));
  return bytes;
}

auto ended(std::istream &file) -> uint64_t {
  file.clear();
  file.seekg(0, std::ios::end);
  return uint64_t(std::max<std::streamoff>(file.tellg(), 0));
}

void formed(const Vector<Byte> &bytes, Shape &shape) {
  if (bytes.size() < SPEC) return;
  shape.format = Whole(little(bytes, 0, PAIR));
  shape.channels = Whole(little(bytes, PAIR, PAIR));
  shape.rate = Whole(little(bytes, PAIR + PAIR, WIDE));
  shape.width = Whole(little(bytes, SPEC - PAIR, PAIR)) / BITS;
  if (shape.format == EXTENSIBLE && bytes.size() >= EXTENDED)
    shape.format = Whole(little(bytes, SUBFORMAT, PAIR));
}

}  // namespace

auto SOUND::INVENTORY::RIFF::told(std::istream &file) -> Flag {
  const Vector<Byte> bytes = ::taken(file, 0, LEAD);
  if (bytes.size() < LEAD || !::tagged(bytes, SPAN, "WAVE")) return false;
  return ::tagged(bytes, 0, "RIFF") || ::tagged(bytes, 0, "RF64") ||
         ::tagged(bytes, 0, "BW64");
}

auto SOUND::INVENTORY::RIFF::survey(std::istream &file, Shape &shape) -> Flag {
  if (!told(file)) return false;
  const uint64_t length = ::ended(file);
  uint64_t at = LEAD, wide = 0;
  for (Whole chunk = 0; chunk < CHUNKS && at + SPAN <= length; ++chunk) {
    const Vector<Byte> head = ::taken(file, at, SPAN);
    if (head.size() < SPAN) break;
    const uint64_t body = at + SPAN;
    uint64_t size = little(head, TAG, WIDE);
    const auto start = [&] {
      return ::taken(file, body, Whole(std::min<uint64_t>(size, EXTENDED)));
    };
    if (::tagged(head, 0, "fmt ")) ::formed(start(), shape);
    if (::tagged(head, 0, "ds64"))
      if (const Vector<Byte> sizes = start(); sizes.size() >= SPAN + SPAN)
        wide = little(sizes, SPAN, SPAN);
    if (::tagged(head, 0, "data")) {
      if (size == UNKNOWN && wide != 0) size = wide;
      shape.at = body;
      shape.declared = size;
      shape.size = std::min(size, length - body);
    }
    if (size >= length - body) break;
    at = body + size + (size & 1u);
  }
  return shape.rate != 0 && shape.size != 0;
}

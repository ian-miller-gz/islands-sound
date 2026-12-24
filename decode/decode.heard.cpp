// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>
#include <filesystem>

#include "decode.internal.hpp"

namespace {
using namespace SOUND;
using DECODE::Head;
using DECODE::Part;

constexpr Whole ENDS = 65536 + 4096;
constexpr Whole BITS = 8;
constexpr Whole SHAPE = 18;
constexpr Whole CHANNELS = 11, RATE = 12, WIDE = 4;

auto taken(IO::STREAMS::Input &file, Whole at, Whole size) -> Vector<Byte> {
  Vector<Byte> bytes(size);
  file.clear();
  file.seekg(static_cast<std::streamoff>(at));
  file.read(bytes.data(), static_cast<std::streamsize>(size));
  bytes.resize(static_cast<Whole>(file.gcount()));
  return bytes;
}

auto flac(const Part &part) -> Head {
  const Whole first = DECODE::high(part, ::SHAPE, ::WIDE);
  const Whole last = DECODE::high(part, ::SHAPE + ::WIDE, ::WIDE);
  Head head = {.kind = DECODE::FLAC};
  head.rate = first >> 12;
  head.channels = (first >> 9 & 7) + 1;
  const std::uint64_t frames = std::uint64_t(first & 15) << 32 | last;
  head.frames = static_cast<Whole>(frames);
  return head;
}

auto vorbis(const Part &part, const Part &tail) -> Head {
  const Whole at = DECODE::opening(part);
  if (at == DECODE::ABSENT) return {.refusal = DECODE::CHAINED};
  return {
    .kind = DECODE::VORBIS,
    .channels = DECODE::low(part, at + ::CHANNELS, 1),
    .rate = DECODE::low(part, at + ::RATE, ::WIDE),
    .frames = DECODE::closing(tail)};
}

auto mp3(const Part &part, Whole size) -> Head {
  const DECODE::Frame first = DECODE::spotted(part);
  if (first.at == DECODE::ABSENT) return {.refusal = DECODE::FOREIGN};
  const Whole counted = DECODE::counted(part, first);
  const std::uint64_t span = std::uint64_t(size - first.at) * ::BITS;
  return {
    .kind = DECODE::MP3,
    .channels = first.channels,
    .rate = first.rate,
    .frames = counted != 0 ? counted * first.samples
                           : Whole(span * first.rate / first.bits)};
}

auto told(const Part &part, const Part &tail, Whole size) -> Head {
  if (DECODE::tagged(part, 0, "fLaC")) return ::flac(part);
  if (DECODE::tagged(part, 0, "OggS")) return ::vorbis(part, tail);
  return ::mp3(part, size);
}

}  // namespace

auto SOUND::DECODE::heard(const String &path) -> Head {
  std::error_code error;
  const auto size = std::filesystem::file_size(path, error);
  IO::STREAMS::Input file(path, std::ios::binary);
  if (error || !file) return {.refusal = UNREADABLE};
  Vector<Byte> front = ::taken(file, 0, ::ENDS);
  const Whole skips = skipped(part(front));
  if (skips != 0) front = ::taken(file, skips, ::ENDS);
  if (skips >= size) return {.refusal = FOREIGN};
  const Whole tail = size > ::ENDS ? Whole(size) - ::ENDS : 0;
  const Vector<Byte> back = ::taken(file, tail, ::ENDS);
  Head head = ::told(part(front), part(back), Whole(size) - skips);
  if (head.refusal[0] == '\0')
    head.refusal = refusal(head.channels, head.rate, head.frames);
  return head;
}

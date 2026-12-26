// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cstdint>
#include <filesystem>
#include <utility>

#include "../decode.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
namespace RIFF = INVENTORY::RIFF;

constexpr std::uint64_t LARGEST = (std::uint64_t(1) << 32) + 65536;

auto large(const String &path) -> Flag {
  std::error_code error;
  const auto size = std::filesystem::file_size(path, error);
  return !error && size > ::LARGEST;
}

auto waved(std::istream &file, Take &take, RIFF::Halt halt) -> STRING::Hot {
  RIFF::Shape shape;
  const STRING::Hot why = INVENTORY::refused(file, shape);
  if (why[0] != '\0') return why;
  const std::uint64_t samples = shape.size / shape.width;
  if (samples * sizeof(Float) > RIFF::LARGEST) return DECODE::LARGE;
  Vector<Vector<Float>> lanes(
    shape.channels, Vector<Float>(Whole(samples / shape.channels)));
  if (!RIFF::laned(file, shape, 0, lanes, halt)) return INVENTORY::UNREADABLE;
  if (shape.rate != RATE)
    for (Vector<Float> &lane : lanes)
      lane = RIFF::converted(lane, shape.rate, halt);
  for (Vector<Float> &lane : lanes) take.lanes.push_back(std::move(lane));
  take.cut = shape.declared > shape.size && shape.declared != RIFF::UNKNOWN;
  return "";
}

auto decoded(const String &path, Take &take, RIFF::Halt halt) -> STRING::Hot {
  if (::large(path)) return DECODE::LARGE;
  Vector<Byte> bytes;
  if (IO::read(path, bytes) != 0) return INVENTORY::UNREADABLE;
  DECODE::Sound sound = DECODE::read(bytes, halt);
  if (sound.refusal[0] != '\0') return sound.refusal;
  for (Vector<Float> &lane : sound.lanes) {
    take.lanes.push_back(RIFF::converted(lane, sound.rate, halt));
    lane = {};
  }
  take.cut = sound.cut;
  return "";
}

}  // namespace

auto SOUND::INVENTORY::opened(
  const String &path, Take &take, const THREADS::Shared<Flag> *halt)
  -> STRING::Hot {
  IO::STREAMS::Input file(path, std::ios::binary);
  if (!file) return UNREADABLE;
  const STRING::Hot why =
    RIFF::told(file) ? ::waved(file, take, halt) : ::decoded(path, take, halt);
  if (why[0] != '\0') return why;
  if (halt != nullptr && halt->load()) return UNREADABLE;
  while (take.lanes.size() < CHANNELS) take.lanes.push_back(take.lanes[0]);
  return "";
}

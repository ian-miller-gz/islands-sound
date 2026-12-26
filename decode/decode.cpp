// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>

#include "decode.internal.hpp"

namespace {
using namespace SOUND;
using DECODE::Part;

constexpr STRING::Hot NAMES[] = {".flac", ".mp3", ".ogg", ".oga"};
constexpr STRING::Hot FRESH = "fLaC", PAGED = "OggS";

auto lowered(String text) -> String {
  for (char &letter : text)
    letter = char(std::tolower(static_cast<unsigned char>(letter)));
  return text;
}

auto sound(Float value) -> Float { return std::isfinite(value) ? value : 0.0f; }

}  // namespace

auto SOUND::DECODE::kind(const Vector<Byte> &bytes) -> Whole {
  const Part whole = part(bytes);
  const Part body = whole.from(skipped(whole));
  if (tagged(body, 0, ::FRESH)) return FLAC;
  if (tagged(body, 0, ::PAGED)) return VORBIS;
  return spotted(body).at == ABSENT ? NEITHER : MP3;
}

auto SOUND::DECODE::read(const Vector<Byte> &bytes, Halt halt) -> Sound {
  const Part whole = part(bytes);
  const Part body = whole.from(skipped(whole));
  if (tagged(body, 0, ::FRESH)) return flac(body, halt);
  if (tagged(body, 0, ::PAGED)) return vorbis(body, halt);
  return mp3(body, halt);
}

auto SOUND::DECODE::named(const String &path) -> Flag {
  const String extension =
    ::lowered(std::filesystem::path(path).extension().string());
  return std::ranges::contains(::NAMES, extension);
}

auto SOUND::DECODE::fits(Whole frames, Whole rate) -> Flag {
  return rate >= SLOWEST && rate <= FASTEST && frames / rate < LONGEST;
}

auto SOUND::DECODE::refusal(Whole channels, Whole rate, Whole frames)
  -> STRING::Hot {
  if (channels == 0 || rate < SLOWEST || rate > FASTEST) return BROKEN;
  if (channels > WIDEST) return WIDE;
  return fits(frames, rate) ? "" : LONG;
}

auto SOUND::DECODE::refused(STRING::Hot why) -> Sound {
  Sound sound;
  sound.refusal = why;
  return sound;
}

void SOUND::DECODE::closed(Sound &sound, Flag cut) {
  if (!sound.lanes.empty()) sound.cut = cut;
  if (cut && String(sound.refusal) == EMPTY) sound.refusal = BROKEN;
}

void SOUND::DECODE::pour(
  Sound &sound, Whole channels, Pull pull, void *decoder, Halt halt) {
  Vector<Float> block(BLOCK * channels);
  sound.lanes.assign(channels, {});
  while (const Whole made = pull(decoder, block.data(), BLOCK)) {
    if (halt != nullptr && halt->load()) break;
    if (!fits(sound.lanes[0].size() + made, sound.rate)) {
      sound = refused(LONG);
      return;
    }
    for (Whole channel = 0; channel < channels; ++channel)
      for (Whole frame = 0; frame < std::min(made, BLOCK); ++frame)
        sound.lanes[channel].push_back(
          ::sound(block[frame * channels + channel]));
  }
  if (sound.lanes[0].empty()) sound = refused(EMPTY);
}

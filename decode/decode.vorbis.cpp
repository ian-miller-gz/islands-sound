// SPDX-License-Identifier: AGPL-3.0-or-later
#include <limits>

#include "decode.internal.hpp"
#include "vendor/vorbis.hpp"

namespace {
using namespace SOUND;

constexpr int ROOM = 16 << 20;

struct Drawn {
  stb_vorbis *decoder = nullptr;
  Whole channels = 0;
};

auto pulled(void *drawn, Float *into, Whole frames) -> Whole {
  const auto *from = static_cast<Drawn *>(drawn);
  const int made = stb_vorbis_get_samples_float_interleaved(
    from->decoder, int(from->channels), into, int(frames * from->channels));
  return made > 0 ? Whole(made) : 0;
}

}  // namespace

auto SOUND::DECODE::vorbis(const Part &part, Halt halt) -> Sound {
  if (part.size > Whole(std::numeric_limits<int>::max())) return refused(LARGE);
  const Pages pages = paged(part);
  if (pages.several || (pages.ends != 0 && opening(part) == ABSENT))
    return refused(CHAINED);
  if (pages.ends == 0) return refused(BROKEN);
  Vector<Byte> room(::ROOM);
  const stb_vorbis_alloc held = {room.data(), ::ROOM};
  int error = 0;
  ::Drawn drawn = {stb_vorbis_open_memory(
    reinterpret_cast<const unsigned char *>(part.bytes), int(pages.ends),
    &error, &held)};
  if (drawn.decoder == nullptr) return refused(BROKEN);
  const stb_vorbis_info info = stb_vorbis_get_info(drawn.decoder);
  drawn.channels = Whole(info.channels);
  Sound sound = {.lanes = {}, .rate = info.sample_rate};
  sound.refusal = refusal(drawn.channels, sound.rate, pages.frames);
  if (sound.refusal[0] == '\0')
    pour(sound, drawn.channels, ::pulled, &drawn, halt);
  stb_vorbis_close(drawn.decoder);
  closed(sound, !pages.closed);
  return sound;
}

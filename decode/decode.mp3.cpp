// SPDX-License-Identifier: AGPL-3.0-or-later
#include "decode.internal.hpp"
#include "vendor/mp3.hpp"

namespace {
using namespace SOUND;

auto pulled(void *decoder, Float *into, Whole frames) -> Whole {
  return Whole(drmp3_read_pcm_frames_f32(
    static_cast<drmp3 *>(decoder), drmp3_uint64(frames), into));
}

}  // namespace

auto SOUND::DECODE::mp3(const Part &part, Halt halt) -> Sound {
  const Frame first = spotted(part);
  if (first.at == ABSENT) return refused(FOREIGN);
  const Part body = part.from(first.at);
  Vector<drmp3> decoder(1);
  if (!drmp3_init_memory(&decoder[0], body.bytes, body.size, nullptr))
    return refused(BROKEN);
  const Whole channels = decoder[0].channels;
  Sound sound = {.lanes = {}, .rate = decoder[0].sampleRate};
  sound.refusal = refusal(channels, sound.rate, 0);
  if (sound.refusal[0] == '\0')
    pour(sound, channels, ::pulled, &decoder[0], halt);
  drmp3_uninit(&decoder[0]);
  closed(sound, !unbroken(part, first));
  return sound;
}

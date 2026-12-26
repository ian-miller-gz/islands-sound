// SPDX-License-Identifier: AGPL-3.0-or-later
#include "decode.internal.hpp"
#include "vendor/flac.hpp"

namespace {
using namespace SOUND;

auto pulled(void *decoder, Float *into, Whole frames) -> Whole {
  return Whole(drflac_read_pcm_frames_f32(
    static_cast<drflac *>(decoder), drflac_uint64(frames), into));
}

}  // namespace

auto SOUND::DECODE::flac(const Part &part, Halt halt) -> Sound {
  drflac *decoder = drflac_open_memory(part.bytes, part.size, nullptr);
  if (decoder == nullptr) return refused(BROKEN);
  const auto stated = Whole(decoder->totalPCMFrameCount);
  const Whole channels = decoder->channels;
  Sound sound = {.lanes = {}, .rate = decoder->sampleRate};
  sound.refusal = refusal(channels, sound.rate, stated);
  if (sound.refusal[0] == '\0') pour(sound, channels, ::pulled, decoder, halt);
  drflac_close(decoder);
  closed(sound, sound.lanes.empty() || sound.lanes[0].size() < stated);
  return sound;
}

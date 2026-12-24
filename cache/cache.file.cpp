// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstring>
#include <fstream>

#include "cache.internal.hpp"

namespace {
using namespace SOUND;
using CACHE::Bits;
using CACHE::Key;
namespace fs = std::filesystem;

constexpr Char MARK[8] = {'S', 'T', 'R', 'E', 'T', 'C', 'H', '1'};

constexpr Whole STRIDE = 1 << 20;

struct Head {
  Char mark[sizeof(::MARK)] = {};
  Key key = {}, sum = {};
  Bits lanes = 0, frames = 0;
};

auto weighed(const Head &head) -> Bits {
  return sizeof(Head) + head.lanes * head.frames * sizeof(Float);
}

auto told(const Head &head, const Key &key, Bits size) -> Flag {
  return std::memcmp(head.mark, ::MARK, sizeof(::MARK)) == 0 &&
         head.key == key && head.lanes > 0 && head.lanes <= size &&
         head.frames <= size / head.lanes && ::weighed(head) == size;
}

auto headed(const Key &key, const Samples::Held &lanes) -> Head {
  Head head = {
    .key = key,
    .sum = CACHE::digest(lanes),
    .lanes = lanes.size(),
    .frames = lanes.empty() ? 0 : lanes.front().size()};
  std::ranges::copy(::MARK, head.mark);
  return head;
}

auto laid(
  const fs::path &path, const Head &head, const Samples::Held &lanes,
  const THREADS::Shared<Flag> &halted) -> Flag {
  std::ofstream file(path, std::ios::binary | std::ios::trunc);
  file.write(reinterpret_cast<const Char *>(&head), sizeof(head));
  for (const Vector<Float> &lane : lanes)
    for (Whole at = 0; at < lane.size(); at += ::STRIDE) {
      if (halted.load() || !file) return false;
      const Whole count = std::min(::STRIDE, lane.size() - at);
      file.write(
        reinterpret_cast<const Char *>(lane.data() + at),
        std::streamsize(count * sizeof(Float)));
    }
  file.close();
  return !file.fail();
}

auto lifted(const fs::path &path, const Key &key, Samples::Held &lanes)
  -> Flag {
  std::error_code slip;
  if (!fs::is_regular_file(fs::symlink_status(path, slip))) return false;
  const Bits size = fs::file_size(path, slip);
  std::ifstream file(path, std::ios::binary);
  Head head;
  file.read(reinterpret_cast<Char *>(&head), sizeof(head));
  if (slip || !file || !::told(head, key, size)) return false;
  lanes.assign(head.lanes, Vector<Float>(head.frames));
  for (Vector<Float> &lane : lanes)
    file.read(
      reinterpret_cast<Char *>(lane.data()),
      std::streamsize(lane.size() * sizeof(Float)));
  return file && CACHE::digest(lanes) == head.sum;
}

}  // namespace

auto SOUND::CACHE::weight(const Samples &lanes) -> Bits {
  const Whole frames = lanes.empty() ? 0 : lanes.front().size();
  return ::weighed({.lanes = lanes.size(), .frames = frames});
}

auto SOUND::CACHE::written(
  const Key &key, const Samples &lanes, const String &run,
  const THREADS::Shared<Flag> &halted) -> Flag {
  const Path half = part(key, run);
  std::error_code slip;
  const Flag whole = ::laid(half, ::headed(key, lanes), lanes, halted);
  if (whole) fs::rename(half, seated(key), slip);
  if (whole && !slip) return true;
  fs::remove(half, slip);
  return false;
}

auto SOUND::CACHE::read(const Key &key, Samples &into) -> Flag {
  if (GET::limit() == 0 || home().empty()) return false;
  const Path path = seated(key);
  Samples::Held lanes;
  if (!::lifted(path, key, lanes)) return false;
  std::error_code slip;
  fs::last_write_time(path, fs::file_time_type::clock::now(), slip);
  into = Samples(std::move(lanes));
  counts().read.fetch_add(1);
  return true;
}

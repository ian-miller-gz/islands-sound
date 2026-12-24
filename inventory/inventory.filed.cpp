// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../journal.hpp"
#include "inventory.internal.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;
}  // namespace

auto SOUND::INVENTORY::named(const String &from, const String &path) -> Flag {
  std::error_code slip;
  fs::create_hard_link(from, path, slip);
  if (!slip) return JOURNAL::secure(path);
  const String part = INVENTORY::part(path);
  if (fs::copy_file(from, part, slip)) return finished(part, path);
  fs::remove(part, slip);
  return false;
}

auto SOUND::INVENTORY::whole(const Take &take) -> Flag {
  std::error_code slip;
  const Whole held = fs::file_size(take.path, slip);
  const Whole samples = take.lanes.size() * take.lanes[0].size();
  return !take.path.empty() && !slip && held > samples * sizeof(Float);
}

auto SOUND::INVENTORY::written(
  const Vector<Vector<Float>> &lanes, const String &path) -> Flag {
  const String part = INVENTORY::part(path);
  if (RIFF::write(part, RATE, lanes, RIFF::EXACT)) return finished(part, path);
  std::error_code slip;
  fs::remove(part, slip);
  return false;
}

auto SOUND::INVENTORY::filed(const Take &take, const String &path) -> Flag {
  return (whole(take) && named(take.path, path)) || written(take.lanes, path);
}

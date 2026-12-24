// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../views.disk.hpp"
#include "graph.browse.internal.hpp"

namespace {
using Path = std::filesystem::path;
}  // namespace

auto SOUND::VIEWS::WIRED::BROWSE::read(const String &filing) -> Folder {
  const Path tail = Path(filing.substr(String(FILES).size())).relative_path();
  const Path folder = Path(DISK::music()) / tail;
  const DISK::Folder held = DISK::read(folder.string());
  return {(folder / Path()).string(), held.folders, held.waves};
}

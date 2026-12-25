// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "inventory.internal.hpp"

namespace {
using namespace SOUND;

struct Copy {
  Take *take = nullptr;
  String path;
};

void dropped(const Vector<Copy> &copies) {
  std::error_code slip;
  for (const Copy &copy : copies) std::filesystem::remove(copy.path, slip);
}

}  // namespace

auto SOUND::INVENTORY::copied(const String &session, Housed &told) -> Flag {
  Vector<Copy> copies;
  for (Stock &stock : standing().stocks) {
    Take &take = stock.take;
    if (!take.unread || !housed(take.path)) continue;
    copies.push_back({&take, berth(session)});
    if (named(take.path, copies.back().path)) continue;
    ::dropped(copies);
    told.barred = take.path;
    return false;
  }
  for (const Copy &copy : copies) {
    told.left.push_back(copy.take->path);
    copy.take->path = copy.path;
  }
  return true;
}

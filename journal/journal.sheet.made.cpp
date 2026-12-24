// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
using namespace SOUND::JOURNAL;
namespace fs = std::filesystem;

THREADS::Shared<Fault> fault{Fault::NONE};

}  // namespace

auto SOUND::JOURNAL::faulted() -> THREADS::Shared<Fault> & { return ::fault; }

auto SOUND::JOURNAL::refused(DISK::Outcome outcome) -> Fault {
  return outcome == DISK::Outcome::FULL ? Fault::FULL : Fault::BARRED;
}

auto SOUND::JOURNAL::made(Sheet &sheet) -> Flag {
  if (sheet.handle != DISK::NONE) return true;
  if (sheet.path.empty()) return false;
  std::error_code slip;
  fs::create_directories(fs::path(sheet.path).parent_path(), slip);
  DISK::Outcome outcome = DISK::Outcome::WELL;
  sheet.handle = DISK::open(sheet.path, outcome);
  if (outcome != DISK::Outcome::WELL) ::fault.store(refused(outcome));
  return sheet.handle != DISK::NONE;
}

void SOUND::JOURNAL::begun(Sheet &sheet, const Opening &opening) {
  sheet = {.path = berth(opening.session)};
  ::fault.store(Fault::NONE);
  made(sheet);
  Vector<Byte> entry;
  FRAME::put(entry, opening.session);
  FRAME::put(entry, opening.at);
  FRAME::put(entry, opening.head);
  FRAME::framed(sheet.owed, FRAME::HEAD, entry);
}

void SOUND::JOURNAL::parted(Sheet &sheet) {
  SYNC::settle();
  if (sheet.handle != DISK::NONE) DISK::close(sheet.handle);
  sheet = {};
}

void SOUND::JOURNAL::dropped(Sheet &sheet) {
  const String path = sheet.path;
  parted(sheet);
  std::error_code slip;
  fs::remove(path, slip);
}

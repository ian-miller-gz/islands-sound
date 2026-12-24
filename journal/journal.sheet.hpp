// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "journal.disk.hpp"
#include "journal.hpp"

namespace SOUND::JOURNAL {

struct Reel;

struct Sheet {
  DISK::Handle handle = DISK::NONE;
  String path;
  Whole size = 0;
  Vector<Byte> owed;
};

void begun(Sheet &sheet, const Opening &opening);

auto made(Sheet &sheet) -> Flag;

void flushed(Sheet &sheet, Reel &reel);

void dropped(Sheet &sheet);

void parted(Sheet &sheet);

auto refused(DISK::Outcome outcome) -> Fault;

}  // namespace SOUND::JOURNAL

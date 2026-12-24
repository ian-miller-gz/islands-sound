// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::VIEWS::DISK {

struct Folder {
  Vector<String> folders, waves;
  Flag readable = false;
};

auto read(const String &path) -> Folder;

auto home() -> String;

auto music() -> String;

}  // namespace SOUND::VIEWS::DISK

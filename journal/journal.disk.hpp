// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND::JOURNAL::DISK {

using Handle = int;
constexpr Handle NONE = -1;

enum class Outcome { WELL, FULL, BARRED };

auto open(const String &path, Outcome &outcome) -> Handle;

auto write(Handle handle, const Vector<Byte> &bytes) -> Outcome;

void cut(Handle handle, Whole size);

void sync(Handle handle);

void close(Handle handle);

auto secured(const String &path) -> Flag;

auto held(const String &path) -> Flag;

}  // namespace SOUND::JOURNAL::DISK

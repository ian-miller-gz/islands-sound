// SPDX-License-Identifier: AGPL-3.0-or-later
#include "control.map.hpp"

namespace {
using namespace SOUND;
using CONTROL::MAP::Ear;

CONTROL::MAP::Scope reader = nullptr;

}  // namespace

auto SOUND::CONTROL::MAP::scope(Scope reader) -> Flag {
  ::reader = reader;
  return true;
}

auto SOUND::CONTROL::MAP::GET::ears(const String &node) -> Vector<Ear> {
  return ::reader == nullptr ? Vector<Ear>() : ::reader(node);
}

auto SOUND::CONTROL::MAP::GET::ear(const String &node) -> Ear {
  const Vector<Ear> heard = ears(node);
  return heard.empty() ? Ear() : heard.front();
}

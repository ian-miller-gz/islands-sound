// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.overlay.hpp"

namespace {
using SOUND::VIEWS::OVERLAY::Overlay;

auto held() -> Overlay & {
  static Overlay overlay;
  return overlay;
}

}  // namespace

auto SOUND::VIEWS::OVERLAY::offer(const Overlay &overlay) -> Flag {
  ::held() = overlay;
  return true;
}

auto SOUND::VIEWS::OVERLAY::get() -> const Overlay & { return ::held(); }

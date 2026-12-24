// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "views.ask.hpp"
#include "views.attention.hpp"
#include "views.file.hpp"
#include "views.files.hpp"
#include "views.refusals.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot IMPORT = "menu.file.import";

}  // namespace

void SOUND::VIEWS::FILE::import() {
  FILES::raise(::IMPORT, TEXT::get(::IMPORT));
}

void SOUND::VIEWS::FILE::imported() {
  const String path = FILES::taken(::IMPORT);
  if (path.empty()) return;
  const COMMANDS::Answer told =
    COMMANDS::imported({path}, {.track = ATTENTION::attended()});
  if (!told.done) return FILES::refused(REFUSALS::said(told.notice));
  TOLD::say(told.notice);
  FILES::lower();
}

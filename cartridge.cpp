// SPDX-License-Identifier: AGPL-3.0-or-later
#include "cartridge.hpp"

namespace SOUND {
namespace {

auto initialize(STRING::Hot assets) -> Status {
  if (const Status refused = SOUND::DRESS::open(assets)) return refused;
  if (const Status refused = SOUND::TEXT::open(assets)) return refused;
  SOUND::VIEWS::settled();
  SOUND::COMMANDS::fresh();
  SOUND::INVENTORY::swept();
  SOUND::SPECTRUM::open();
  return SOUND::VIEWS::open(assets);
}

void frame() {
  const SOUND::TIMELINE::DERIVE::Deferred deferred;
  SOUND::TIMELINE::READING::tend(SOUND::TRANSPORT::marker().position);
  SOUND::TIMELINE::DERIVE::tend(
    SOUND::HISTORY::counted() + SOUND::INVENTORY::counted(),
    SOUND::TRANSPORT::marker().position);
  SOUND::CACHE::tend();
  if (SOUND::RENDER::VOICE::tend()) SOUND::CONTROL::replugged();
  SOUND::CONTOUR::DESK::tend();
  SOUND::COMMANDS::TUNE::tend();
  SOUND::COMMANDS::tend();
  SOUND::PLUGIN::SCAN::tend();
  SOUND::COMMANDS::checkpoint();
  SOUND::VIEWS::frame();
}

void close() {
  SOUND::COMMANDS::closing();
  SOUND::RENDER::VOICE::drop();
  SOUND::VIEWS::close();
  SOUND::TEXT::close();
  SOUND::CONTROL::close();
  SOUND::CACHE::close();
  SOUND::JOURNAL::shut();
  SOUND::GRAPH::close();
  SOUND::TIMELINE::READING::close();
  SOUND::TIMELINE::DERIVE::close();
  SOUND::TIMELINE::close();
  SOUND::SPECTRUM::close();
  SOUND::COMMANDS::SING::cancel();
  SOUND::MELODY::DESK::close();
  SOUND::CONTOUR::DESK::close();
  SOUND::PLUGIN::SCAN::close();
  SOUND::INVENTORY::close();
  SOUND::HISTORY::close();
  SOUND::SESSION::close();
}

const CARTRIDGE::Interface interface = {
  .version = CARTRIDGE::VERSION,
  .manifest = "cartridges/sound/manifest.yaml",
  .initialize = initialize,
  .frame = frame,
  .close = close,
  .commands = COMMANDS::table};

}  // namespace
}  // namespace SOUND

extern "C" auto cartridge() -> const CARTRIDGE::Interface& {
  return SOUND::interface;
}

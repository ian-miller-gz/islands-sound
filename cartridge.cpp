// SPDX-License-Identifier: AGPL-3.0-or-later
#include "cartridge.hpp"

namespace SOUND {
namespace {

auto initialize(STRING::Hot assets) -> Status {
  SOUND::VIEWS::settled();
  SOUND::COMMANDS::fresh();
  SOUND::SPECTRUM::open();
  if (const Status refused = SOUND::TEXT::open(assets)) return refused;
  return SOUND::VIEWS::open(assets);
}

void frame() {
  const SOUND::TIMELINE::DERIVE::Deferred deferred;
  SOUND::TIMELINE::DERIVE::tend();
  SOUND::COMMANDS::tend();
  SOUND::COMMANDS::checkpoint();
  SOUND::VIEWS::frame();
}

void close() {
  SOUND::COMMANDS::leaving();
  SOUND::RENDER::VOICE::drop();
  SOUND::VIEWS::close();
  SOUND::TEXT::close();
  SOUND::CONTROL::close();
  SOUND::GRAPH::close();
  SOUND::TIMELINE::DERIVE::close();
  SOUND::TIMELINE::close();
  SOUND::SPECTRUM::close();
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

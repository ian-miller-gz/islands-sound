// SPDX-License-Identifier: AGPL-3.0-or-later
#include "inventory.internal.hpp"
#include "inventory.riff.hpp"

namespace {
using namespace SOUND;

void lay(
  const Vector<Byte> &bytes, const INVENTORY::RIFF::Shape &shape,
  Vector<Vector<Float>> &into) {
  const Whole stride = shape.channels * shape.width;
  const Whole total = shape.size / stride;
  into.assign(CHANNELS, {});
  for (Whole channel = 0; channel < CHANNELS; ++channel) {
    const Whole offset =
      shape.at + (channel < shape.channels ? channel : 0) * shape.width;
    Vector<Float> lane(total);
    for (Whole frame = 0; frame < total; ++frame)
      lane[frame] =
        INVENTORY::RIFF::valued(bytes, offset + frame * stride, shape.width);
    into[channel] = INVENTORY::RIFF::converted(lane, shape.rate);
  }
}

}  // namespace

auto SOUND::INVENTORY::take(Whole stock, const String &path) -> STRING::Hot {
  Inventory &pool = standing();
  if (stock >= pool.stocks.size()) return "no such stock";
  if (pool.stocks[stock].kind != KIND::AUDIO) return "stock carries no take";
  Vector<Byte> bytes;
  if (IO::read(path, bytes) != 0) return UNREADABLE;
  INVENTORY::RIFF::Shape shape;
  const STRING::Hot why = refused(bytes, shape);
  if (why[0] != '\0') return why;
  pool.stocks[stock].take.path = path;
  ::lay(bytes, shape, pool.stocks[stock].take.lanes);
  stir(stock);
  return "";
}

auto SOUND::INVENTORY::take(Whole stock, const Vector<Vector<Float>> &lanes)
  -> STRING::Hot {
  Inventory &pool = standing();
  if (stock >= pool.stocks.size()) return "no such stock";
  if (pool.stocks[stock].kind != KIND::AUDIO) return "stock carries no take";
  if (lanes.empty() || lanes[0].empty()) return "no frames";
  pool.stocks[stock].take = {.path = {}, .lanes = lanes};
  stir(stock);
  return "";
}

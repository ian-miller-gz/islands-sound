// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../render.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../views.hpp"
#include "../commands.hpp"
#include "commands.internal.hpp"
#include "commands.fire.hpp"
#include "commands.quiet.hpp"

using namespace SOUND;

namespace {

void reread(SHELL::Session &told) {
  for (Whole index = 0; index < INVENTORY::held().stocks.size(); ++index) {
    const Stock &stock = INVENTORY::held().stocks[index];
    if (stock.kind != KIND::AUDIO || stock.take.path.empty()) continue;
    const String path = stock.take.path;
    const STRING::Hot refused = INVENTORY::take(index, path);
    if (refused[0] != '\0')
      told.print(std::format(
        "take refused: {} {} {}", stock.name, path, refused));
  }
}

void reasserted() {
  for (const Value &value : SESSION::held().values)
    GRAPH::give(value.address.node, value.address.parameter, value.value);
}

auto said(const COMMANDS::Gathered &told) -> String {
  String lines;
  for (const String &line : told.lines)
    lines += (lines.empty() ? "" : "\n") + line;
  return lines;
}

}  // namespace

static auto landed(STRING::Hot word) -> String {
  RENDER::VOICE::drop();
  COMMANDS::Gathered told;
  TRANSPORT::adopt(SESSION::held().setting);
  TIMELINE::adopt(SESSION::held().arrangement);
  INVENTORY::adopt(SESSION::held().inventory);
  HISTORY::adopt(SESSION::held().history);
  ::reread(told);
  GRAPH::close();
  COMMANDS::QUIET::forget();
  GRAPH::ACTED::forget();
  COMMANDS::LOOP::forget();
  COMMANDS::RUNS::forget();
  COMMANDS::GATED::forget();
  stand(told, SESSION::held().graph);
  CONTROL::adopt(SESSION::held().values);
  ::reasserted();
  if (SESSION::rewritten() != 0)
    told.print(std::format("rewritten from schema {}", SESSION::rewritten()));
  const Vector<Husk> husks = SESSION::husks();
  if (!husks.empty()) told.print(std::format("held {} husks", husks.size()));
  VIEWS::ATTENTION::clear();
  FIELDS::Map face;
  if (SESSION::kept(SESSION::held().name, face)) VIEWS::keep(face);
  COMMANDS::settled();
  told.print(std::format("{} {}", word, SESSION::held().name));
  return ::said(told);
}

auto SOUND::COMMANDS::open(const String &name) -> String {
  if (!SESSION::exists(name)) return "open refused: no such session";
  leaving();
  const STRING::Hot refused = SESSION::open(name);
  if (refused[0] != '\0') return std::format("open refused: {}", refused);
  return ::landed("opened");
}

auto SOUND::COMMANDS::recover(const String &name) -> String {
  const STRING::Hot refused = SESSION::restore(name);
  if (refused[0] != '\0') return std::format("recover refused: {}", refused);
  const String told = ::landed("recovered");
  loosed();
  return told;
}

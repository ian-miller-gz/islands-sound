// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../control.hpp"
#include "../graph.hpp"
#include "../render.hpp"
#include "../history.hpp"
#include "../inventory.hpp"
#include "../session.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "../transport.hpp"
#include "../views.hpp"
#include "../commands.hpp"
#include "commands.internal.hpp"
#include "commands.fire.hpp"
#include "commands.quiet.hpp"
#include "commands.session.hpp"

using namespace SOUND;

namespace {

constexpr STRING::Hot GONE = "told.session.gone";
constexpr STRING::Hot OPENED = "told.session.opened";
constexpr STRING::Hot RECOVERED = "told.recovery.recovered";
constexpr STRING::Hot LOST = "told.recovery.lost";
constexpr STRING::Hot HELD = "told.recovery.held";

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

static auto landed(STRING::Hot act, const String &notice) -> COMMANDS::Answer {
  RENDER::VOICE::drop();
  COMMANDS::Gathered told;
  TRANSPORT::adopt(SESSION::held().setting);
  TIMELINE::adopt(SESSION::held().arrangement);
  INVENTORY::adopt(SESSION::held().inventory);
  HISTORY::adopt(SESSION::held().history);
  const Vector<String> missing = COMMANDS::reread(told);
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
  HISTORY::strung();
  COMMANDS::settled();
  told.print(std::format("{} {}", act, SESSION::held().name));
  return {::said(told), COMMANDS::absented(missing, notice)};
}

auto SOUND::COMMANDS::open(const String &name) -> Answer {
  if (!SESSION::exists(name))
    return {"open refused: no such session", TEXT::fill(::GONE, name), false};
  leaving();
  const STRING::Hot refused = SESSION::open(name);
  if (refused[0] != '\0')
    return {
      std::format("open refused: {}", refused), TEXT::fill(::GONE, name),
      false};
  return ::landed("opened", TEXT::fill(::OPENED, name));
}

auto SOUND::COMMANDS::recover(const String &key) -> Answer {
  const String name = SESSION::held().name;
  if (dirty()) checkpointed();
  if (dirty() && !secured())
    return {"recover refused: edits not kept", TEXT::get(::HELD), false};
  const STRING::Hot refused = SESSION::restore(name, key);
  if (refused[0] != '\0')
    return {
      std::format("recover refused: {}", refused), TEXT::get(::LOST), false};
  SESSION::part(name);
  const Answer told = ::landed("recovered", TEXT::get(::RECOVERED));
  loosed();
  OWED::put();
  checkpointed();
  if (SESSION::recovered(name)) SESSION::forgotten(key);
  return told;
}

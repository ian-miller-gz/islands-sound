// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../session.hpp"
#include "commands.internal.hpp"

namespace {
using namespace SOUND;
namespace PRESETS = SOUND::COMMANDS::PRESETS;

constexpr STRING::Hot USAGE =
  "preset save|load|drop <node> <name> | list|copy|paste|reset <node>";
constexpr Whole ACT = 1, NODE = 2, NAME = 3;

struct Copied {
  String plugin;
  Vector<Float> values;
};
Copied copied;

auto named(const SHELL::Session &session) -> String {
  String name;
  for (Whole at = ::NAME; at < session.arguments.size(); ++at)
    name += (name.empty() ? "" : " ") + session.arguments[at];
  return name;
}

auto kept(const String &act, const String &node, const String &name) -> String {
  STRING::Hot refused = "";
  if (act == "save")
    refused = PRESETS::keep(node, name);
  else if (act == "load")
    refused = PRESETS::load(node, name);
  else if (!PRESETS::drop(node, name))
    refused = PRESETS::UNKNOWN;
  if (refused[0] != '\0')
    return std::format("preset {} refused: {}", act, refused);
  return std::format("preset {} {} {}", act, PRESETS::plug(node), name);
}

auto moved(const String &act, const String &node) -> String {
  if (act == "copy") PRESETS::copy(node);
  const Whole count = act == "paste"   ? PRESETS::paste(node)
                      : act == "reset" ? PRESETS::reset(node)
                                       : PRESETS::read(node).size();
  return std::format("preset {} {} parameters {}", act, node, count);
}

}  // namespace

void SOUND::COMMANDS::PRESETS::copy(const String &node) {
  ::copied = {.plugin = plug(node), .values = read(node)};
}

auto SOUND::COMMANDS::PRESETS::pastes(const String &node) -> Flag {
  return !::copied.plugin.empty() && ::copied.plugin == plug(node);
}

auto SOUND::COMMANDS::PRESETS::paste(const String &node) -> Whole {
  return pastes(node) ? write(node, ::copied.values, PASTE) : 0;
}

auto SOUND::COMMANDS::PRESETS::names(const String &node) -> Vector<String> {
  return SESSION::PRESETS::names(plug(node));
}

auto SOUND::COMMANDS::PRESETS::drop(const String &node, const String &name)
  -> Flag {
  return !plug(node).empty() && SESSION::PRESETS::drop(plug(node), name);
}

void SOUND::COMMANDS::preset(SHELL::Session &session) {
  if (session.arguments.size() <= ::NODE) return session.print(::USAGE);
  const String &act = session.arguments[::ACT];
  const String &node = session.arguments[::NODE];
  if (PRESETS::plug(node).empty())
    return session.print(
      std::format("preset {} refused: {}", act, PRESETS::ABSENT));
  if (act == "save" || act == "load" || act == "drop")
    return session.print(::kept(act, node, ::named(session)));
  if (act == "paste" && !PRESETS::pastes(node))
    return session.print("preset paste refused: nothing copied for this plug");
  if (act == "copy" || act == "paste" || act == "reset")
    return session.print(::moved(act, node));
  if (act != "list") return session.print(::USAGE);
  for (const String &name : PRESETS::names(node))
    session.print(std::format("preset {} {}", PRESETS::plug(node), name));
}

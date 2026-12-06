// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../graph.hpp"
#include "../../session.hpp"
#include "graph.browse.internal.hpp"
#include "graph.door.quick.hpp"

namespace {
using namespace SOUND;
namespace BROWSE = SOUND::VIEWS::WIRED::BROWSE;

constexpr Whole QUICK = 8;
constexpr STRING::Hot BROWSES = "Browse…";
constexpr STRING::Hot STARTERS[] = {
  "subtractive", "operator", "kit",   "sampler",
  "arpeggiator", "filter",   "delay", "hall"};
constexpr STRING::Hot SORTS[] = {
  "instrument", "effect", "note effect", "controller", "plug"};
static_assert(std::size(SORTS) == BROWSE::PLUGINS + 1);

auto offered(const Vector<String> &plugins, const String &name) -> Flag {
  return std::find(plugins.begin(), plugins.end(), name) != plugins.end();
}

void add(Vector<String> &rows, const Vector<String> &plugins, const String &name) {
  if (rows.size() < ::QUICK && ::offered(plugins, name) && !::offered(rows, name))
    rows.push_back(name);
}

auto sort(const String &plugin) -> String {
  return ::SORTS[BROWSE::shelved(GRAPH::takes(plugin), GRAPH::gives(plugin))];
}

}  // namespace

auto SOUND::VIEWS::WIRED::QUICK::rows() -> Rows {
  const Vector<String> plugins = GRAPH::offers();
  Rows quick;
  for (const String &name : SESSION::held().recents)
    ::add(quick.names, plugins, name);
  for (STRING::Hot name : ::STARTERS) ::add(quick.names, plugins, name);
  for (const String &name : quick.names) quick.kinds.push_back(::sort(name));
  quick.names.push_back(::BROWSES);
  quick.kinds.emplace_back();
  return quick;
}

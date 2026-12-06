// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "session.store.graph.hpp"
#include "session.store.internal.hpp"

namespace {
using namespace SOUND;

constexpr Whole FIRST = 1;

struct Mark {
  STRING::Hot tag;
  void (*read)(std::istringstream &line, Node &node);
};

void plugged(std::istringstream &line, Node &node) {
  node.plugin = SESSION::rest(line);
}
void homed(std::istringstream &line, Node &node) {
  line >> node.across >> node.down;
}
void moored(std::istringstream &line, Node &node) {
  node.berths.push_back(SESSION::berthed(line));
}
void claimed(std::istringstream &line, Node &node) {
  node.claim = SESSION::rest(line);
}
void quieted(std::istringstream &, Node &node) { node.quiet = true; }
void deviced(std::istringstream &line, Node &node) {
  node.device = SESSION::rest(line);
}
void paired(std::istringstream &line, Node &node) { line >> node.lane; }
void clocked(std::istringstream &, Node &node) { node.clock = true; }
void ported(std::istringstream &line, Node &node) {
  node.ins.push_back(SESSION::laned(line));
}
void passed(std::istringstream &line, Node &node) {
  SESSION::bypassed(line, node.outs);
}
void coded(std::istringstream &line, Node &node) {
  node.script = SESSION::rest(line);
}
void grouped(std::istringstream &line, Node &node) {
  Whole counted = 0;
  line >> counted;
  if (counted >= ::FIRST && counted <= KIND::CHANNELS)
    node.channel = counted - ::FIRST;
}

constexpr STRING::Hot FRAMED[] = {"s", "f", "g", "e"};

constexpr Mark MARKS[] = {
  {"p", ::plugged}, {"h", ::homed},   {"k", ::moored},
  {"c", ::claimed}, {"q", ::quieted}, {"d", ::deviced},
  {"l", ::paired},  {"m", ::clocked}, {"a", ::ported},
  {"b", ::passed},  {"x", ::coded},   {SESSION::GROUP, ::grouped}};

}  // namespace

auto SOUND::SESSION::speaks(const String &tag) -> Flag {
  for (STRING::Hot framed : ::FRAMED)
    if (tag == framed) return true;
  for (const ::Mark &mark : ::MARKS)
    if (tag == mark.tag) return true;
  return false;
}

void SOUND::SESSION::marked(
  const String &tag, std::istringstream &line, Node &node) {
  for (const ::Mark &mark : ::MARKS)
    if (tag == mark.tag) return mark.read(line, node);
}

auto SOUND::SESSION::grouped(const Node &node) -> String {
  if (node.channel == NONE) return {};
  return std::format("{} {}\n", GROUP, node.channel + ::FIRST);
}

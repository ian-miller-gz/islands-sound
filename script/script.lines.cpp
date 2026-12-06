// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "script.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot BLANK = " \t";
constexpr Whole STEP = std::string_view(SCRIPT::LINE).size();

auto trimmed(const String &line) -> String {
  const Whole first = line.find_first_not_of(BLANK);
  if (first == String::npos) return String();
  return line.substr(first, line.find_last_not_of(BLANK) - first + 1);
}

}  // namespace

auto SOUND::SCRIPT::executor(const String &node) -> Flag {
  const Whole at = GRAPH::at(node);
  return at != NONE && GRAPH::held().nodes[at].plugin == NAME;
}

auto SOUND::SCRIPT::lines(const String &node) -> Vector<String> {
  if (!executor(node)) return {};
  const String &text = GRAPH::held().nodes[GRAPH::at(node)].script;
  Vector<String> cut;
  for (Whole from = 0; from <= text.size();) {
    const Whole to = std::min(text.find(LINE, from), text.size());
    const String line = ::trimmed(text.substr(from, to - from));
    if (!line.empty()) cut.push_back(line);
    from = to + ::STEP;
  }
  return cut;
}

auto SOUND::SCRIPT::write(const String &node, const String &text) -> Flag {
  return executor(node) && GRAPH::script(node, text);
}

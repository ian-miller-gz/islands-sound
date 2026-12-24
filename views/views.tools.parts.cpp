// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <sstream>

#include "views.split.internal.hpp"
#include "views.tools.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::TOOLS::Part;

constexpr char BLANK = ' ';
constexpr STRING::Hot HINT = ".hint";
constexpr STRING::Hot GRAPH = "graph.palette";
constexpr STRING::Hot DOOR = "graph.palette.door.{}";

struct Row {
  Whole depth = 0;
  String kind = {}, id = {};
};

auto rows() -> Vector<Row> {
  const Vector<Byte> &bytes = VIEWS::SPLIT::layout();
  std::istringstream file(String(bytes.begin(), bytes.end()));
  Vector<Row> found;
  for (String line; std::getline(file, line);) {
    std::istringstream fields(line);
    Row row{.depth = line.find_first_not_of(::BLANK)};
    if (fields >> row.kind >> row.id) found.push_back(row);
  }
  return found;
}

auto fetched() -> Vector<Part> {
  Vector<Part> parts;
  Vector<Row> chain;
  for (const Row &row : ::rows()) {
    while (!chain.empty() && chain.back().depth >= row.depth) chain.pop_back();
    if (chain.empty() && row.id != VIEWS::TOOLS::HANDLE) continue;
    if (!chain.empty()) parts.push_back({row.kind, row.id, chain.back().id});
    chain.push_back(row);
  }
  return parts;
}

auto shown(GUI::Handle page, const Part &part, const Vector<String> &on)
  -> Flag {
  if (!GUI::GET::visibility(page, part.id.c_str())) return false;
  return part.parent == VIEWS::TOOLS::PALETTE ||
         std::ranges::find(on, part.parent) != on.end();
}

auto texted(GUI::Handle page, const String &id) -> Flag {
  return !id.ends_with(::HINT) &&
         !String(GUI::GET::text(page, id.c_str())).empty();
}

void built(GUI::Handle page, Vector<String> &texts) {
  for (Whole at = 0;; ++at) {
    const String id = std::format(::DOOR, at);
    if (!::texted(page, id)) return;
    texts.push_back(id);
  }
}

}  // namespace

auto SOUND::VIEWS::TOOLS::parts() -> const Vector<Part> & {
  static const Vector<Part> read = ::fetched();
  return read;
}

auto SOUND::VIEWS::TOOLS::standing(GUI::Handle page) -> Vector<String> {
  Vector<String> on, texts;
  for (const Part &part : parts()) {
    if (!::shown(page, part, on)) continue;
    on.push_back(part.id);
    if (::texted(page, part.id)) texts.push_back(part.id);
  }
  if (std::ranges::find(on, String(::GRAPH)) != on.end()) ::built(page, texts);
  return texts;
}

auto SOUND::VIEWS::TOOLS::holds(STRING::Hot id) -> Flag {
  return std::ranges::any_of(
    parts(), [&](const Part &part) { return part.id == id; });
}

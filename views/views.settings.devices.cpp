// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <island/audio.hpp>

#include "../control.hpp"
#include "../render.hpp"
#include "../text.hpp"
#include "views.letters.hpp"
#include "views.settings.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot SYSTEM = "settings.device.system";
constexpr STRING::Hot MISSING = "settings.device.missing";

template <typename Device>
auto called(const Vector<Device> &devices) -> Vector<String> {
  Vector<String> names;
  for (const Device &device : devices) names.push_back(device.name);
  return names;
}

auto outputs() -> Vector<String> {
  return ::called(::AUDIO::OUTPUT::GET::devices());
}

auto inputs() -> Vector<String> { return ::called(CONTROL::inputs()); }

void heard(const String &device) { CONTROL::choose(device); }

struct Kind {
  STRING::Hot list = "", key = "";
  auto (*devices)() -> Vector<String> = nullptr;
  void (*state)(const String &device) = nullptr;
};

constexpr Kind KINDS[] = {
  {"settings.outputs", "output", ::outputs, RENDER::VOICE::prefer},
  {"settings.inputs", "input", ::inputs, ::heard}};

String kept[std::size(::KINDS)];

auto listed(const ::Kind &kind, const String &chosen) -> Vector<String> {
  Vector<String> names = kind.devices();
  names.insert(names.begin(), String());
  if (std::ranges::find(names, chosen) == names.end()) names.push_back(chosen);
  return names;
}

auto said(const ::Kind &kind, const String &name) -> String {
  if (name.empty()) return TEXT::get(::SYSTEM);
  const Vector<String> names = kind.devices();
  const Flag stands = std::ranges::find(names, name) != names.end();
  return stands ? name : TEXT::fill(::MISSING, name);
}

void written(
  GUI::Handle page, const ::Kind &kind, const Vector<String> &names) {
  const Whole first = GUI::GET::first(page, kind.list);
  for (Whole row = 0; first + row < names.size(); ++row) {
    const String cell = std::format("{}.{}", kind.list, row);
    if (!GUI::GET::visibility(page, cell.c_str())) break;
    VIEWS::LETTERS::fit(page, cell.c_str(), ::said(kind, names[first + row]));
  }
}

void turned(GUI::Handle page, Whole at) {
  const ::Kind &kind = ::KINDS[at];
  const Vector<String> names = ::listed(kind, ::kept[at]);
  GUI::set(page, kind.list, GUI::Rows{names.size()});
  const Whole row = GUI::GET::cursor(page, kind.list);
  if (GUI::GET::selected(page, kind.list) && row < names.size()) {
    ::kept[at] = names[row];
    kind.state(::kept[at]);
    VIEWS::KEPT::put(kind.key, ::kept[at]);
  }
  const auto stands = std::ranges::find(names, ::kept[at]);
  GUI::set(page, kind.list, GUI::Cursor{Whole(stands - names.begin())});
  ::written(page, kind, names);
}

}  // namespace

void SOUND::VIEWS::AUDIO::DEVICES::settled() {
  for (Whole at = 0; at < std::size(::KINDS); ++at) {
    ::kept[at] = KEPT::get(::KINDS[at].key);
    ::KINDS[at].state(::kept[at]);
  }
}

void SOUND::VIEWS::AUDIO::DEVICES::turned(GUI::Handle page) {
  for (Whole at = 0; at < std::size(::KINDS); ++at) ::turned(page, at);
}

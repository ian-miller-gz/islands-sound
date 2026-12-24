// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <format>
#include <utility>

#include "../commands.hpp"
#include "../text.hpp"
#include "../timeline.hpp"
#include "views.ask.hpp"
#include "views.export.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;

constexpr STRING::Hot REPLACE = "export.replace";
constexpr STRING::Hot SUFFIX = ".wav";
constexpr STRING::Hot LOOPLESS = "export.note.loopless";
constexpr STRING::Hot CLIPLESS = "export.note.clipless";
constexpr STRING::Hot UNCHOSEN = "export.note.unchosen";
constexpr STRING::Hot RUNNING = "export.note.running";
constexpr STRING::Hot HEAD = "ask.export.replace.head";
constexpr STRING::Hot STANDING = "ask.export.replace.note";
constexpr STRING::Hot DOORS[] = {
  "ask.export.replace.replace", "ask.export.replace.cancel"};
Flag agreed = false, ran = false;

auto targets(const Vector<Flag> &chosen, const String &folder)
  -> Vector<String> {
  const Vector<ARRANGEMENT::Track> &tracks = TIMELINE::held().tracks;
  Vector<String> paths(tracks.size());
  Vector<String> taken;
  for (Whole track = 0; track < tracks.size() && track < chosen.size();
       ++track) {
    if (!chosen[track]) continue;
    const String name = VIEWS::EXPORT::named(taken, tracks[track].name);
    taken.push_back(name);
    paths[track] = (fs::path(folder) / (name + ::SUFFIX)).string();
  }
  return paths;
}

auto bare(const COMMANDS::EXPORTS::Form &form) -> String {
  const Span span = COMMANDS::EXPORTS::spanned(form);
  if (span.to > span.from || form.range == COMMANDS::EXPORTS::SONG) return {};
  return TEXT::get(
    form.range == COMMANDS::EXPORTS::LOOP ? ::LOOPLESS : ::CLIPLESS);
}

auto standing(const Vector<String> &paths) -> Whole {
  std::error_code slip;
  return std::ranges::count_if(paths, [&slip](const String &path) {
    return !path.empty() && fs::exists(path, slip);
  });
}

}  // namespace

auto SOUND::VIEWS::EXPORT::asked() -> Flag {
  return ::agreed = ASK::taken(::REPLACE) == 0;
}

auto SOUND::VIEWS::EXPORT::take(const Vector<Flag> &chosen) -> String {
  const COMMANDS::EXPORTS::Form form = FORM::get();
  if (const String why = ::bare(form); !why.empty()) return why;
  const Vector<String> paths = ::targets(chosen, folder());
  if (std::ranges::all_of(paths, &String::empty)) return TEXT::get(::UNCHOSEN);
  const Whole stood = ::standing(paths);
  if (stood != 0 && !std::exchange(::agreed, false)) {
    ASK::raise(
      ::REPLACE, {TEXT::get(::HEAD),
                  TEXT::fill(::STANDING, stood),
                  {::DOORS[0], ::DOORS[1]},
                  true});
    return "";
  }
  if (!COMMANDS::EXPORTS::begin(paths, form)) return TEXT::get(::RUNNING);
  return COMMANDS::EXPORTS::running() ? COMMANDS::EXPORTS::progress()
                                      : COMMANDS::EXPORTS::told();
}

auto SOUND::VIEWS::EXPORT::running(
  GUI::Handle page, STRING::Hot note, STRING::Hot cancel) -> Flag {
  const Flag runs = COMMANDS::EXPORTS::running();
  if (runs && GUI::GET::clicked(page, cancel)) COMMANDS::EXPORTS::cancel();
  if (runs) GUI::set(page, note, GUI::Text{COMMANDS::EXPORTS::progress()});
  if (!runs && std::exchange(::ran, false))
    GUI::set(page, note, GUI::Text{COMMANDS::EXPORTS::told()});
  ::ran = ::ran || runs;
  return runs;
}

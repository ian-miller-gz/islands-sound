// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../commands.hpp"
#include "params.panels.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot HEAD = "head";

auto said(const RACK::Band &band) -> String {
  String run = band.dress == nullptr ? String(::HEAD) : String(band.dress);
  if (band.opens) run += std::format(" \"{}\"", band.title);
  for (const Whole row : band.cells) run += std::format(" {}", row);
  return run;
}

}  // namespace

void SOUND::VIEWS::RACK::panels(SHELL::Session &session) {
  const Plan plan = planned(VIEWS::document());
  session.print(std::format(
    "panels bands {} abreast {} gutter {}", plan.bands.size(), plan.abreast,
    plan.gutter > 0.0f ? "stands" : "none"));
  for (Whole band = 0; band < plan.bands.size(); ++band)
    session.print(std::format("band {} {}", band, ::said(plan.bands[band])));
}

void SOUND::VIEWS::RACK::abreast(SHELL::Session &session) {
  if (!COMMANDS::numbered(session, 1)) return;
  if (session.arguments.size() > 1)
    pin(COMMANDS::counted(session.arguments[1]));
  session.print(std::format("abreast {}", planned(VIEWS::document()).abreast));
}

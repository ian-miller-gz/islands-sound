// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.automate.hpp"
#include "params.menu.hpp"
#include "params.paced.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

auto driven(Whole row) -> Address {
  const Vector<RACK::Row> rows = RACK::rows();
  if (row >= rows.size() || RACK::head(rows[row])) return {};
  if (RACK::paced(rows[row])) return {};
  return rows[row];
}

}  // namespace

auto SOUND::VIEWS::RACK::AUTOMATED::offered(Whole row) -> Flag {
  return VIEWS::AUTOMATE::offered(::driven(row));
}

auto SOUND::VIEWS::RACK::AUTOMATED::standing(Whole row) -> Flag {
  return VIEWS::AUTOMATE::standing(::driven(row));
}

void SOUND::VIEWS::RACK::AUTOMATED::open(Whole row) {
  VIEWS::AUTOMATE::open(::driven(row));
}

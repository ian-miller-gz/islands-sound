// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.automate.hpp"

namespace SOUND::VIEWS::AUTOMATE {

struct Row {
  String text;
  Address address;
  Flag head = false;
};

auto listed(Whole track, Whole lane) -> Vector<Row>;

}  // namespace SOUND::VIEWS::AUTOMATE

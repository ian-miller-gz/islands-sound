// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "graph.browse.internal.hpp"

namespace SOUND::VIEWS::WIRED::BROWSE {

constexpr STRING::Hot FAVOURITES = "favourites";

auto favoured(const String &filing, Vector<Offer> rows) -> Vector<Offer>;

void favouring(GUI::Handle page, const Vector<Offer> &rows);

}  // namespace SOUND::VIEWS::WIRED::BROWSE

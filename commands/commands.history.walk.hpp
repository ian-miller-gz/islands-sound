// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../history.hpp"

namespace SOUND::COMMANDS::WALK {

void placed(const Vector<Placement> &spans);
void lifted(const Vector<Placement> &spans);

void spanned(const Edit &edit, Flag back);

void relaid(const Edit &edit, Flag back);

void driven(const Edit &edit, Flag back);

auto carries(const Edit &edit, const Change &change) -> Flag;

void wired(const Vector<Wire> &wires);
void cut(const Vector<Wire> &wires);

void unwired(const Vector<Wire> &wires);

void tightened(const Edit &edit);

void slackened(const Edit &edit);

void strung(const Edit &edit);

void restored(const Edit &edit);

void mapped(const Edit &edit);

void called(const Edit &edit);

}  // namespace SOUND::COMMANDS::WALK

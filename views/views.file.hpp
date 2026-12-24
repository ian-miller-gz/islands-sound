// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../session.hpp"

namespace SOUND::VIEWS::FILE {

enum Intent : Whole { NOTHING, FRESH, OPEN, QUIT, FOUND };

void ask(Intent intent, const String &name = String());

auto asking() -> Flag;

void guard(Flag saved);

void save();

void sheet(Flag on);
auto sheeted() -> Flag;

auto shelved() -> Flag;
auto listed() -> Whole;

void import();
void imported();

namespace SONG {

void found();
void leave();

void frame();

}  // namespace SONG

auto asked() -> Flag;

void shelve();
void shelf();

void retitle(const String &name);
auto retitled() -> Flag;

void rowed(const Vector<String> &names);

void relisted(const String &note);

void named();

auto trimmed(const String &name) -> String;

auto fitted(const String &name, Whole longest) -> String;

}  // namespace SOUND::VIEWS::FILE

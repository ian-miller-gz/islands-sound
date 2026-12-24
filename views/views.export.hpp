// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../commands.hpp"
#include "views.hpp"

namespace SOUND::VIEWS::EXPORT {

auto folder() -> String;
void keep(const String &folder);

auto kept(const String &field) -> String;
void keep(const String &field, const String &value);

auto foldered(GUI::Handle page) -> Flag;

using Chosen = Vector<TIMELINE::Placed> (*)();
void offer(Chosen chosen);

namespace FORM {

auto put(const String &name, const String &value) -> Flag;

auto get() -> COMMANDS::EXPORTS::Form;

void opened();

auto turned(GUI::Handle page) -> Flag;

}  // namespace FORM

void opened(GUI::Handle page);
void listed(GUI::Handle page);
auto toggled(GUI::Handle page) -> Flag;
auto chosen() -> const Vector<Flag> &;

auto plain(String name) -> String;

auto named(const Vector<String> &taken, const String &track) -> String;

auto take(const Vector<Flag> &chosen) -> String;

auto running(GUI::Handle page, STRING::Hot note, STRING::Hot cancel) -> Flag;

auto asked() -> Flag;

}  // namespace SOUND::VIEWS::EXPORT

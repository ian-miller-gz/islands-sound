// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <format>
#include <string>

#include "../../control.hpp"
#include "../../text.hpp"
#include "params.internal.hpp"
#include "params.kept.hpp"
#include "params.listen.hpp"
#include "params.map.hpp"
#include "params.unheard.hpp"

namespace {
using namespace SOUND;

constexpr STRING::Hot CC = "params.rows.bound.cc";
constexpr STRING::Hot DEVICE = "device";
constexpr STRING::Hot MUTED = "muted";
constexpr STRING::Hot LISTENING = "listening";
constexpr STRING::Hot WAITING = "waiting";
constexpr auto WORN = std::to_array<STRING::Hot>({MUTED, WAITING});
constexpr auto MODES =
  std::to_array<STRING::Hot>({"pickup caught", "pickup waiting"});

auto waiting(const VIEWS::RACK::Row &row) -> Flag {
  const Float present = VIEWS::RACK::held(row);
  const Float step =
    CONTROL::MAP::stepped(VIEWS::RACK::described(row), present);
  return CONTROL::MAP::waiting(VIEWS::RACK::addressed(row), present, step);
}

auto heard(const CONTROL::MAP::Binding &binding) -> String {
  const String channel = binding.channel == NONE
                           ? String(MIDIIN::ANY)
                           : std::to_string(binding.channel);
  if (binding.device.empty()) return channel;
  return std::format("{} {} {}", channel, ::DEVICE, binding.device);
}

auto mode(const CONTROL::MAP::Binding &binding) -> String {
  if (!binding.pickup) return {};
  const Address &address = binding.address;
  return std::format(
    " {}", ::MODES[::waiting({address.node, address.parameter})]);
}

}  // namespace

auto SOUND::VIEWS::RACK::addressed(const Row &row) -> Address {
  return {.node = row.node, .parameter = row.parameter};
}

auto SOUND::VIEWS::RACK::listening(const Row &row) -> Flag {
  const Address listen = CONTROL::MAP::listening();
  return !listen.node.empty() && listen.node == row.node &&
         listen.parameter == row.parameter;
}

void SOUND::VIEWS::RACK::bound(
  GUI::Handle page, const String &cell, const Row &row) {
  const String id = cell + "." + BOUND;
  const Whole number = CONTROL::MAP::bound(addressed(row)).number;
  const Flag listened = listening(row);
  GUI::set(page, id.c_str(), GUI::Visibility{listened || number != NONE});
  if (!listened && number == NONE) return;
  GUI::set(
    page, id.c_str(),
    GUI::Style{listened ? ::LISTENING : ::WORN[::waiting(row)]});
  GUI::set(
    page, id.c_str(),
    GUI::Text{
      listened ? TEXT::get(::CC)
               : std::format("{} {}", TEXT::get(::CC), number)});
}

void SOUND::VIEWS::RACK::bound(SHELL::Session &session) {
  for (const CONTROL::MAP::Binding &binding : CONTROL::MAP::held())
    session.print(
      std::format(
        "bound {} {} cc {} channel {}{}", binding.address.node,
        binding.address.parameter, binding.number, ::heard(binding),
        ::mode(binding)));
  unheard(session);
  skipped(session);
  const Address listen = CONTROL::MAP::listening();
  if (!listen.node.empty())
    session.print(
      std::format("listening {} {}", listen.node, listen.parameter));
  noticed(session);
  mapped(session);
}

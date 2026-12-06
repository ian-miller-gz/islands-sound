// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../control.hpp"
#include "params.unheard.hpp"

namespace {
using namespace SOUND;
using CONTROL::MAP::Binding;
using CONTROL::MAP::Ear;

auto carries(const Binding &binding) -> Flag {
  return std::ranges::any_of(
    CONTROL::MAP::GET::ears(binding.address.node),
    [&](const Ear &ear) { return ear.device == binding.device; });
}

}  // namespace

auto SOUND::VIEWS::RACK::deaf(const Row &row) -> Flag {
  return CONTROL::MAP::GET::ears(row.node).empty();
}

auto SOUND::VIEWS::RACK::orphaned(const Binding &binding) -> Flag {
  if (binding.device.empty()) return deaf({binding.address.node});
  return !::carries(binding);
}

void SOUND::VIEWS::RACK::unheard(SHELL::Session &session) {
  for (const Binding &binding : CONTROL::MAP::held())
    if (orphaned(binding))
      session.print(std::format(
        "unheard {} {}", binding.address.node, binding.address.parameter));
}

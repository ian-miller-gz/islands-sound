// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../control.hpp"
#include "../views.hpp"

namespace SOUND::VIEWS::RACK {

using Row = Address;

struct Standing {
  AUDIO::PLUGIN::Control published;
  CONTROL::MAP::Binding binding;
  Float value = 0.0f;
  String said;
  Flag paced = false;
};

auto aimed() -> String;
auto rows() -> Vector<Row>;

auto head(const Row &row) -> Flag;
auto headed(const Row &row) -> String;
auto titled(const Row &row) -> String;
auto named(const Row &row) -> String;
auto stated(const Row &row) -> String;

auto described(const Row &row) -> AUDIO::PLUGIN::Control;
auto read(const Row &row) -> Standing;

auto listening(const Row &row) -> Flag;

}  // namespace SOUND::VIEWS::RACK

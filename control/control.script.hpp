// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "control.hpp"

namespace SOUND::CONTROL::SCRIPT {

constexpr STRING::Hot TIER = "script";
void hold(const Address &address, Float value);
auto holding(const Address &address) -> Flag;
auto held(const Address &address) -> Float;
auto holds() -> Vector<Address>;
void release(const Address &address);
auto release() -> Vector<Address>;
auto under(const Address &address, const Offer &offer) -> Sounded;

}  // namespace SOUND::CONTROL::SCRIPT

namespace SOUND::CONTROL {
auto superseded(const Address &address) -> Flag;
}  // namespace SOUND::CONTROL

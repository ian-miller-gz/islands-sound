// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>
#include <threads/shared.hpp>

#include "inventory.hpp"

namespace SOUND::INVENTORY {

auto held() -> const Inventory &;

auto counted() -> Whole;

auto stirred(Whole stock) -> Whole;

auto edited(Whole stock) -> Whole;

auto part(const String &path) -> String;

auto touched() -> const Touched &;

void settled();

void derived(Whole stock, Whole mark);

auto landed() -> Whole;

auto length(const Stock &stock) -> Whole;

auto carried(const Stock &stock) -> Whole;

auto length(Whole stock, Whole length) -> Flag;

void adopt(const Inventory &pool);

auto refuses(Whole kind) -> STRING::Hot;

auto add(const String &name, Whole kind) -> Whole;

auto score(Whole stock, const Score &content) -> Flag;

auto content(Whole stock, const Stock &clip) -> Flag;

auto take(Whole stock, const String &path) -> STRING::Hot;

auto bring(const String &name, const String &path, Whole &stock) -> STRING::Hot;

struct Heard {
  Whole channels = 0, rate = 0, frames = 0;
  STRING::Hot refusal = "";
  Whole stands = 0;
  Flag rough = false;
};

auto heard(const String &path) -> Heard;

auto aim(Whole stock, const Address &address) -> Flag;

auto plot(Whole stock, const Point &point) -> Flag;

auto turn(Whole stock, const Turn &move) -> Flag;
auto choose(Whole stock, const Choice &choice) -> Flag;

auto erase(Whole stock, Whole row) -> Flag;

auto shape(Whole stock, Whole row, Whole shape) -> Flag;

auto shape(Whole stock, Whole row) -> Whole;

auto bend(Whole stock, Whole row, Float bend) -> Flag;

auto take(Whole stock, Samples lanes) -> STRING::Hot;

auto opened(
  const String &path, Take &take, const THREADS::Shared<Flag> *halt = nullptr)
  -> STRING::Hot;

auto postponed(Whole stock) -> STRING::Hot;

auto arrived(const Take &take) -> Vector<Whole>;

auto missing(Whole stock) -> Flag;

auto found(Whole stock, const String &path) -> STRING::Hot;

enum class Refusal { NONE, LONG, FULL, BARRED };

struct Housed {
  Whole lost = 0;
  Vector<String> left, missed;
  Refusal why = Refusal::NONE;
  String barred;
};

auto house(const String &session, Flag follow = false) -> Housed;

void swept();

void swept(const String &folder);

auto loose() -> Whole;

namespace HOUSING {

void tend();

auto owed(const String &session) -> Flag;

void wait();

void close();

}  // namespace HOUSING

auto owned(const String &path) -> Flag;

auto housed(const String &path) -> Flag;

namespace RIFF {

constexpr Whole SHALLOW = 16, DEEP = 24, EXACT = 32;

constexpr std::uint64_t LARGEST = std::uint64_t(1) << 34;

auto write(
  const String &path, Whole rate, const Vector<Vector<Float>> &lanes,
  Whole depth = SHALLOW, Flag (*halted)() = nullptr) -> Flag;

void rated(Vector<Vector<Float>> &lanes, Whole rate);

auto clipped(const Vector<Vector<Float>> &lanes) -> Whole;

auto silent(const Vector<Vector<Float>> &lanes) -> Flag;

}  // namespace RIFF

void close();

}  // namespace SOUND::INVENTORY

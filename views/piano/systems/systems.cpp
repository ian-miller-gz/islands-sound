// SPDX-License-Identifier: AGPL-3.0-or-later
#include "systems.hpp"

#include <algorithm>
#include <utility>

#include "../piano.rows.hpp"
#include "../sheet/sheet.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SHEET = SOUND::VIEWS::ROLL::SHEET;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Float ORIGIN = 0.0f;

struct Drawing {
  Float deep = 0.0f, density = 0.0f;
  Flag papered = false;
  Whole made = 0;
  auto operator==(const Drawing &) const -> Bool = default;
};

struct Table {
  Vector<SYSTEMS::System> systems;
  Drawing drawing;
};

VIEWS::Sided<Table> tables;

auto drawing() -> Drawing {
  if (ROLL::papered())
    return {::ORIGIN, ::ORIGIN, true, SHEET::GET::sheet().made};
  return {ROLL::ROWS::deep(), ROLL::GET::density()};
}

auto lined(const Drawing &drawing) -> Vector<SYSTEMS::System> {
  return {{0, NONE, ::ORIGIN, drawing.deep, ROLL::across(ROLL::REACH)}};
}

auto stacked(const SHEET::Sheet &sheet) -> Vector<SYSTEMS::System> {
  Vector<SYSTEMS::System> table;
  for (const SHEET::Row &row : sheet.rows) {
    const SHEET::Bar &last = sheet.bars[row.last - 1];
    table.push_back(
      {sheet.bars[row.first].at, last.at + last.length, row.top, row.deep,
       sheet.source.wide, row.north, row.size});
  }
  return table;
}

void relaid(Table &table, const Drawing &drawing) {
  table.systems =
    drawing.papered ? ::stacked(SHEET::GET::sheet()) : ::lined(drawing);
  table.drawing = drawing;
}

}  // namespace

void SOUND::VIEWS::ROLL::SYSTEMS::laid() {
  Table &table = ::tables();
  if (papered()) SHEET::engrave();
  const Drawing now = ::drawing();
  if (!table.systems.empty() && now == table.drawing) return void(regained());
  const Flag stood = !table.systems.empty();
  const Rest rest =
    stood ? rested(table.systems, table.drawing.papered) : Rest{};
  ::relaid(table, now);
  if (!regained() && stood && now.papered) rested(table.systems, rest);
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::systems() -> const Vector<System> & {
  Table &table = ::tables();
  const Drawing now = ::drawing();
  if (table.systems.empty() || !(table.drawing == now)) ::relaid(table, now);
  return table.systems;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::held(Float y) -> Whole {
  const Vector<System> &table = systems();
  const auto next = std::ranges::upper_bound(table, y, {}, &System::north);
  return next == table.begin() ? 0 : Whole(next - table.begin()) - 1;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::deep() -> Float {
  const System &last = systems().back();
  return last.north + last.deep;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::wrapped() -> Flag { return papered(); }

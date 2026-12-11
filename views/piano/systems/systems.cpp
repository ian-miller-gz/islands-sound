// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../piano.internal.hpp"
#include "../piano.modes.hpp"
#include "../piano.rows.hpp"
#include "systems.hpp"

namespace {
using namespace SOUND;
namespace ROLL = SOUND::VIEWS::ROLL;
namespace SYSTEMS = SOUND::VIEWS::ROLL::SYSTEMS;

constexpr Whole SINGLE = 1;

struct Drawing {
  Float deep = 0.0f, density = 0.0f;
  Flag staffed = false, pitched = false;
  auto operator==(const Drawing &) const -> Bool = default;
};

struct Table {
  Vector<SYSTEMS::System> systems;
  SYSTEMS::Page page;
};

VIEWS::Sided<Table> tables;

auto drawing() -> Drawing {
  return {
    ROLL::ROWS::deep(), ROLL::GET::density(), ROLL::GET::staffed(),
    ROLL::GET::pitched()};
}

auto drawn(const SYSTEMS::Page &page) -> Drawing {
  return {page.deep, page.density, page.staffed, page.pitched};
}

}  // namespace

void SOUND::VIEWS::ROLL::SYSTEMS::laid() {
  Table &table = ::tables();
  Page page = paged();
  if (!table.systems.empty() && page == table.page) return;
  table.systems = broken(page);
  table.page = std::move(page);
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::systems() -> const Vector<System> & {
  const Table &table = ::tables();
  if (table.systems.empty() || !(::drawn(table.page) == ::drawing())) laid();
  return ::tables().systems;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::held(Float y) -> Whole {
  const Vector<System> &table = systems();
  Whole held = 0;
  for (Whole system = 1; system < table.size(); ++system)
    if (table[system].top <= y) held = system;
  return held;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::deep() -> Float {
  const System &last = systems().back();
  return last.top + last.deep;
}

auto SOUND::VIEWS::ROLL::SYSTEMS::GET::wrapped() -> Flag {
  return systems().size() > ::SINGLE;
}

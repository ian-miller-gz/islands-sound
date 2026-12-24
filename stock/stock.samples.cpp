// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <threads/shared.hpp>

#include "stock.samples.hpp"

struct SOUND::Samples::Shelf {
  Held lanes;
  Whole mark = 0;
  THREADS::Shared<Whole> copies{1};
};

namespace {
THREADS::Shared<Whole> marked{0};

auto next() -> Whole { return ::marked.fetch_add(1) + 1; }

}  // namespace

SOUND::Samples::Samples(Held lanes)
    : shelf(new Shelf{.lanes = std::move(lanes), .mark = ::next()}),
      held(&shelf->lanes) {}

SOUND::Samples::Samples(const Samples &other)
    : shelf(other.shelf), held(other.held) {
  if (shelf != nullptr) shelf->copies.fetch_add(1);
}

SOUND::Samples::Samples(Samples &&other) noexcept
    : shelf(std::exchange(other.shelf, nullptr)),
      held(std::exchange(other.held, nullptr)) {}

auto SOUND::Samples::operator=(Samples other) noexcept -> Samples & {
  std::swap(shelf, other.shelf);
  std::swap(held, other.held);
  return *this;
}

SOUND::Samples::~Samples() {
  if (shelf != nullptr && shelf->copies.fetch_sub(1) == 1) delete shelf;
}

auto SOUND::Samples::mark() const -> Whole {
  return shelf == nullptr ? 0 : shelf->mark;
}

auto SOUND::Samples::own() -> Held & {
  if (shelf == nullptr || shelf->copies.load() > 1) *this = Samples(sounds());
  shelf->mark = ::next();
  return shelf->lanes;
}

void SOUND::Samples::push_back(Vector<Float> lane) {
  own().push_back(std::move(lane));
}

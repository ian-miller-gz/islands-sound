// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace SOUND {

struct Samples {
  using Held = Vector<Vector<Float>>;

  Samples() = default;
  Samples(Held lanes);
  Samples(const Samples &other);
  Samples(Samples &&other) noexcept;
  auto operator=(Samples other) noexcept -> Samples &;
  ~Samples();

  operator const Held &() const { return sounds(); }

  auto operator[](Whole lane) const -> const Vector<Float> & {
    return sounds()[lane];
  }
  auto begin() const { return sounds().begin(); }
  auto end() const { return sounds().end(); }
  auto front() const -> const Vector<Float> & { return sounds().front(); }
  auto size() const -> Whole { return sounds().size(); }
  auto empty() const -> Flag { return sounds().empty(); }

  auto mark() const -> Whole;

  auto same(const Samples &other) const -> Flag { return held == other.held; }

  auto own() -> Held &;

  void push_back(Vector<Float> lane);

 private:
  struct Shelf;

  auto sounds() const -> const Held & {
    static const Held none;
    return held == nullptr ? none : *held;
  }

  Shelf *shelf = nullptr;
  const Held *held = nullptr;
};

struct Excerpt {
  Samples lanes;
  Whole at = 0, from = 0, frames = 0;
  Whole entry = 0;
};

}  // namespace SOUND

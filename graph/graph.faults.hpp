// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

#include "../counted.hpp"

namespace SOUND::GRAPH {

struct Stand;

namespace FAULTS {

namespace COUNT {

void carried(Stand &stand);
void edited();
void handed();
void dropped(Whole events);
void taken(Whole events);

}  // namespace COUNT

inline void carried(Stand &stand) {
  if (COUNTED) COUNT::carried(stand);
}
inline void handed() {
  if (COUNTED) COUNT::handed();
}
inline void dropped(Whole events) {
  if (COUNTED) COUNT::dropped(events);
}
inline void taken(Whole events) {
  if (COUNTED) COUNT::taken(events);
}

}  // namespace FAULTS

}  // namespace SOUND::GRAPH

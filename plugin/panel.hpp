// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include <cartridge/plugin.hpp>

namespace SOUND::PLUGIN::PANEL {

struct Panel {
  STRING::Hot title = "";
  STRING::Hot dress = "";
  Whole abreast = 0;
};

struct Run {
  Panel panel;
  Whole rows = 0;
};

inline constexpr Panel PLAIN = {"Controls", "panelplain"};
inline constexpr Panel PITCH = {"Pitch", "panelpitch"};
inline constexpr Panel OSCILLATOR = {"Oscillator", "paneloscillator"};
inline constexpr Panel MIXER = {"Mixer", "panelmixer"};
inline constexpr Panel FILTER = {"Filter", "panelfilter"};
inline constexpr Panel ENVELOPE = {"Envelope", "panelenvelope", 4};
inline constexpr Panel LFO = {"LFO", "panellfo"};
inline constexpr Panel VOICING = {"Voicing", "panelvoicing"};
inline constexpr Panel EFFECT = {"Effect", "paneleffect"};
inline constexpr Panel DRUM = {"Drum", "paneldrum"};
inline constexpr Panel VELOCITY = {"Velocity", "panelvelocity"};
inline constexpr Panel OUTPUT = {"Output", "paneloutput"};

constexpr auto titled(Panel panel, STRING::Hot title) -> Panel {
  panel.title = title;
  return panel;
}

constexpr auto counted(std::span<const Run> runs) -> Whole {
  Whole sum = 0;
  for (const Run &run : runs) sum += run.rows;
  return sum;
}

}  // namespace SOUND::PLUGIN::PANEL

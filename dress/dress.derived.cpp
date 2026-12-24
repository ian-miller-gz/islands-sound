// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dress.scale.hpp"

auto SOUND::DRESS::derived(GUI::Theme shade, const Choice &choice)
  -> Vector<GUI::Dye> {
  if (choice == resting(shade)) return {};
  const Sheet &standing = sheet(shade);
  const Scale scale = scaled(shade, choice);
  Vector<GFX::Color> worn;
  worn.reserve(standing.rows.size());
  for (const Row &row : standing.rows)
    worn.push_back(inked(scale, standing, row));
  Vector<GUI::Dye> dyes;
  dyes.reserve(standing.rows.size());
  for (Whole seat = 0; seat < standing.rows.size(); ++seat) {
    const Row &row = standing.rows[seat];
    GFX::Color color = worn[seat];
    color.a = row.color.a;
    if (row.color.a > 0.0f && row.color.a < 1.0f)
      color.a = veiled(scale, standing, row, worn[seat], worn);
    dyes.push_back({row.style, row.key, color});
  }
  return dyes;
}

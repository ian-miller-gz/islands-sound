// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <cstdlib>

#include "stage.internal.hpp"

namespace {
using namespace SOUND;

struct Side {
  char letter;
  Float sign;
};

constexpr Side SIDES[] = {{'L', -1.0f}, {'R', 1.0f}};

auto tidied(const String &run) -> String {
  String tidy;
  for (const char letter : run)
    if (std::isspace(static_cast<unsigned char>(letter)) == 0)
      tidy += char(std::toupper(static_cast<unsigned char>(letter)));
  return tidy;
}

auto sided(const String &run, Float &value) -> Flag {
  for (const ::Side &side : ::SIDES) {
    String rest = run;
    if (std::erase(rest, side.letter) != 1) continue;
    char *end = nullptr;
    const Float share = std::strtof(rest.c_str(), &end);
    if (*end != '\0') return false;
    const Float far = rest.empty() ? STAGE::RIGHT : std::abs(share);
    value = STAGE::clamped(STAGE::PAN, side.sign * far);
    return true;
  }
  return false;
}

}  // namespace

auto SOUND::STAGE::read(Whole parameter, const String &run, Float &value)
  -> Flag {
  const String tidy = ::tidied(run);
  const Flag volume = parameter == VOLUME;
  if (tidy == ::tidied(spoken(parameter, volume ? SILENT : CENTRE))) {
    value = volume ? SILENT : CENTRE;
    return true;
  }
  return !volume && ::sided(tidy, value);
}

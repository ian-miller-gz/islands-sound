// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../score.hpp"

namespace SOUND::JOURNAL {

struct Run {
  Whole source = 0, at = 0;
  Vector<Vector<Float>> lanes;
};

struct Stroke {
  Whole arrived = 0, kind = 0, first = 0, second = 0;
};

struct Sound {
  Vector<Vector<Float>> heard;
  Vector<Run> mixed;
};

struct Document {
  String session;
  Whole at = 0;
  String head;
  Vector<String> entries;
  Vector<Stroke> strokes;
  Sound sound;
};

}  // namespace SOUND::JOURNAL

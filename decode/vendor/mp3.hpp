// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#pragma GCC system_header

#define DR_MP3_IMPLEMENTATION
#define DR_MP3_NO_STDIO
#define DR_MP3_NO_WCHAR
#define DR_MP3_NO_SIMD
#define DR_MP3_ONLY_MP3
#define DR_MP3_FLOAT_OUTPUT
#define DRMP3_API static
#define DRMP3_PRIVATE static
#include "dr_mp3.h"

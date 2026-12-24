// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#pragma GCC system_header

#define DR_FLAC_IMPLEMENTATION
#define DR_FLAC_NO_STDIO
#define DR_FLAC_NO_WCHAR
#define DR_FLAC_NO_OGG
#define DRFLAC_API static
#define DRFLAC_PRIVATE static
#include "dr_flac.h"

// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#pragma GCC system_header

#define STB_VORBIS_NO_STDIO
#define STB_VORBIS_NO_PUSHDATA_API
#define STB_VORBIS_NO_INTEGER_CONVERSION
#define STB_VORBIS_NO_COMMENTS
#define STB_VORBIS_MAX_CHANNELS 8
#include "stb_vorbis.c"

#undef L
#undef C
#undef R

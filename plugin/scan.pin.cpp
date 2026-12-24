// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge/selection.hpp>

#include "scan.internal.hpp"

#if SR_CARTRIDGE != SR_NONE

auto SOUND::PLUGIN::SCAN::pin() -> Flag { return true; }

#elif SR_PLATFORM == SR_WINDOWS
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace {
constexpr DWORD HOW =
  GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS;
}  // namespace

auto SOUND::PLUGIN::SCAN::pin() -> Flag {
  HMODULE module = nullptr;
  return GetModuleHandleExW(HOW, reinterpret_cast<LPCWSTR>(&pin), &module) != 0;
}

#else
#include <dlfcn.h>

namespace {
constexpr int HOW = RTLD_NOW | RTLD_NOLOAD | RTLD_NODELETE;
}  // namespace

auto SOUND::PLUGIN::SCAN::pin() -> Flag {
  Dl_info about{};
  if (dladdr(reinterpret_cast<void *>(&pin), &about) == 0) return false;
  return dlopen(about.dli_fname, HOW) != nullptr;
}

#endif

// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#include "journal.disk.hpp"

#if SR_PLATFORM == SR_WINDOWS
#include <cerrno>
#include <fcntl.h>
#include <filesystem>
#include <io.h>
#include <share.h>
#include <sys/stat.h>

namespace SOUND::JOURNAL::DISK {
namespace {

constexpr Whole CHUNK = Whole(1) << 20;

auto refused() -> Outcome {
  return errno == ENOSPC ? Outcome::FULL : Outcome::BARRED;
}

auto wide(const String &path) -> std::filesystem::path {
  return std::filesystem::path(path);
}

}  // namespace

auto open(const String &path, Outcome &outcome) -> Handle {
  Handle handle = NONE;
  const errno_t slip = ::_wsopen_s(
    &handle, wide(path).c_str(), _O_CREAT | _O_EXCL | _O_RDWR | _O_BINARY,
    _SH_DENYWR, _S_IREAD | _S_IWRITE);
  errno = slip;
  outcome = slip != 0 ? refused() : Outcome::WELL;
  return slip != 0 ? NONE : handle;
}

auto write(Handle handle, const Vector<Byte> &bytes) -> Outcome {
  Whole done = 0;
  while (done < bytes.size()) {
    const Whole left = bytes.size() - done;
    const int took = ::_write(
      handle, bytes.data() + done, unsigned(left < CHUNK ? left : CHUNK));
    if (took <= 0) return refused();
    done += Whole(took);
  }
  return Outcome::WELL;
}

void cut(Handle handle, Whole size) {
  if (::_chsize_s(handle, static_cast<__int64>(size)) == 0)
    ::_lseeki64(handle, static_cast<__int64>(size), SEEK_SET);
}

void sync(Handle handle) { ::_commit(handle); }

void close(Handle handle) { ::_close(handle); }

auto secured(const String &path) -> Flag {
  Handle handle = NONE;
  if (
    ::_wsopen_s(
      &handle, wide(path).c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, 0) != 0)
    return false;
  const Flag well = ::_commit(handle) == 0;
  ::_close(handle);
  return well;
}

auto held(const String &path) -> Flag {
  Handle handle = NONE;
  if (
    ::_wsopen_s(
      &handle, wide(path).c_str(), _O_RDWR | _O_BINARY, _SH_DENYNO, 0) != 0)
    return true;
  ::_close(handle);
  return false;
}

}  // namespace SOUND::JOURNAL::DISK
#endif

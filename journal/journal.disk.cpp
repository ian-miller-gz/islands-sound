// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/selection.hpp>

#include "journal.disk.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>

namespace SOUND::JOURNAL::DISK {
namespace {

constexpr mode_t MODE = 0600;

auto refused() -> Outcome {
  return errno == ENOSPC || errno == EDQUOT ? Outcome::FULL : Outcome::BARRED;
}

}  // namespace

auto open(const String &path, Outcome &outcome) -> Handle {
  const Handle handle =
    ::open(path.c_str(), O_CREAT | O_EXCL | O_RDWR | O_CLOEXEC, MODE);
  outcome = handle == NONE ? refused() : Outcome::WELL;
  if (handle != NONE) ::flock(handle, LOCK_EX | LOCK_NB);
  return handle;
}

auto write(Handle handle, const Vector<Byte> &bytes) -> Outcome {
  Whole done = 0;
  while (done < bytes.size()) {
    const ssize_t took =
      ::write(handle, bytes.data() + done, bytes.size() - done);
    if (took < 0 && errno == EINTR) continue;
    if (took <= 0) return refused();
    done += Whole(took);
  }
  return Outcome::WELL;
}

void cut(Handle handle, Whole size) {
  if (::ftruncate(handle, off_t(size)) == 0)
    ::lseek(handle, off_t(size), SEEK_SET);
}

void sync(Handle handle) { ::fsync(handle); }

void close(Handle handle) { ::close(handle); }

auto secured(const String &path) -> Flag {
  const Handle handle = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
  if (handle == NONE) return false;
  const Flag well = ::fsync(handle) == 0 || errno == EINVAL || errno == ENOSYS;
  ::close(handle);
  return well;
}

auto held(const String &path) -> Flag {
  const Handle handle = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
  if (handle == NONE) return false;
  const Flag taken = ::flock(handle, LOCK_SH | LOCK_NB) != 0;
  ::close(handle);
  return taken;
}

}  // namespace SOUND::JOURNAL::DISK
#endif

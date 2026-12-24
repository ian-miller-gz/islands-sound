// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <logger.hpp>

#include "cache.internal.hpp"

namespace {
using namespace SOUND;
using CACHE::Bits;
using CACHE::Job;

constexpr STRING::Hot CATEGORY = "~/sound/cache";
constexpr STRING::Hot REFUSED =
  "stretched audio is not kept: cannot write to {}";

void counted() {
  Bits used = 0;
  const Vector<CACHE::Kept> files = CACHE::kept();
  for (const CACHE::Kept &file : files) used += file.size;
  CACHE::counts().used.store(used);
  CACHE::counts().files.store(files.size());
}

void wrote(const Job &job, const THREADS::Shared<Flag> &halted) {
  if (CACHE::GET::limit() == 0) return;
  std::error_code slip;
  std::filesystem::create_directories(CACHE::home(), slip);
  if (!slip && !CACHE::roomy(CACHE::weight(job.lanes))) return;
  if (!slip && CACHE::written(job.key, job.lanes, job.run, halted))
    return void(CACHE::counts().written.fetch_add(1));
  if (halted.load() || CACHE::counts().refused.exchange(true)) return;
  LOGGER::get(::CATEGORY)
    .warn(std::format(::REFUSED, CACHE::home().generic_string()));
}

}  // namespace

void SOUND::CACHE::worked(const Job &job, const THREADS::Shared<Flag> &halted) {
  if (job.act == Act::WRITE) ::wrote(job, halted);
  if (job.act == Act::EMPTY) emptied();
  if (job.act == Act::COUNT) {
    swept();
    roomy(0);
  }
  ::counted();
}

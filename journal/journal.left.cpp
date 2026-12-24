// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <format>

#include <common/platform/paths.hpp>

#include "journal.internal.hpp"

namespace {
using namespace SOUND;
namespace fs = std::filesystem;

constexpr STRING::Hot LEAF = "/islands/journals";
constexpr STRING::Hot UNNAMED = "unnamed";
constexpr STRING::Hot SUFFIX = ".take";
constexpr Whole STEM = 40;

Whole minted = 0;

auto plain(Char letter) -> Char {
  const Flag kept = (letter >= 'a' && letter <= 'z') ||
                    (letter >= 'A' && letter <= 'Z') ||
                    (letter >= '0' && letter <= '9') || letter == '-';
  return kept ? letter : '_';
}

auto stem(const String &session) -> String {
  String text = session.empty() ? String(::UNNAMED) : session;
  std::ranges::transform(text, text.begin(), ::plain);
  return text.substr(0, ::STEM);
}

auto stamped(const String &path) -> String {
  const Whole seat = path.find('.', path.rfind('/') + 1);
  return seat == String::npos ? path : path.substr(seat);
}

}  // namespace

auto SOUND::JOURNAL::home(STRING::Hot leaf) -> String {
  const String data = COMMON::PLATFORM::data();
  std::error_code slip;
  const String root =
    data.empty() ? fs::temp_directory_path(slip).string() : data;
  return root + leaf;
}

auto SOUND::JOURNAL::berth(const String &session) -> String {
  using namespace std::chrono;
  const auto now = system_clock::now().time_since_epoch();
  const Whole stamp = Whole(duration_cast<milliseconds>(now).count());
  std::error_code slip;
  fs::create_directories(home(::LEAF), slip);
  String path;
  do
    path = std::format(
      "{}/{}.{:x}.{}{}", home(::LEAF), ::stem(session), stamp, ++::minted,
      ::SUFFIX);
  while (fs::exists(path, slip));
  return path;
}

auto SOUND::JOURNAL::waiting() -> Vector<String> {
  Vector<String> left;
  std::error_code slip;
  for (fs::directory_iterator at(home(::LEAF), slip), end; at != end;
       at.increment(slip)) {
    if (slip) break;
    const String path = at->path().generic_string();
    if (path.ends_with(::SUFFIX) && !DISK::held(path)) left.push_back(path);
  }
  std::ranges::sort(left, {}, ::stamped);
  return left;
}

auto SOUND::JOURNAL::drop(const String &path) -> Flag {
  std::error_code slip;
  return path.ends_with(::SUFFIX) && fs::remove(path, slip);
}

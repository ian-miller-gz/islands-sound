// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../commands.hpp"
#include "../text.hpp"
#include "../transport.hpp"
#include "views.ask.hpp"
#include "views.internal.hpp"

namespace {
using namespace SOUND;
using VIEWS::Post;

constexpr STRING::Hot TAKEN = "told.flags.taken";
constexpr STRING::Hot OPENED = "told.flags.opened";
constexpr STRING::Hot LOOPED = "told.flags.looped";
constexpr STRING::Hot OPENS = "told.flags.opens";
constexpr STRING::Hot CLOSES = "told.flags.closes";

auto beat(Whole at) -> Whole {
  return TRANSPORT::beaten(TRANSPORT::metred(at));
}

auto walled(Span pair, Flag closing) -> Span {
  if (pair.to > pair.from) return pair;
  const Whole step = ::beat(closing ? pair.from : pair.to);
  if (closing) {
    pair.to = pair.from + step;
  } else {
    pair.from = pair.to > step ? pair.to - step : 0;
  }
  VIEWS::TOLD::say(TEXT::get(closing ? ::CLOSES : ::OPENS));
  return pair;
}

void tagged(const Post &post, Whole place) {
  const Vector<Tag> &tags = TRANSPORT::held().tags;
  const Tag held = tags[post.at];
  for (Whole at = 0; at < tags.size(); ++at)
    if (at != post.at && tags[at].at == place)
      return VIEWS::TOLD::say(TEXT::get(::TAKEN));
  COMMANDS::flagged(held.at);
  COMMANDS::flagged(place, held.text);
}

auto opened(const Post &post, Whole from) -> Flag {
  const Vector<Span> &loops = TRANSPORT::held().loops;
  for (Whole at = 0; at < loops.size(); ++at)
    if (at != post.at && loops[at].from == from) return true;
  return false;
}

void looped(const Post &post, Whole place) {
  const Span held = TRANSPORT::held().loops[post.at];
  const Span pair = ::walled(
    {post.closing ? held.from : place, post.closing ? place : held.to},
    post.closing);
  if (pair.from == held.from && pair.to == held.to) return;
  if (::opened(post, pair.from)) return VIEWS::TOLD::say(TEXT::get(::OPENED));
  COMMANDS::looped(held.from);
  if (COMMANDS::looped(pair.from, pair.to, held.text)) return;
  COMMANDS::looped(held.from, held.to, held.text);
  VIEWS::TOLD::say(TEXT::get(::LOOPED));
}

void bound(const Post &post, Whole place) {
  const Span held = TRANSPORT::held().ends;
  const Span pair = ::walled(
    {post.closing ? held.from : place, post.closing ? place : held.to},
    post.closing);
  if (pair.from == held.from && pair.to == held.to) return;
  COMMANDS::ended(pair.from, pair.to);
}

}  // namespace

void SOUND::VIEWS::dropped(const Post &post, Whole place) {
  if (post.place == place) return;
  if (post.kind == Post::TAGGED) return ::tagged(post, place);
  if (post.kind == Post::BOUND) return ::bound(post, place);
  ::looped(post, place);
}

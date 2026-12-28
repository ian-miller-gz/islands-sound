// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/window/backend.hpp>

#include "../transport.hpp"
#include "views.flags.internal.hpp"
#include "views.pull.hpp"

namespace {
using namespace SOUND;
using VIEWS::Post;

struct Pulled {
  Post post;
  GUI::Position from;
  Whole place = NONE;
};
Pulled hand;

auto beat(Whole at) -> Whole {
  return TRANSPORT::beaten(TRANSPORT::metred(at));
}

}  // namespace

auto SOUND::VIEWS::FLAGS::walled(Span pair, Flag closing) -> Span {
  if (pair.to > pair.from) return pair;
  const Whole step = ::beat(closing ? pair.from : pair.to);
  if (closing)
    pair.to = pair.from + step;
  else
    pair.from = pair.to > step ? pair.to - step : 0;
  return pair;
}

void SOUND::VIEWS::FLAGS::worn(const Post &post) {
  shaped(
    document(), post.id,
    post.kind == Post::TAGGED ? WINDOW::MOVE : WINDOW::ACROSS);
}

void SOUND::VIEWS::FLAGS::take(const String &strip, const Post &post) {
  ::hand = {post, planted(strip, post.id, post.closing), NONE};
}

void SOUND::VIEWS::FLAGS::follow(
  const String &strip, const Vector<Post> &standing, Float west, Float scale,
  Unfold unfold) {
  if (!PULL::pressing()) carried().clear();
  for (const Post &post : standing) {
    if (post.id != carried() || post.id != ::hand.post.id) continue;
    PULL::stand(post.id);
    if (PULL::abandoned(post.id)) return carried().clear();
    const GUI::Position at = planted(strip, post.id, post.closing);
    ::hand.place = at == ::hand.from ? NONE : unfold(at, west, scale);
    return;
  }
}

auto SOUND::VIEWS::loops() -> Vector<Span> {
  Vector<Span> loops = TRANSPORT::held().loops;
  const Post &post = ::hand.post;
  if (
    ::hand.place == NONE || post.kind != Post::CYCLED ||
    post.at >= loops.size() || !PULL::standing(post.id))
    return loops;
  Span &pair = loops[post.at];
  (post.closing ? pair.to : pair.from) = ::hand.place;
  pair = FLAGS::walled(pair, post.closing);
  return loops;
}

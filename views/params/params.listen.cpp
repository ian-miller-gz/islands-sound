// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <format>

#include "../../control.hpp"
#include "../../text.hpp"
#include "params.internal.hpp"
#include "params.listen.hpp"
#include "params.map.hpp"
#include "params.unheard.hpp"

namespace {
using namespace SOUND;
namespace RACK = SOUND::VIEWS::RACK;

constexpr STRING::Hot BOX = RACK::LISTENED;
constexpr STRING::Hot NAME = "params.listen.name";
constexpr STRING::Hot HELD = "params.listen.held";
constexpr STRING::Hot LINE = "params.listen.line";
constexpr STRING::Hot NOTICE = "params.notice";
constexpr STRING::Hot CLOSE = "params.listen.close";
constexpr STRING::Hot CANCEL = "params.listen.cancel";
constexpr STRING::Hot HEARD = "params.listen.held.heard";
constexpr Whole COUNTED = 1;
constexpr STRING::Hot LISTENING = "listening";
constexpr STRING::Hot REFUSED = "refused";
constexpr STRING::Hot DEAF = "params.notice.deaf";
constexpr STRING::Hot HEARING = "params.listen.line.listening";

struct Look {
  STRING::Hot text = nullptr;
  STRING::Hot style = nullptr;
};

constexpr auto LOOKS = std::to_array<Look>(
  {{.text = HEARING, .style = LISTENING}, {.text = DEAF, .style = REFUSED}});

auto named(const Address &listen) -> String {
  if (listen.node.empty()) return {};
  return std::format(
    "{} {}", VIEWS::named(listen.node),
    RACK::titled({listen.node, listen.parameter}));
}

auto held(const Address &listen) -> String {
  const CONTROL::MAP::Binding binding = CONTROL::MAP::bound(listen);
  if (listen.node.empty() || binding.number == NONE) return {};
  return TEXT::fill(::HEARD, binding.number, binding.channel + ::COUNTED);
}

auto shown(const Address &listen) -> Flag {
  return !listen.node.empty() && !RACK::assigning();
}

auto warned(const Address &listen) -> Flag {
  return ::shown(listen) && RACK::deaf({listen.node, listen.parameter});
}

void show(GUI::Handle page) {
  const Address listen = CONTROL::MAP::listening();
  const Flag deaf = ::warned(listen);
  GUI::set(page, ::BOX, GUI::Visibility{::shown(listen)});
  GUI::set(page, ::NAME, GUI::Text{::named(listen)});
  GUI::set(page, ::HELD, GUI::Text{::held(listen)});
  GUI::set(page, ::LINE, GUI::Text{TEXT::get(::LOOKS[deaf].text)});
  GUI::set(page, ::LINE, GUI::Style{::LOOKS[deaf].style});
  GUI::set(page, ::NOTICE, GUI::Text{deaf ? TEXT::get(::DEAF) : RACK::noted()});
  GUI::set(page, ::NOTICE, GUI::Style{::REFUSED});
}

}  // namespace

auto SOUND::VIEWS::RACK::listen(GUI::Handle page) -> Flag {
  RACK::aged(page);
  if (CONTROL::MAP::listening().node.empty()) {
    ::show(page);
    return false;
  }
  const Flag spent = VIEWS::escaped();
  const Flag shut =
    GUI::GET::clicked(page, ::CLOSE) || GUI::GET::clicked(page, ::CANCEL);
  if (spent || shut || RACK::away(page)) CONTROL::MAP::cancel();
  ::show(page);
  return spent;
}

void SOUND::VIEWS::RACK::noticed(SHELL::Session &session) {
  if (::warned(CONTROL::MAP::listening()))
    session.print(std::format("notice {}", TEXT::get(::DEAF)));
  else if (!RACK::noted().empty())
    session.print(std::format("notice {}", RACK::noted()));
}

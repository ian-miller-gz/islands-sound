// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cartridge/interface.hpp>
#include "commands/commands.aim.hpp"
#include "commands/commands.answer.hpp"
#include "commands/commands.automate.hpp"
#include "commands/commands.await.hpp"
#include "commands/commands.channel.hpp"
#include "commands/commands.colour.hpp"
#include "commands/commands.counted.hpp"
#include "commands/commands.hush.hpp"
#include "commands/commands.imported.hpp"
#include "commands/commands.left.hpp"
#include "commands/commands.measure.hpp"
#include "commands/commands.events.door.hpp"
#include "commands/commands.exports.form.hpp"
#include "commands/commands.force.hpp"
#include "commands/commands.grid.hpp"
#include "commands/commands.group.hpp"
#include "commands/commands.offer.hpp"
#include "commands/commands.sing.hpp"
#include "commands/commands.sounding.hpp"
#include "commands/commands.script.hpp"
#include "commands/commands.song.hpp"
#include "commands/commands.split.hpp"
#include "commands/commands.titled.hpp"
#include "commands/commands.tune.hpp"
#include "commands/commands.wires.hpp"
#include "graph.hpp"

namespace SOUND::COMMANDS {
auto table() -> const Vector<SHELL::Command> &;

void document(SHELL::Session &session);
void save(SHELL::Session &session);
void open(SHELL::Session &session);
void saved(SHELL::Session &session);
void husks(SHELL::Session &session);

auto save(const String &name) -> Answer;
auto open(const String &name) -> Answer;
void fresh();
void fresh(SHELL::Session &session);

void settled(Flag lacking = false);
void checkpoint();
void checkpoint(SHELL::Session &session);
void recovery(SHELL::Session &session);
auto recover(const String &key) -> Answer;
void recover(SHELL::Session &session);

auto moved() -> Whole;
void touch();
auto touched() -> Whole;

auto dirty() -> Flag;
void unsaved(SHELL::Session &session);

auto owed() -> Flag;
auto offers() -> Whole;
auto answer(Flag take) -> Answer;
void loosed();

namespace OWED {

auto keys() -> const Vector<String> &;

}  // namespace OWED

void leaving();

void closing();
void discard();

auto unbacked() -> Flag;

auto unused() -> Whole;
auto prune() -> Answer;

auto absented() -> String;

auto unfit(const String &name) -> Answer;

void shed(Vector<String> paths);
auto erase(const String &name) -> Answer;
auto rename(const String &from, const String &to) -> Answer;

void said(SHELL::Session &session, const String &lines);

void stand(SHELL::Session &session, const Graph &plan);

void tend();
void land();

struct Outcome {
  Whole takes = 0, lost = 0;
  Flag kept = false;
};
auto outcome() -> const Outcome &;

void timing(SHELL::Session &session);
void play(SHELL::Session &session);
void stop(SHELL::Session &session);
void locate(SHELL::Session &session);
void chase(SHELL::Session &session);
void click(SHELL::Session &session);
void count(SHELL::Session &session);

void settings(SHELL::Session &session);
void scan(SHELL::Session &session);
void tempo(SHELL::Session &session);
void metre(SHELL::Session &session);
void cycle(SHELL::Session &session);

void scale(SHELL::Session &session);

void tag(SHELL::Session &session);
void untag(SHELL::Session &session);
void unloop(SHELL::Session &session);
void ends(SHELL::Session &session);
void ahead(SHELL::Session &session);
void behind(SHELL::Session &session);

void offers(SHELL::Session &session);
void seat(SHELL::Session &session);
void surface(SHELL::Session &session);
void io(SHELL::Session &session);
void main(SHELL::Session &session);
void pair(SHELL::Session &session);
void bus(SHELL::Session &session);
void root(SHELL::Session &session);
void wire(SHELL::Session &session);
void unwire(SHELL::Session &session);
void quiet(SHELL::Session &session);
void bypass(SHELL::Session &session);
void unseat(SHELL::Session &session);
void home(SHELL::Session &session);
void wiring(SHELL::Session &session);
void peak(SHELL::Session &session);

void note(SHELL::Session &session);
void turn(SHELL::Session &session);
void bounce(SHELL::Session &session);

auto root(Whole track, const String &name) -> String;

auto laned(Whole track, Whole kind) -> Whole;

auto laned(Whole track, Whole kind, const String &name, const String &map)
  -> Whole;
auto landing(Whole track, Whole kind) -> Whole;
void covered(Whole track, Whole lane, Whole opens, Whole closes);

auto admitted(Whole track, Whole lane, Flag on) -> Flag;
auto recast(Whole track, Whole lane, Whole kind) -> Flag;
auto bypassed(const String &node, Whole out, Flag on) -> STRING::Hot;

auto unlaned(Whole track, Whole lane) -> Flag;

auto unseated(const String &node, Vector<String> &gone) -> Flag;
auto unseated(const String &node, Edit &edit) -> Flag;
void handed(const Holdings &kept);

void tracks(SHELL::Session &session);
void track(SHELL::Session &session);
auto track(const String &name) -> Whole;

auto track(const String &name, Flag routed) -> Whole;
void pointer(SHELL::Session &session);

void laid(const String &root, const String &master);
auto tracked(Whole track) -> String;
void name(SHELL::Session &session);
void drop(SHELL::Session &session);

auto dropped(Whole track) -> Flag;

void lane(SHELL::Session &session);
void unlane(SHELL::Session &session);
void kind(SHELL::Session &session);
void admit(SHELL::Session &session);
void place(SHELL::Session &session);
void span(SHELL::Session &session);
void lift(SHELL::Session &session);
void restore(SHELL::Session &session);

auto joined(Whole track, Whole lane, Vector<Whole> rows) -> Whole;

auto restored(Whole track, Whole lane, Whole outtake, Whole at) -> Flag;

auto used(Whole track, Whole lane, Whole outtake) -> Flag;

auto discarded(Whole track, Whole lane, Whole outtake) -> Flag;
void join(SHELL::Session &session);

auto split(Whole track, Whole lane, Whole placement, Whole at) -> Whole;
auto split(Vector<Placement> seats, Whole at) -> Whole;

auto quantized(
  Whole track, Whole lane, Whole placement, const Grid &grid, Float sense)
  -> Whole;

auto tuned(Whole track, Whole lane, Whole placement, Float strength) -> Whole;
auto untuned(Whole track, Whole lane, Whole placement) -> Flag;

struct Export {
  String path;
  Whole frames = 0;
  Whole clipped = 0;
  String refusal;
  Flag silent = false;
  Whole softened = 0;
};

auto exported(Whole track, const String &path) -> Export;
void exporting(SHELL::Session &session);

namespace EXPORTS {

auto begin(const Vector<String> &paths, const Form &form = {}) -> Flag;

auto running() -> Flag;

void tend();

void cancel(Flag wait = false);

auto progress() -> String;

auto told() -> String;

}  // namespace EXPORTS

void map(SHELL::Session &session);

auto named(Whole track, Whole lane, const String &name) -> Flag;
auto bussed(Whole track, Flag on) -> Flag;

auto quieted(const String &node, Flag on) -> Flag;

auto homed(const String &node, const String &page, Float across, Float down)
  -> Flag;

auto dialled(const String &node, Whole parameter, Float value) -> Flag;

auto played(
  const String &node, Whole parameter, Float value, CONTROL::Hand hand) -> Flag;

auto lengthened(Whole stock, Whole length) -> Flag;

auto paced(Whole at, Float tempo) -> Flag;
auto paced(Whole at) -> Flag;

auto metred(Whole at, Whole numerator, Whole denominator) -> Flag;
auto metred(Whole at) -> Flag;

auto keyed(Whole at, Whole tonic, const String &scale) -> Flag;
auto keyed(Whole at) -> Flag;

auto flagged(Whole at, const String &text) -> Flag;
auto flagged(Whole at) -> Flag;

auto looped(Whole from, Whole to, const String &text) -> Flag;
auto looped(Whole from) -> Flag;

auto ended(Whole from, Whole to) -> Flag;

void stocks(SHELL::Session &session);
void stock(SHELL::Session &session);
void length(SHELL::Session &session);
void take(SHELL::Session &session);

void author(SHELL::Session &session);

void move(SHELL::Session &session);
void stretch(SHELL::Session &session);
void erase(SHELL::Session &session);

void aim(SHELL::Session &session);
void plot(SHELL::Session &session);
void dial(SHELL::Session &session);

void history(SHELL::Session &session);
void undo(SHELL::Session &session);
void redo(SHELL::Session &session);
auto undo() -> String;
auto redo() -> String;
void trim(SHELL::Session &session);

void roll(SHELL::Session &session);

void beat(SHELL::Session &session);
void drive(SHELL::Session &session);
void strike(SHELL::Session &session);

void cc(SHELL::Session &session);
void hear(SHELL::Session &session);
void record(SHELL::Session &session);

void input(SHELL::Session &session);

void views(SHELL::Session &session);
void view(SHELL::Session &session);
void panel(SHELL::Session &session);
void zoom(SHELL::Session &session);
void pan(SHELL::Session &session);

void look(SHELL::Session &session);

void preset(SHELL::Session &session);

}  // namespace SOUND::COMMANDS

namespace SOUND::COMMANDS::PRESETS {

constexpr STRING::Hot RESET = "reset";
constexpr STRING::Hot PASTE = "paste";
constexpr STRING::Hot LOAD = "preset";
constexpr STRING::Hot ABSENT = "no such plug";
constexpr STRING::Hot UNKNOWN = "no such preset";

auto plug(const String &node) -> String;
auto read(const String &node) -> Vector<Float>;
auto write(const String &node, const Vector<Float> &values, STRING::Hot act)
  -> Whole;
auto reset(const String &node) -> Whole;
void copy(const String &node);
auto pastes(const String &node) -> Flag;
auto paste(const String &node) -> Whole;
auto keep(const String &node, const String &name) -> Answer;
auto load(const String &node, const String &name) -> STRING::Hot;
auto names(const String &node) -> Vector<String>;
auto drop(const String &node, const String &name) -> Flag;

}  // namespace SOUND::COMMANDS::PRESETS

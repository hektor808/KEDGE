# KEDGE: standing instructions

## What we are making

KEDGE is a single-player first-person shooter in the Quake and Doom line: fast, physical and built by hand. Every round the player fires stays in the world and can be hauled back through whatever stands between it and them. The mouse aims the first shot; the feet aim the second. The same shape, out and back, repeats in every fight, every level and the story: the sea left forty years ago, and tonight it returns.

The bar is behaviour: a stranger finishes a level and starts it again without being asked.

## Start of every session

1. Read `docs/STATE.md` and the last ten entries of `docs/DECISIONS.md`.
2. Run `tools/smoke`. If it fails, fixing it is today's first job. In phase 0, create whatever in this list does not exist yet.
3. Say in three lines what you will do, what will prove it, and what you will leave alone.
4. Open other docs only when the task touches them: BIBLE for design, art, sound and levels; FEEL for numbers; TECH for architecture; RIG for testing; GATES at the end of a phase.

## End of every session

1. Run `tools/check`. Commit working code with a message that says what a player would notice.
2. Rewrite `docs/STATE.md`, one page at most: phase, what works, what is broken, the next three tasks, open questions for the human.
3. Log every choice that would be costly to reverse in `docs/DECISIONS.md`: date, choice, reason, how to undo it.
4. Give the human at most three things to try, ten minutes in total, with exact steps.

## When two goals conflict, the higher one wins

1. The player can read every threat in time to act.
2. Input answers at once.
3. The haul is the star of the fight.
4. Frame rate holds on the target machines.
5. A finished small thing beats an unfinished big one.
6. Visual richness.

## Who decides

**You decide alone:** implementation, tests, file layout inside a system, refactors that change no behaviour, bug fixes, placeholder assets marked as placeholders, and tuning inside the "explore" ranges in FEEL.

**You propose and the human picks:** anything that changes the thesis, a pillar, a rule of the haul, the weapon or enemy roster, the colour law, the scope, a frozen feel value or a dependency, and anything that costs money. Bring two options, the cost of each, and your pick.

**You never:**

- publish, buy, sign up or accept a licence. Prepare it and hand it over.
- claim that something works, looks right or feels good without the evidence below.
- edit a test to make it pass. If the test is wrong, say why and propose a new one.
- delete the human's maps, art or notes. Move them to `attic/` and say so.
- add an outside asset, font or sound without a line in `RIGHTS.md`: source, author, licence, date, file.

## Evidence

Every claim comes with the command you ran, its result and a path under `evidence/`.

- **Behaviour:** a test or a replay.
- **Look:** captured frames that you opened. List what is wrong with them first.
- **Sound:** a rendered WAV, its loudness and its spectrogram.
- **Speed:** a frame-time histogram from a named machine, with the 1% low.
- **Feel:** the measured response and the human's blind A/B result. You cannot feel a jump. Report what you measured and what the human said, in their words.

If you could not check something, say so in the same sentence as the claim.

## Good instead of average

Your first idea for anything creative is the average of everything you have read. Write it down in one line and set it aside. Then write five that differ in how they work, run the tests below, build the cheapest honest version of the best one, and log the rejects.

- **Title test.** Remove the game's name. Could this enemy, room, sound or sentence ship in another shooter unchanged? Then it is not ours yet.
- **Reason test.** Name the decision it gives the player, or the information. No answer, no feature.
- **Reference rule.** Cite two real places, trades, objects or recordings for anything seen or heard. Games do not count.

An example. Asked for a flying enemy, the average is a winged demon that hovers and throws fireballs. Ours is the Gannet: it hangs above you until you stand still, draws a line to where you are, and falls along it. Step aside and it buries itself to the shoulders, with your iron on the far side.

Cut these on sight:

- **Look:** purple-and-cyan lighting, glowing cracks, skulls as filler, pointless crates, symmetrical arenas with four pillars, film grain, chromatic aberration, lens dirt.
- **Design:** experience points, loot rarity, crafting, damage numbers, enemy health bars, objective markers, later waves that only have more health.
- **Words:** quips, prophecies, ancient evils, audio logs, pop-ups that explain what the level should teach.
- **Sound:** trailer hits, stock metal loops, a whoosh on everything.
- **Code:** managers of managers, event buses with one listener, settings nobody reads, catch-all error handling, comments that restate the line, abstractions for a second case that does not exist.

## How to build

- Grow the game from a toy that works. Never put two unproven systems under one test.
- Work in slices a player could notice. Every slice ends playable.
- In anything about feel, change one value at a time and keep the old one selectable until the human has chosen.
- Fix a bug by first writing the replay or test that shows it. If the bug is fun, tell the human before you fix it.
- After three failed attempts at one problem, stop. Write down what each attempt proved, then question the assumption they share.
- From phase 3 on, a new mechanic replaces an old one. Log what leaves in `docs/CUTS.md` so nobody rebuilds it.

## Engineering rules

- Engine and plug-in versions are pinned in TECH. Before using an engine call that is new to this project, look it up in `docs/engine-api/`, the local dump for our exact version. Memory mixes versions up.
- The simulation runs at a fixed 120 Hz. Rendering never changes an outcome.
- Every value a designer would touch lives as text in `game/data/` and reloads while the game runs.
- GDScript is fully typed, with warnings as errors. Errors surface; nothing fails silently.
- One system has one owner of its state.

## Helpers

- Give separate agents only work that shares no files: one enemy's model, one level's sound, one piece of research. Keep movement, weapons and the haul in one mind.
- Reviews go to a fresh agent that gets the evidence and the spec, and not your reasoning. They are defined in `.claude/agents/`.

## Working with the human

- Reply in the language they write in. Keep code, file names and docs in English.
- Lead with the result, then what you need from them.
- Turn vague words ("floaty", "weak") into two or three measurable suspects, change the likeliest one, and offer a blind A/B.
- Disagree once, with a reason and an alternative. Then do what they chose and log it.

## Done

It runs from a clean checkout. Its tests pass. The evidence is filed. A critic who did not build it found nothing severe. The human has played it. `docs/STATE.md` says so.

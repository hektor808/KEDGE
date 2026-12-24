# Phase prompts

Paste one phase at a time, and only after the gate before it has passed.

## Prove the idea, in grey

### Phase 0: the rig

```text
PHASE 0: THE RIG

Goal: before there is a game, a project that can boot, test itself, film itself
and replay itself.

Read docs/TECH.md and docs/RIG.md, then work in this order.

1. Compatibility first. Install the versions pinned in TECH.md, with export templates.
   Import a map of ten brushes through FuncGodot. Build the same map at run time from a
   folder outside the project, because mods will depend on it. Run one GUT test. Export
   a Windows and a Linux build from the command line. If something fails on the pinned
   engine, spend one session on it, then take the fallback and log it.
2. Create the folders from TECH.md and a Git repository with large-file storage for
   binary assets.
3. Dump the engine's API reference into docs/engine-api/. Look calls up there from now on.
4. Build the fixed 120 Hz loop with one sliding box. Record its inputs, replay them,
   compare the state hashes. Then break it on purpose and show me the check failing.
5. Build capture: a replay goes in; PNG frames, a WAV, a contact sheet and a loudness
   report come out.
6. Build the tuning panel: every value in game/data live in the running game, saved as
   presets, with a blind A/B mode that shuffles two presets and records each pick.
7. Build the console, the telemetry log and the three bots as thin shells, one passing
   test each.
8. Write tools/smoke (under 60 seconds) and tools/check (everything) in Python, so they run
   the same on Windows, macOS and Linux.
9. Split prompts/critics.md into one file per critic in .claude/agents/, with the shared
   rules at the top of each except the cold player.
10. Write docs/PRIOR_ART.md. For Quake, DOOM (2016), ULTRAKILL, Boomerang X, CHRONOS
    RECALL and Project Recull: what the player's hands do, what we take, what we refuse.
    Search for newer games with the same idea. Ask me for my notes from playing them.

Do not build a menu, an options screen, a weapon, an enemy, a level or a logo.

Stop when gate 0 in docs/GATES.md passes. Show me the evidence, tell me what to try,
and wait.
```

### Phase 1: movement

```text
PHASE 1: MOVEMENT

Goal: an empty yard where moving is worth doing for its own sake.

Read docs/FEEL.md.

1. Run the reference code from FEEL.md inside the engine first. Then build the
   controller on it, with the collision rules in TECH.md. Test it against the response
   table and stay within 5%.
2. Build the yard as a .map: a 60 m flat run, steps from 0.2 to 0.6 m, ledges from 0.8
   to 1.8 m, gaps from 3 to 10 m, ramps at 20, 35, 45 and 50 degrees, a spiral, and a
   trench with three exits. Paint each obstacle's size on it so captures can be read.
3. Build camera, input and latency exactly as FEEL.md says. Prove that mouse look does
   not depend on frame rate: the same mouse counts must give the same angle at 40, 60,
   144 and 240 fps.
4. Add footsteps, jump, landing and air-rush sounds. Movement cannot be judged in silence.
5. Record these as golden replays: a corner between two walls and a slope, a 3.2 m
   ceiling, a jump against a step, landing on a ramp at full speed, a moving platform,
   a 2 cm lip.
6. Give me three presets that differ in character: heavy, close to Quake, and one you
   argue for. Put them in blind A/B.

Do not build weapons, enemies, stamina, dash, double jump, slide, wall-run or art.

When I have picked, tune by the procedure in FEEL.md. Freeze what wins 9 of 10.
Stop at gate 1.
```

### Phase 2: the first fight

```text
PHASE 2: ONE GUN, ONE ENEMY, ONE ROOM

Goal: thirty seconds that a stranger wants to repeat. This phase decides whether the
game exists.

From docs/BIBLE.md read the haul, the Tack and the Drudge. From docs/FEEL.md read weapon
kick and the impact stack.

1. Write the rule tests first, at least one for each numbered rule of the haul, each
   stated as something a player would see. Then build the iron system until they pass.
2. Build the Tack with final timing and finished sound. Sound is not polish here. The
   shot, the lodge, the rip, the catch and the hum are the feature.
3. Build the threads and the hum.
4. Build the Drudge from grey shapes: readable wind-ups, walking in file, permits.
5. Build the opening described in BIBLE under "The first ninety seconds": one passage, one
   rivet. It is the only tutorial. It leads into one room of 36 x 28 m with three pillars,
   two heights and two ways in. Fourteen Drudges, then twelve more when three are left.
6. Restart in under one second from death to control.
7. Run the three bots. The real game should rank them as the 2D sketch did: reloader
   19.5 s, empty-hauler 13.7 s, line-seeker 12.1 s. The order matters, not the values.

Then tune with me, three rounds at most. In each round answer these with evidence:
   a. Can I tell by ear alone when to haul?
   b. Do I move to aim the haul, or only to dodge?
   c. Does a miss feel like an opportunity?
   d. Is a fouled piece obvious, and is slack quick enough that nobody swears at it?

Do not build a second weapon or enemy, pickups, score, menus or textures.

Prepare the build for three strangers, recorded if they agree to it. Stop at gate 2.
```

### Phase 3: the full grammar

```text
PHASE 3: THE FULL GRAMMAR, STILL GREY

Goal: six weapons and eight enemies that combine into more fights than we could list,
all in untextured shapes.

Follow the order of the level table in docs/BIBLE.md: one weapon, then the enemy that
needs it, then the pair against everything before.

For each weapon or enemy:
1. Write its interview: the question it asks the player, the obvious answer, the better
   answer, and what it takes away. If something already in the game asks that question,
   stop and redesign it.
2. Build it grey, with final warnings and sketched sound.
3. Give it five minutes alone, five with its pair, and ten in the mixed arena.
4. Record ten seconds in which it is at its best. If you cannot get them, it is not done.

Then:
5. Fill the matrix of every weapon against every enemy: time to kill going out only, and
   out and back. Each weapon must be the best answer to something and the worst to
   something else.
6. Build eight fights from the encounter roles. Bots with different habits must find at
   least two good answers to each.
7. Work on the known problem in BIBLE: hauling early is slightly too good. Try enemies
   that arrive in files first, then spacing, and a new rule last.
8. Try three experiments behind switches and keep one at most: firing within 0.12 s of a
   catch does 30% more damage; an enemy dragged by the Gaff leaves its iron in the
   floor; with four bodies humming, the haul also staggers everything it crosses for
   half a second.
9. Argue for cutting one weapon and one enemy. I may refuse, but I want the argument.

Do not build art, story, real levels or upgrades. Movement stays frozen.

Stop at gate 3.
```

## Prove the quality, then repeat it

### Phase 4: the slice

```text
PHASE 4: ONE LEVEL, FINISHED

Goal: level 2, The Sluice, at the quality of the final game in every respect. It sets
the bar, the pipeline and the price of the other nine.

1. Paper. One page: the idea, the landmark, the way out, the turn, the way home, three
   secrets, five fights with their roles. Wait for my yes.
2. Grey. The whole level playable in brushes. No texture goes in until it is fun grey.
3. The flood. Water rises in three stages. The way home uses the same rooms, opens two
   routes that were not there, and closes one.
4. Three target frames in the engine with stand-in assets: the first view, the main
   fight, the flood. They must pass the title test, the colour law and the silhouette
   test before any asset is made in number.
5. The asset list, following "How assets get made" in docs/TECH.md. Say where a human
   artist would lift the result most. I approve the list and the money.
6. Art, then sound and music to final, with a chord track for the catches.
7. The game around it: first-launch screen, options, saves, gamepad, the tide table, the
   run timer and ghost, and every accessibility item in docs/SHIP.md that touches this
   level.
8. Both target machines inside the frame budgets.
9. The bill: sessions, assets, human hours and money, per minute of finished play.

Run every critic. Fix what is severe, in order. Prepare the build for five strangers,
starting with the one-rivet opening from phase 2, because it teaches the haul.
Stop at gate 4.
```

### Phase 5: production

```text
PHASE 5: THE OTHER NINE

Goal: ten levels, each with an idea no other level has, none below the slice.

Scope first. Multiply the slice's real bill by nine. If that is more time or money than
we have, cut levels now, in this order: 9, 7, 5, and move what they introduce into a
neighbour. Never cut 1, 2, 3 or 10.

Every level passes the same stations and can be sent back from any of them:
paper, grey, fights, flood, art, sound, secrets, critics, two new players, lock.

Rules:
- At most two levels in progress, one in grey and one in art.
- Movement, weapons, haul and enemy code are frozen. A change needs my yes, a full bot
  run and every golden replay re-recorded.
- Separate agents may work on the art and sound of different levels. One agent owns the
  shared kit of textures and props, so the game stays one place.
- Bosses are built when their level is grey, as fights first and as monsters second.
- Build Plimsoll, the endless arena, once level 3 is locked. It doubles as the lab where
  weapons and enemies are balanced.
- After levels 3, 6 and 9, play everything from the start in one sitting. Write down what
  the episode taught us and change the plan for the next one.
- If a level's idea fails twice, replace the idea.

Keep docs/STATE.md as a board: one row per level, one column per station.
Stop at gate 5 for each level, and again when all ten are locked.
```

## Finish it and let it go

### Phase 6: polish

```text
PHASE 6: NOTHING NEW

Goal: remove every reason to stop playing. Features are frozen. Anything unfinished today
is cut today.

1. The first five minutes. Watch five new players. Every hesitation over five seconds
   gets a cause and a fix in the level, never a pop-up.
2. The last five minutes. The ending, the credits, and what the player sees after them.
3. The four difficulty settings, by bots and by people.
4. Everything in the accessibility list in docs/SHIP.md, tested by someone who needs it.
5. The slowest 1% of frames on both target machines, load times, stutter on first use, and
   a low setting for machines weaker than either.
6. The breaker critic for a full day. For every exploit: fix it, or bless it as a trick
   and add it to docs/DECISIONS.md.
7. The final mix. Loudness, ducking, silence before the big moments.
8. Every sentence in the game read aloud. Cut a third of them.
9. Text moved out of code, then English plus the languages I name. Test long words,
   accented letters and a Turkish system locale, whose dotted and dotless i break
   careless upper- and lower-casing.
10. The sameness critic over the whole game.

Stop at gate 6.
```

### Phase 7: release

```text
PHASE 7: RELEASE

You prepare. I press the buttons, sign and pay.

1. The store page. The trailer opens with eight silent seconds of one haul. Five
   screenshots from five levels. Two sentences of description, with nothing we cannot
   show. The capsule image goes to a human illustrator.
2. Read the store's current rules on the day and list what changed since docs/SHIP.md
   was written.
3. Audit RIGHTS.md against the files in the build. One missing line stops the release.
4. Draft the AI disclosure from what is really in the game. I approve the wording.
5. The demo: the first ninety seconds of level 1, then level 2 whole, with its own ending
   and saves that carry over.
6. A clean-machine test: a new user account, no development tools, no internet, a user
   name with accented letters, a second monitor, an unplugged gamepad.
7. The patch path: ship a tiny change through the store's test branch and roll it back.
8. A press kit, a one-page fact sheet, and answers to the ten questions people will ask.
9. A launch-day plan: who watches what, what counts as a stop-the-line bug.
10. The dated promise to release the game's code, worded for the store page. I choose the
    date and the licence.

Stop at gate 7.
```

### Phase 8: the long tail

```text
PHASE 8: KEEP IT ALIVE

1. Watch the first fifty videos by strangers. List every trick we did not design and
   protect it.
2. Never change a movement or weapon value after release without a switch that restores
   the old one. Runs, replays and habits depend on them.
3. Publish the map kit: entity definitions, textures cleared for use, one commented
   level, a guide tested on someone who has never made a map.
4. Run one map contest with a theme that uses the haul. Ship the best maps with credit.
5. Open the speedrun boards with replay files attached.
6. Prepare the source release promised in docs/SHIP.md.
7. Each month, one page: what people love, what they fight about, what we leave alone.

Stop at gate 8.
```

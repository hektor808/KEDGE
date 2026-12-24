# KEDGE, all in one file

For chat windows that cannot open a folder. Each part below is a file of the project; its name is in the marker above it. Start with phase 0 in `prompts/phases.md`, one phase at a time.

This is a snapshot from 24 December 2026. Where it disagrees with a file in the folder, the file is right.

---

<!-- file: AGENTS.md -->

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

---

<!-- file: docs/BIBLE.md -->

# Game bible

## Thesis

Everything goes out and comes back. The same shape repeats at four sizes.

| Size | Out | Back |
| --- | --- | --- |
| A shot, half a second | The round flies and stays where it lands | It comes home through everything in between |
| A fight, about a minute | You push through to the far side | You turn and haul the room toward you |
| A level, about twelve minutes | The ebb: out to the farthest point | The flood: home through the same rooms under rising water |
| The game, one night | The sea has gone | The sea returns |

A feature that does not go out and come back needs a better reason to exist than "shooters have it".

### Pillars

1. **Feet aim.** The best shot in a fight is made by moving.
2. **Nothing is spent.** Iron leaves and returns. A miss is a line you have not used yet.
3. **The room is readable at a glance and by ear.** Danger, your lines and the way on each have one colour and one sound.
4. **Built by hand.** Ten levels, one idea each, none of them generated.

### What the game refuses

| Refused | Because |
| --- | --- |
| Homing of any kind | Where you stand is the aim. Homing would take it away |
| Reloads and ammo pickups | The haul is both |
| Dash, double jump, slide | The Gaff and the Clapper move you, so mobility always costs a weapon |
| Experience, loot, crafting, perks | The player gets better; the numbers do not |
| Regenerating health, finishing animations | Health comes home on hot iron, and the camera stays yours |
| A style meter | The longest line is the brag |
| Generated levels, online requirements, live service | They trade what people remember for what expires |
| Multiplayer | The haul is written for one player and a room. Versus play would be a second game |

### Prior art

Recalled bullets exist in small prototypes. [CHRONOS RECALL](https://corvushumble.itch.io/chronos-recall) pulls revolver rounds back to the player, and [Project Recull](https://iatroph.itch.io/project-recull/comments) sends some of its recalled rounds homing into enemies. Boomerang X built a whole game on one returning weapon.

A December 2026 search turned up no full campaign whose return is aimed only by where the player stands, in levels that share the shape. Play all three in phase 0, search again, and write down what we do differently.

## The haul: exact rules

Iron is any round the player has fired. Each numbered rule becomes at least one test.

1. **Iron is permanent.** Each weapon owns a fixed number of pieces. Nothing creates or destroys one. Held + out + stolen always equals capacity.
2. **Out.** A piece flies at its weapon's speed and hits the first body for its outward damage. If that kills, it flies on. If not, it lodges in the body and travels with it. Otherwise it sticks in the first solid surface.
3. **Tap to haul.** Every piece out in the world starts home at once, from all weapons together.
4. **It steers for your chest, every tick.** It launches at 10 m/s, gains 110 m/s every second and tops out at 60 m/s. It never steers for enemies.
5. **It passes through bodies,** hitting each once per haul for its return damage. A lodged piece tears out first, and that counts as its hit on the host.
6. **It does not pass through walls.** A piece that meets solid world sticks there and is fouled. Grilles, nets and chains stop bodies and let iron through.
7. **The trigger is dead while iron is in the air.** For half a second your feet are the only aim you have.
8. **You catch it at 1.2 m.** The weapon is loaded the moment the piece arrives.
9. **Iron that went through a body comes home hot.** Catching hot iron warms you: +2 health for a rivet or anything heavier, +1 for a ball or a nail, at most +10 per haul.
10. **Hold for 0.35 s to go slack.** Whatever is left breaks loose and drifts home in one second, through walls, doing no damage. Nobody is ever stuck without iron.
11. **Armour faces forward.** Plate stops outward iron, which sticks in it. Returning iron comes from behind. Three pieces in one plate and a haul tear the plate off.

The life of one piece:

| State | How it gets there | How it leaves |
| --- | --- | --- |
| Held | Caught, or back from slack | Fired |
| Out | Fired | Lodges in a body, sticks in a wall, or flies on through a kill |
| In a body | Hit something that lived | Hauled, slack, stolen, or falls to the floor when its host dies |
| In a wall | Met solid world, on the way out or fouled on the way home | Hauled, slack or stolen |
| On the floor | Its host died | Hauled, slack or stolen |
| Coming home | Tap | Held at 1.2 m, or fouled in a wall |
| Slack | Hold | Held after one second |
| Stolen | A Wrecker or a Dredger took it | On the floor when the thief dies |

A fouled piece is back in a wall. Tap again from a better place, or hold to let it go slack. The Clapper, the Gaff and the Kedge each bend one of these rules, and the arsenal says how.

### What the player can steer

| Distance | Time home | Bend at half way if you strafe the whole time |
| --- | --- | --- |
| 5 m | 0.19 s | 0.5 m |
| 10 m | 0.32 s | 0.8 m |
| 20 m | 0.50 s | 1.2 m |
| 30 m | 0.67 s | 1.6 m |

Where you stand when you press decides the line: half a second of running first moves its middle by 2.5 m. Strafing during the haul corrects it by about one body either way.

### How the player reads it

- **Threads.** A hair-thin line from a piece to you, drawn only when the way is clear and at least one living body is on it.
- **The hum.** A low tone, like a cable taking load. It is silent with no body on a line, and each body adds a harmonic, up to four. Players learn to haul by ear.
- **Fouled iron** ticks like cooling metal until it is free.
- **The catch** is a struck note from the chord the music is on, so a clean haul plays along.

Sight and sound always carry the same message. The game works muted, and it works for players who cannot separate the colours.

### Known problem for phase 3

In the bot arena, hauling early and often cleared rooms about 11% faster than waiting until 60% of the iron was out, even with the dead trigger. Extra damage for bigger crowds did not reverse it. If people find the same habit, the great haul stops being special. Try enemies that arrive in files before adding any rule.

## Arsenal

Each weapon has a job no other weapon can do. Spread is a fixed pattern and never random, so a line can be planned.

| Weapon | Its job | Iron | Damage out / back | Between shots | Flight | Arrives |
| --- | --- | --- | --- | --- | --- | --- |
| **Tack**, rivet gun | Place one exact line | 8 | 18 / 32 | 0.25 s | 180 m/s | Level 1 |
| **Grape**, twin barrel | Open a crowd | 20, ten a shot | 7 / 13 each | 0.55 s | 120 m/s, 5° to each side | Level 2 |
| **Clapper**, bell charges | Move the room, or yourself | 4 | 80 within 3.5 m / 20 | 0.8 s | 28 m/s, lobbed. Goes off on a body, waits on a wall | Level 3 |
| **Gaff**, harpoon | Decide who moves | 1 | 60 / 40 | 1.2 s | 70 m/s, 30 m reach | Level 4 |
| **Stitcher**, nail gun | Draw a curtain | 48 | 5 / 9 each | 0.07 s | 90 m/s | Level 5 |
| **Kedge**, anchor | End the argument | 1 | 160 / 240 across 3 m | Charged by 40 hot catches | 35 m/s, 25 m reach | Level 8 |

What the haul does with each:

- **Tack:** one clean line per rivet. A rivet out and back is 50 damage and a Drudge has 40, so one rivet settles one Drudge.
- **Grape:** the spread closes on you like a fist. Fire past the crowd, then haul with the crowd in between.
- **Clapper:** a waiting charge rides home live and goes off on the first body, or at your feet for a blast jump that costs 10 health. The spent bell must be hauled back before it can ring again.
- **Gaff:** lighter things come to you. You go to anything heavier, walls included, at 18 m/s, and the Gaff comes free when you arrive.
- **Stitcher:** nails come home as a comb. Strafe to sweep it across the room.
- **Kedge:** it drags everything on its path home with it. Thrown into a wall, it drags you.

Without the Kedge, the whole kit does 904 damage going out and 1,068 coming back. A Dredger has 800, so a player who lands just over two pieces in five, both ways, can bring one down in a single cycle.

## Bestiary

Each enemy sets a different problem about lines. Their health is the same on every difficulty, so the shots a player learns on day one stay true.

| Enemy | Health | Speed | Attack (warning, damage) | The problem | The answer it teaches |
| --- | --- | --- | --- | --- | --- |
| **Drudge**, a lamp in an oilskin | 40 | 4.5 m/s | Throws slag at 14 m/s (0.5 s, 10) or swings a hook (0.45 s, 12) | Many of them, walking in file | A file is a line. Get to the end of it |
| **Hatch**, behind a watertight door | 90 | 3 m/s | Door slam (0.45 s, 20) | The front is closed and turns with you | Shoot past it and haul through its back, or load the door with three pieces and tear it off |
| **Standpipe**, a pressure diver | 130 | 3.5 m/s | Steam lance, 6 m (0.6 s, 15) | Every hole vents and shoves it | Puncture it to steer it. The fourth hole bursts it: 80 within 3 m |
| **Gannet**, a buoy with canvas wings | 35 | 7, dives at 22 m/s | Falls along a drawn line (0.65 s, 15) | It attacks in straight lines too, from above | Step off its line, then haul along it |
| **Lamplighter**, a walking lantern | 70 | 2.5 m/s | Sweeps (0.7 s), then a beam for 1.2 s at 35 a second | It takes the sightline you need | Break the lamp (25 health), or let the beam burn its friends |
| **Wrecker**, a thief | 60 | 9 m/s | Pulls your iron out of walls, one piece every half second, up to 12, and throws it (0.4 s, 6 each) | Iron left out is iron at risk | Haul before it arrives, or let it load up and take the lot |
| **Ram**, a ship's bow on legs | 260 | 5, charges at 16 m/s | Straight charge (0.8 s, 35) | Fast, plated, one direction | Put a wall behind you and it stuns itself for 1.6 s. Or Gaff its back and be towed |
| **Dredger**, a bucket crane | 800 | 2 m/s | Every 6 s drags all iron within 12 m into its mouth (1 s), then spits it (4 a piece, 60 at most) | It has your verb | Feed it. At 12 pieces it jams open for 3 s, and a haul tears them out at double damage |

They are all rigid iron and canvas. That is a look and also a production plan: rotating parts can be animated well by a small team, and hard edges read at distance. They leak brine and lamp oil, never blood.

### Bosses: three exams

- **The Founder** (level 3) fights from inside a bell the size of a house. Outward shots ring off it; returning iron gets in. An exam on the shot.
- **The Lightship** (level 6) walks through the village and burns every sightline it looks along. An exam on the fight.
- **The Owner** (level 10) is never seen whole. It hauls you. An exam on everything.

## Encounters

Build each fight from three roles, then fill the lines with Drudges.

- **A holder** makes one place dangerous: Hatch, Lamplighter, Dredger.
- **A mover** drives you off your spot: Ram, Gannet, Drudges in number.
- **A spoiler** punishes the habit you just formed: Wrecker, Standpipe.

Rules that keep fights fair:

- At most three melee and three ranged attacks wind up at once on the normal setting. Everyone else repositions, loudly.
- Every attack warns by sight and by sound, for at least 0.35 s on any setting.
- An attacker you cannot see makes its sound first and may not land a hit for 0.6 s.
- Enemies aim at where you were 0.15 s ago, so strafing works.
- Everyone's attacks hurt everyone.
- Doors stay open. Put the reason to go in on the far side. The whole game locks the player in three times at most.
- A fight needs two good answers. If every player does the same thing, add a spoiler or cut the fight.

### Health

Hot iron should pay back about half the damage a competent player takes. Start from rule 9 and tune on telemetry. Plates lift health to 150 until it is lost. They reward exploring and never sit inside a fight.

### Difficulty

| Setting | Attacking at once, melee / ranged | Warnings | Damage to you | Who comes |
| --- | --- | --- | --- | --- |
| Slack | 1 / 2 | 30% longer | 60% | Fewer spoilers |
| Neap (normal) | 3 / 3 | As written | 100% | As designed |
| Spring | 4 / 4 | 10% shorter | 130% | One more spoiler in each fight |
| Surge | 5 / 5 | 20% shorter, never under 0.35 s | 130% | Late enemies appear early |

### The tide table

Each level ends on one ruled page: time, par, kills, secrets, longest line, and one sentence. The longest line is the most bodies crossed by one piece in one haul. It is the number players will send each other.

## Levels

Every level has the same spine.

1. **The ebb,** about 60% of the time: out to a landmark seen from the first room.
2. **The turn:** a fight at the far point while the water starts.
3. **The flood,** about 40%: home through the same rooms at new heights, with enemies coming the other way.

Using each room twice is the theme of the game. It also means every room earns its art twice.

| # | Level | Its one idea | What the flood does | Arrives | Look at |
| --- | --- | --- | --- | --- | --- |
| 1 | **Low Water** | Fire past, haul back. A car ferry lies on her side on the salt | Fills the car deck. You climb home through a lounge that was a wall an hour ago | Tack, Drudge | The ships stranded at Moynaq, Uzbekistan |
| 2 | **The Sluice** | Iron passes grilles and bodies do not. Tide gates in series | The gates you opened let the sea in. Currents carry loose iron | Grape, Hatch | The Thames Barrier; the Dutch Delta Works |
| 3 | **Bell Foundry** | A struck bell shakes every piece in the hall loose | Water meets the furnaces. Steam hides the lines and you aim by the hum | Clapper, Standpipe, the Founder | A working bell foundry and its casting pit |
| 4 | **Seven Legs** | Height. Gun forts on stilts joined by catwalks | The lower decks are gone and waves reach the walkways | Gaff, Gannet | The Maunsell sea forts |
| 5 | **The Ear** | A concrete mirror turns a returning piece once instead of fouling it, so lines go round corners | Pools join up. Under water there is no hum | Stitcher, Lamplighter | The sound mirrors at Denge |
| 6 | **Wrecker's Row** | Your iron is never where you left it. A village of upturned boats | Houses float and swing on their moorings | Wrecker, the Lightship | The net shops at Hastings |
| 7 | **White Mine** | Salt pillars break after three hits, so you carve your own lines | Salt dissolves and cover melts | Ram | The Wieliczka salt mine |
| 8 | **Breakers' Yard** | A crane magnet swings over on a clock, takes all set iron and drops it in one heap | Hulls lift off the mud and move | Kedge, Dredger | The ship-breaking beaches at Alang |
| 9 | **Keel** | One room, 120 m of hull ribs: the longest lines in the game | The sea comes in from the far end as a wall | Nothing new | The covered slips at Chatham dockyard |
| 10 | **Slack Water** | The ferry from level 1, on the sea floor. This time something hauls you | It is already here | The Owner | Level 1, from below |

**Plimsoll** is the endless arena. Water climbs a marked line on the hull each round, and the score is how long you stay above it. It opens after level 3.

### The first ninety seconds

Level 1 teaches the haul without a word.

1. You wake on the side of the ferry, holding a Tack with **one rivet**. A Drudge walks out of the dark.
2. You fire. The gun is empty and there is nothing to pick up. The only other button brings the rivet home, and it finishes the Drudge on the way.
3. Two Drudges come down a narrow passage in file. A shot that misses them both still comes home through both. The next one goes through the pair.
4. Behind them is the rack with the other seven rivets, and behind that the first real room. The player already knows the verb.

If nobody presses the second button within ten seconds, the gun tugs toward the rivet and the hum starts. That is the only hint.

### One page before any brush is drawn

- The landmark is visible from the first room.
- The idea is shown where failing is cheap, then used, then twisted, then mixed with the flood.
- There are three secrets: one you can see and not reach, one that needs a strafe jump or the Gaff, and one for looking where nobody looks.
- Arenas hold two to four pillars per 1,000 m². In the bot tests that fouled 17–25% of hauled iron; nine pillars fouled 41%.
- A first run takes about 12 minutes and a confident one about 5.
- The page names the one thing a player will tell a friend about this level.

## World

The team knows this. The player is never told.

- The sea left in one night, forty years ago. People moved down onto its floor: forts, foundries, a village of upturned boats.
- Tonight the tide tables, blank for forty years, show a number.
- You are a salvor. You go out to take back what the sea dropped. Something else is doing the same.
- You are cold all night, and hot iron keeps you going. In level 10 you learn why: you are what was thrown overboard.

It is told by rooms, by objects, by what has changed on the way home, and by one sentence of at most twelve words under each tide table. There are no cutscenes, voice-over or collectible notes. The tone is grave, dry and physical. Comedy comes only from physics.

## Look

**Old surface, new light.** 32 texels per metre on the world and 64 on weapons, unfiltered. Real-time shadows, fog and wet floors on top. The materials are black iron, white salt, wet concrete, grey canvas and tarred wood. A sixth needs a decision.

**The colour law.** Only three colours are saturated, and each means one thing.

| Colour | Means | Used on |
| --- | --- | --- |
| Red lead `#D9432A` | Yours | Hot iron, live threads, your health |
| Sulphur `#F2CB2E` | Theirs | Wind-ups, beams, projectiles, hazards |
| Verdigris `#57B8A6` | The way on | Exits, levers, things that open |

- Everything else stays under 0.04 chroma in OKLCH.
- The rig checks captured frames: at least 97% of pixels above 0.06 chroma must fall within 15° of hue 32, 94 or 180.
- In a colour-blindness simulation the weakest pair is red lead against verdigris. Those two never differ by colour alone: hot iron moves and hums, exits are still and framed.

**Silhouettes.** At the default 100° field of view, a 1.8 m enemy 30 m away is 48 pixels tall on a 1080p screen. Every enemy must be named from a black 48-pixel cut-out within a second.

**The night moves.** It changes brightness and fog and never hue, so the colour law holds. Levels 1–3 are dusk, 4–6 deep night and lamps, 7–9 the grey before dawn. Level 10 is light through water.

**Post-processing** is tone mapping and a light dither, and nothing else.

## Sound

- **Iron is the instrument.** Record or synthesise struck rivets, chain, boiler plate and bells, and build the weapons, the catch and the music from them.
- **Mix order:** threats, the hum, the catch, your shot, everything else. A higher rank ducks the ones below it. The hum carries its message between 200 Hz and 2 kHz, because laptop speakers lose anything lower.
- **Each enemy has five sounds:** idle, wind-up, hurt, death and one of its own. Players should name the enemy blind, eight times in ten.
- **Catches are in tune.** The music publishes its current chord and each catch takes the nearest chord tone. More than ten catches in a tenth of a second merge into one chord.
- **Music** is low brass, struck steel, bowed metal and hand drums, in layers for ebb, contact and flood. No choir, no trailer hits.
- **Under water** everything is muffled and the hum is gone.
- **Loudness** is −24 LUFS, give or take 2, over 30 minutes of play, with true peaks at or below −1 dBTP. That is [PlayStation's console recommendation](https://audiokinetic.com/en/mastering-a-game-with-wwise-part1).

## Interface

- In play: health, iron held / out / stolen, and a crosshair. The crosshair gains a tick for each body on a line, up to four.
- No waypoints. If people get lost, fix the light, the landmark or the verdigris.
- Menus look like a printed tide table: ruled lines, tabular figures, one typeface.
- The first launch asks for field of view, sensitivity, volume, motion and visual cues, then starts level 1.

---

<!-- file: docs/FEEL.md -->

# Feel spec

## Movement

One metre is 32 Quake units. The start values come from the [QuakeWorld](https://github.com/id-Software/Quake/blob/master/QW/client/pmove.c) and [Quake III](https://github.com/id-Software/Quake-III-Arena/blob/master/code/game/bg_pmove.c) source, adjusted for a quicker start and stop. That source is under the GPL. Learn from it, and never paste its code into ours.

| Value | Start | Explore | In Quake | What it changes |
| --- | --- | --- | --- | --- |
| Run speed | 10 m/s | 9–12 | 320 u/s | How far a line moves before you haul |
| Ground acceleration | 12 | 10–15 | 10 | How sharply you start and reverse |
| Friction | 6 | 4–8 | 4, and 6 in Quake III | Stopping distance |
| Stop speed | 3.125 m/s | Fixed | 100 u/s | How cleanly small steps end |
| Jump speed | 8.44 m/s | 8–9 | 270 u/s | Height |
| Gravity | 25 m/s² | 22–28 | 800 u/s² | Weight |
| Air acceleration | 10 | Fixed | 10 | Turning in the air |
| Air cap | 0.94 m/s | 0.6–0.94 | 30 u/s | All of strafe jumping |
| Soft speed cap | 14 m/s, drag 2 per second | 14–17 | None | How fast a master can go |
| Step height | 0.56 m | Fixed | 18 u | What counts as a wall |
| Jump buffer | 100 ms | 60–130 | None | Forgiveness on landing |
| Late-jump grace | 80 ms | 50–120 | None | Forgiveness at edges |
| Ledge assist | 0.35 m | 0–0.4 | None | Forgiveness at the top of a jump |

### What those numbers do

Measured on the reference code below at 120 Hz. The controller must match within 5%.

| Response | Value |
| --- | --- |
| Standstill to 90% speed | 0.10 s |
| Full stop | 0.36 s over 1.3 m |
| Full speed to 90% the other way | 0.17 s |
| Jump height | 1.42 m |
| Time in the air | 0.68 s |
| Flat gap at run speed | 6.8 m |
| Speed after 1, 2, 3 and 4 perfect strafe hops | 13.1, 15.0, 15.5, 15.6 m/s |

### Level metrics that follow

| Feature | Comfortable | Hard | Secret |
| --- | --- | --- | --- |
| Gap | 4.5 m | 6.0 m | 9 m, after two clean strafe hops |
| Ledge | 1.1 m | 1.6 m | Higher, with the Gaff or the Clapper |

- Ceilings over a jump are 3.5 m or more. Corridors are 2.5 m wide to walk and 4 m to fight.
- Arenas are 24–40 m across. The haul is at its best from 15 to 25 m.

### The tick is part of the feel

Strafe jumping gains speed on every tick, so the tick rate changes the game. Without the soft cap, five perfect hops reach 16.6 m/s at 60 Hz, 21.3 at 120 and 24.3 at 240. Fix the simulation at 120 Hz and never offer it as a setting.

### Reference code

```gdscript
class_name MoveKernel
## Quake-lineage ground and air movement, in metres.
## Pure functions: no nodes, no input, no clock. Call once per 120 Hz tick.

const RUN_SPEED := 10.0      # 320 u/s
const GROUND_ACCEL := 12.0
const FRICTION := 6.0
const STOP_SPEED := 3.125    # 100 u/s
const AIR_ACCEL := 10.0
const AIR_CAP := 0.9375      # 30 u/s: the whole of strafe jumping lives here
const JUMP_SPEED := 8.4375   # 270 u/s
const GRAVITY := 25.0        # 800 u/s^2
const SOFT_CAP := 14.0       # above this, speed bleeds
const SOFT_DRAG := 2.0


static func step(v: Vector3, wish: Vector3, grounded: bool, jump: bool, dt: float) -> Vector3:
	# wish: horizontal unit vector, or zero. jump: buffered press, already validated.
	if grounded and not jump:
		v = _friction(v, dt)
		return _accelerate(v, wish, RUN_SPEED, GROUND_ACCEL, dt)
	if grounded and jump:
		v.y = JUMP_SPEED     # no friction on this tick, so a buffered hop keeps its speed
	v = _accelerate(v, wish, AIR_CAP, AIR_ACCEL, dt)
	return _soft_cap(v, dt)


static func _friction(v: Vector3, dt: float) -> Vector3:
	var speed := Vector2(v.x, v.z).length()
	if speed < 0.001:
		return Vector3(0.0, v.y, 0.0)
	var drop := maxf(speed, STOP_SPEED) * FRICTION * dt
	var keep := maxf(speed - drop, 0.0) / speed
	return Vector3(v.x * keep, v.y, v.z * keep)


static func _accelerate(v: Vector3, dir: Vector3, cap: float, accel: float, dt: float) -> Vector3:
	# The cap limits speed ALONG the wish direction; the push still scales with full run speed.
	# That mismatch is Quake's, and it is the point.
	var room := cap - v.dot(dir)
	if room <= 0.0 or dir == Vector3.ZERO:
		return v
	return v + dir * minf(accel * RUN_SPEED * dt, room)


static func _soft_cap(v: Vector3, dt: float) -> Vector3:
	var speed := Vector2(v.x, v.z).length()
	if speed <= SOFT_CAP:
		return v
	var keep := (speed - (speed - SOFT_CAP) * SOFT_DRAG * dt) / speed
	return Vector3(v.x * keep, v.y, v.z * keep)


static func fall(pos: Vector3, v: Vector3, dt: float) -> Array[Vector3]:
	# Half-step gravity: the apex is 1.42 m at 60, 120 or 240 Hz.
	var p := pos + v * dt + Vector3.DOWN * (0.5 * GRAVITY * dt * dt)
	return [p, v + Vector3.DOWN * (GRAVITY * dt)]
```

The arithmetic was checked at 60, 120 and 240 Hz and the syntax with a GDScript parser. It has not yet run inside Godot, so phase 1 starts by testing it there.

## Camera and input

- Read raw mouse motion (`screen_relative`) and apply it to the view on the frame it arrives. No smoothing, no acceleration, never multiplied by frame time. Show sensitivity in centimetres per full turn.
- Interpolate the player's position between ticks, and never the rotation. In Godot, switch interpolation on for the body and off for the yaw node beneath it, as the [engine docs](https://docs.godotengine.org/en/stable/tutorials/physics/interpolation/advanced_physics_interpolation.html) describe.
- Shots leave from the centre of the camera. The tracer starts at the muzzle and joins the true path within 5 m.
- The aim point never drifts. Every kick returns to where the player pointed.
- The default field of view is 100°, adjustable from 80 to 130. The weapon has its own.

| Camera motion | Limit | Timing |
| --- | --- | --- |
| Landing dip | 6 cm | 90 ms to its lowest, gone in half a second |
| Strafe roll | 1.2° | Follows sideways speed |
| Being hit | 2°, away from the source | 40 ms to its peak |
| Shake | 1.5°, rotation only | Trauma from 0 to 1, squared, fading by 1.4 a second |
| Speed push | +4° field of view | Eases in from 10 to 14 m/s |

Each has a slider from 0 to 100, and 0 means none.

### Latency

- A click changes the picture, the sound and the kick on the next rendered frame. The hit itself resolves on the next tick, at most 8.3 ms later.
- Turn off input accumulation, run physics at 120 Hz with interpolation, and offer V-Sync off, on and adaptive. [Godot's guide to input lag](https://docs.godotengine.org/en/stable/tutorials/rendering/jitter_stutter.html) covers each.
- With a variable refresh display, cap frames just under its rate: 138 at 144 Hz.
- At gates 4 and 6, film the screen and the mouse button together at 240 frames a second. Click to flash must stay under 50 ms on a 144 Hz display.

## Weapon kick

One number sets the character of each kick: the time to its peak. A critically damped spring does the rest and is back within 5% after 5.7 times as long.

| Action | Kick | Peak at | Settled by |
| --- | --- | --- | --- |
| Tack | 1.2° | 25 ms | 143 ms |
| Grape | 3.5° | 45 ms | 258 ms |
| Clapper | 2.0° | 40 ms | 229 ms |
| Gaff | 2.5° | 50 ms | 287 ms |
| Stitcher | 0.35° a nail | 15 ms | 86 ms |
| Kedge | 5.0° | 85 ms | 488 ms |
| Haul | 1.5° toward the iron, held while it flies | 60 ms | The last catch |
| Catch | 0.2° a piece, 2.5° at most | 20 ms | 115 ms |

Weapons swap in 0.18 s. A trigger press during a swap or a haul is remembered for 0.12 s.

```gdscript
class_name KickSpring
## Critically damped spring for recoil, landing dip and catch jolts.
## Exact at any frame rate, so 40 fps and 240 fps kick the same way.

var x := 0.0             # degrees (or metres)
var v := 0.0
var omega := 40.0        # 1 / time_to_peak


func kick(peak: float, time_to_peak: float) -> void:
	omega = 1.0 / time_to_peak
	v += peak * omega * exp(1.0)


func step(dt: float) -> float:
	var j := (v + omega * x) * dt
	var decay := exp(-omega * dt)
	x = (x + j) * decay
	v = (v - omega * j) * decay
	return x
```

## Impact stack

| Event | Same frame | Within 50 ms | After |
| --- | --- | --- | --- |
| Shot | Crack and body of the sound, flash for one frame, kick | Tracer | A wisp of smoke, the tail of the room |
| Hit going out | A dull knock that tells the material | Spark or brine; the victim flinches for 80 ms | The piece stays visible where it lodged |
| Hit coming home | A rip, panned along its path | The piece turns hot; the victim snaps toward the haul | A fan of brine along the line |
| Kill | One sound nothing else uses | The victim holds its pose for 40 ms while the world runs on | It comes apart along the line and its lamp goes out |
| Catch | A note in key, a jolt in the hands, the count goes up | Health ticks if the piece is hot | Nothing |
| You are hit | Low thump, view kicks away from the source | A sulphur arc points to the attacker | The health number, one breath |

- **The clock never stops.** Global hit-stop eats mouse movement. Freeze the victim and never the world.
- **Sound comes first.** With the screen off, a player should still know a hit from a miss, out from back, and a kill.
- **Every effect says one thing.** If two say the same, keep the cheaper.
- **Effects get out of the way.** Nothing opaque stays between the player and an enemy for more than 120 ms.
- **Flashes are rationed.** Never more than three a second across a fifth of the screen, in line with [Xbox's photosensitivity guideline](https://learn.microsoft.com/en-us/gaming/accessibility/xbox-accessibility-guidelines/118).

## How to tune

1. Freeze every value but one.
2. Keep the current value as A. Make B at least 15% different, because smaller steps are hard to feel.
3. Let the rig shuffle them. The human plays ten pairs of 20 to 30 seconds and picks one from each pair without knowing which is which.
4. Keep B at 8 of 10 or better. Luck alone gets there about once in 18 tries. For a value you will freeze, ask for 9 of 10, which luck reaches once in 93.
5. Log both values, the score and the human's exact words in `docs/FEEL_LOG.md`.
6. When three challengers in a row lose to A, freeze A.

### What people say and what to check

| They say | Suspect first | Then |
| --- | --- | --- |
| Floaty | More than 0.75 s in the air | No landing sound or dip |
| Slippery | Stopping takes more than 1.5 m | Reversing takes more than 0.2 s |
| Sluggish | More than 0.12 s to reach 90% speed | Smoothed mouse; weapon lagging the view |
| The gun is weak | The first 20 ms of its sound are masked | The victim barely reacts; the kick peaks after 50 ms |
| Messy | More than 30% of iron fouled | Two effects for one event; threads with nobody on them |
| Unfair | A warning under 0.4 s | Attacker off screen and silent; sulphur lost against the background |
| Boring | One weapon or one spot solves it | No spoiler in the fight |
| I got lost | The landmark is hidden | Two exits with equal light |

---

<!-- file: docs/TECH.md -->

# Tech contract

## Stack

One rule is behind every choice: an agent can read it, compare it, build it and test it from the command line. Versions were checked on 24 December 2026.

| Part | Choice | Version | Note |
| --- | --- | --- | --- |
| Engine | [Godot](https://github.com/godotengine/godot/releases/tag/4.8-stable) | 4.8, 10 Dec 2026 | Scenes, resources and scripts are text. MIT licence |
| Physics | Jolt | Built in | The default for new projects since Godot 4.6 |
| Level editor | [TrenchBroom](https://github.com/TrenchBroom/TrenchBroom/releases/tag/v2026.2) | 2026.2, 21 Aug 2026 | Quake-style brushes in text `.map` files, which players can edit too |
| Map import | [FuncGodot](https://github.com/func-godot/func_godot_plugin/releases/tag/2025.12) | 2025.12, 28 Dec 2025 | Listed for Godot 4.5. Prove it on 4.8 in phase 0 |
| Tests | [GUT](https://github.com/bitwes/Gut) | 9.7.1, 10 Jul 2026 | Lists Godot 4.7. Prove it on 4.8 in phase 0 |
| Models | Blender | The current long-term release | Driven by Python scripts kept in the repository |

**Fallback.** If FuncGodot or GUT still fails on 4.8 after one session of work, pin Godot 4.7.2 (18 August 2026) and log it. The game can live without 4.8's allocation-free physics queries. It cannot live without the level pipeline.

Change versions only between phases.

### Project layout

```text
kedge/
  CLAUDE.md            standing instructions
  RIGHTS.md            every outside asset: source, author, licence, date
  docs/                BIBLE FEEL TECH RIG GATES SHIP STATE DECISIONS FEEL_LOG CUTS PRIOR_ART
  docs/engine-api/     reference dumped from the pinned engine
  prompts/             phases.md, critics.md, loops.md
  .claude/agents/      one file per critic
  tools/               smoke, check, capture, report, Blender scripts
  evidence/            one folder per gate: captures, charts, logs
  attic/               work set aside, never deleted
  game/                the Godot project
    sim/               tick loop, player, iron, enemies, damage. Nothing visual
    show/              view model, effects, animation, camera, interface
    sound/             buses, hum, catch notes, music
    data/              movement.cfg weapons.cfg enemies.cfg levels.cfg
    maps/              .map sources and entity definitions
    art/               textures, models, materials
    tests/             rule tests and golden replays
    addons/            func_godot, gut
```

## Simulation

One tick is 1/120 of a second and always runs in this order.

1. Input snapshot: buttons, and the exact view angle at the moment of each click
2. Player
3. Iron
4. Enemy decisions, a quarter of the enemies each tick
5. Enemy movement
6. Projectiles and areas
7. Damage and deaths, from one queue in a fixed order
8. Events published for `show/` and `sound/`

- `show/` and `sound/` read the simulation and never write to it. Delete both and a fight still ends the same way.
- Randomness comes from seeded streams, one per system. Effects have their own, so a spark can never change a fight.
- Time is a whole number of ticks. Entities have whole-number ids.

### Player collision

- Write the slide yourself on `PhysicsServer3D.body_test_motion`. Do not use `move_and_slide` for the player.
- Use an upright cylinder, 0.4 m in radius and 1.75 m tall. A capsule's round foot slides off ledges. If the cylinder jitters in phase 1, use an axis-aligned box as Quake did.
- Slide at most four times a tick, clipping velocity against up to five planes. Step up 0.56 m. Snap down 0.3 m when walking off a small drop. Ground is walkable up to 45.6° (normal 0.7).

### Iron

- All 82 pieces exist from the start of a level. Nothing is spawned in a fight.
- One script owns them, as arrays. Meshes are pooled and follow.
- The states are those in BIBLE. An illegal change of state is an error that names the tick.
- Sweep from the last position to the next and never test a single point. Use a ray against the world and a 0.25 m sphere against bodies.
- Use 4.8's allocation-free queries, `intersect_ray_into` and `cast_motion_into`.
- For threads and the hum, test each resting piece against the world 20 times a second, staggered. Find the bodies on a line with plain geometry.
- Check on every tick that held + out + stolen equals capacity for each weapon.
- Budget: 0.5 ms a tick with every piece in the air. If profiling shows it cannot be met, move this one file to C++ and nothing else.

```gdscript
class_name HaulKernel
## One tick of a piece on its way home.
## Pure pursuit: it steers for where you are, never for enemies.

const LAUNCH := 10.0
const ACCEL := 110.0
const MAX_SPEED := 60.0
const CATCH_RADIUS := 1.2


static func step(pos: Vector3, speed: float, chest: Vector3, dt: float) -> Dictionary:
	var to_chest := chest - pos
	var gap := to_chest.length()
	if gap <= CATCH_RADIUS:
		return {"caught": true, "pos": pos, "speed": speed}
	var s := minf(speed + ACCEL * dt, MAX_SPEED)
	return {"caught": false, "pos": pos + to_chest / gap * minf(s * dt, gap), "speed": s}
```

This version is written to be read. The shipping one writes into the arrays instead of returning a dictionary.

## Enemies

- Each type is a table-driven state machine with at most eight states. Senses, steering and attack permits are shared; attacks are not.
- An enemy needs a permit to start a wind-up. Permits favour enemies on screen, three to one.
- Paths come from a navigation mesh baked per level, at most four requests a tick. With a clear line of sight, steer directly.
- At most 40 enemies are active. The rest sleep.

## Frame budgets

|  | Desktop, RTX 3060 class, 1440p | Steam Deck, 1280 × 800 |
| --- | --- | --- |
| Target | 120 fps | 60 fps |
| Slowest 1% of frames | 90 fps | 50 fps |
| Processor time per frame | 6.0 ms | 12 ms |
| Graphics time per frame | 7.5 ms | 14 ms |

On the desktop the processor's 6.0 ms splits into 2.2 for one tick, 2.0 for presentation, 0.5 for sound and interface, and 1.3 spare. The tick splits into player 0.2, iron 0.5, enemies 0.9, projectiles 0.2 and everything else 0.4.

The 7.5 ms of graphics splits into shadows 1.5, solid geometry 2.4, fog 0.9, transparent effects 1.2, ambient occlusion and reflections 0.7, post-processing and interface 0.5, and 0.3 spare.

- Use the Forward+ renderer, with one shadowed sun or moon and at most six shadowed lamps in view.
- Load every material and effect behind the loading screen, so nothing compiles during a fight.
- Bake occluders from the brushes. Batch debris.
- Measure on the real machines. A fast development computer hides everything.

## Sound engine

- Buses are Threat, Iron, Weapons, World, Music and Interface. Ducking follows the mix order in BIBLE.
- There are 48 voices. Steal the quietest World voice first and never a Threat.
- Output latency starts at Godot's default of 15 ms. Try 10 ms on every target machine and keep the lowest that never crackles.
- Each piece of music carries a chord track: a text file with beats and the notes of each chord.

## How assets get made

| Asset | Method | Check |
| --- | --- | --- |
| Level geometry | Brushes in `.map`: laid out by the agent, finished by hand in TrenchBroom | Fun while grey; sizes from FEEL |
| World textures | Your own photographs or CC0 scans such as ambientCG and Poly Haven, all put through one script that sets 32 texels a metre and the same short colour ramp | Tiles four by four without a visible repeat; colour law |
| Enemies | Rigid parts built in Blender by script from measured references, then corrected by eye | Named from the 48-pixel cut-out |
| Enemy motion | Key poses for each part, held at 15 poses a second, with springs in between | The wind-up can be read from one still frame |
| Weapons and hands | A human artist if there is money for one thing. Gloved hands, few poses | Looks right at 80° and at 130° |
| Effects | Small sprites and ribbons in the three signal colours. Godot 4.8's `Trail3D` for iron in flight | Says one thing |
| Sound | Recorded metal first: a hammer, a chain, a bell, a boiler door. Synthesis fills the gaps | The blind test in BIBLE |
| Music | A composer, or layers built from the same recorded metal | In key with the catches |

- **One script for every texture.** Sources never match by themselves. The shared ramp and scale are what make them one place.
- **Reference before geometry.** Each family of assets starts with a sheet of real photographs and one sentence on what is being taken from them.
- **Generated images, models or audio** go through the same scripts, get the same line in `RIGHTS.md`, and are disclosed.
- **Placeholders are ugly on purpose:** flat magenta, with the word TEMP. Nobody ships what nobody can overlook.

## Data

- Tunable values live in `.cfg` files read with Godot's ConfigFile: sections, comments and typed values that a modder can follow.
- Loading checks every key. A missing or unknown key is an error that names the file and the key.
- In development builds, saving a file applies it to the running game.

```ini
; weapons.cfg
[tack]
pieces=8
damage_out=18
damage_back=32
interval=0.25
speed=180.0
kick_degrees=1.2
kick_peak=0.025
arrives_in_level=1
```

## Replays

- A replay holds the input snapshot of each tick, the seed, the build id, a hash of the data files, and a hash of the game state every 120 ticks.
- On one platform the same code must end in the same state, so a refactor keeps every hash. A change that is meant to alter play re-records the golden replays and says so in the commit. Nothing is promised across platforms or engine versions, so keep old replays as video.
- Replays drive the tests, the captures, the trailers, the speedrun boards and half the bug reports.

## Saves

- Quick save works anywhere outside the three locked fights. The game also saves at the start of a level and at the turn.
- Every save carries a version number, and every version has a test that loads it.

## Mods

- The game loads folders from `user://mods/`: maps, textures, sounds and `.cfg` overrides.
- Scripts in a mod are code running on a stranger's computer. They stay off until the player turns them on for that one mod, after a plain warning.
- The console is open to everyone, and every tunable is a console variable. Cheats mark the run and keep it off the boards.

## Code

- Names come from the design: `iron`, `haul`, `thread`, `permit`. If the code and the bible use different words, one of them is wrong.
- Tests state what a player would see: "three rivets fired past a Hatch and hauled home kill it from behind".
- Comments explain why. The code already says what.
- `tools/check` formats and lints with gdtoolkit.
- Split a file when it holds two owners of state. Length alone is not a reason.

---

<!-- file: docs/RIG.md -->

# Test rig

## What the agent can check alone

| Question | How | Pass |
| --- | --- | --- |
| Does it behave? | Rule tests and golden replays | All green, and the same hash twice |
| Does it still feel the same? | Step inputs through the controller, compared with FEEL | Within 5% |
| Is the haul worth using? | Three bots, 500 seeded fights in each arena | Line-seeker clears 10% faster than empty-hauler, which clears 20% faster than reloader |
| What does it look like? | Frames from a replay on one contact sheet | The colour law, the silhouette test and the five questions below |
| What does it sound like? | The WAV from the same replay: loudness and spectrogram | −24 ±2 LUFS, peaks at or below −1 dBTP, wind-ups visible above the music |
| Does it hold up? | Thirty minutes of bots with memory and frame times logged | No errors, no growth, budgets met |

### Commands

```bash
# once per machine: import assets, then dump the API reference of the pinned engine
godot --headless --path game --import
mkdir -p docs/engine-api evidence/p2
godot --headless --doctool docs/engine-api

# rule tests
godot --headless --path game -s res://addons/gut/gut_cmdln.gd -gdir=res://tests -ginclude_subdirs -gexit

# golden replays: same inputs, same ending
godot --headless --fixed-fps 120 --path game -- --replay=res://tests/golden --verify

# bots: 500 seeded fights to a CSV
godot --headless --fixed-fps 120 --path game -- --bots=arena_a --runs=500 --out=../evidence/bots.csv

# twenty seconds of a replay as PNG frames plus a WAV
godot --path game --resolution 1920x1080 --fixed-fps 60 --quit-after 1200 \
  --write-movie ../evidence/p2/run.png -- --replay=res://tests/golden/p2.rep

# contact sheet, then loudness
ffmpeg -i evidence/p2/run%08d.png -vf "select='not(mod(n,100))',scale=480:-1,tile=4x3" -frames:v 1 evidence/p2/sheet.png
ffmpeg -i evidence/p2/run.wav -af ebur128=peak=true -f null -
```

Everything after the lone `--` is ours and gets built in phase 0. Headless mode draws nothing, so captures need a window or a virtual display. The word godot stands for the path to the pinned editor. On Windows, use Git Bash, which comes with Git.

### Looking at a frame

Open the sheet before reading any description of it. Answer in writing.

1. Where does the eye go first? Is that the threat, the line or the way on?
2. What is the weakest thing in the frame?
3. Which other game could this be from?
4. Which pixels break the colour law?
5. What could be removed?

### Bots

- **Reloader** only ever goes slack. **Empty-hauler** hauls when its guns run dry. **Line-seeker** moves to the best line first.
- All three react in 0.2 s, miss by about 1.5° and see only what is in front of them.
- Bots find imbalance, soft locks and regressions. They cannot find fun, and no bot result closes a gate by itself.
- Watch the trend: no weapon above 45% of kills, no enemy that never hurts anyone, clear times within 15% of last week.

### Telemetry

Log as local text: position four times a second, shots, hauls, bodies per haul, fouled share, the source of every wound, deaths. The report draws them on the level's plan. Nothing leaves the computer unless the player opts in.

## Human feel tests

Headphones, sound on, their own mouse, ten minutes. Do not explain, defend or help. Write down what people do first, then what they say, word for word.

| Gate | Who | Say only this | Watch for | Ask |
| --- | --- | --- | --- | --- |
| 1 | You | Nothing | Do you still move for fun after three minutes? Do you repeat one jump for its own sake? | What did you want to do and could not? |
| 2 | Three strangers | "Play this." | Time to the first haul through an enemy on purpose. Do they restart unasked? | How does the gun work? |
| 3 | You and one strong player | "Play all eight fights twice." | Does the second run use different weapons? | Which weapon would you throw away? Which enemy do you hate, and why? |
| 4 | Five strangers | "This is a game. Play." | Where they stop, get lost, or lean in | What would you tell a friend this is? |
| 5 | Two new players for each level | Nothing | Time lost standing still | What do you remember? |
| 6 | Five new players, one of whom relies on the accessibility options | Nothing | The first five minutes and the last five | What nearly made you stop? |

A stranger who has heard the idea no longer counts for gate 2. Spend them carefully.

---

<!-- file: prompts/phases.md -->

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

---

<!-- file: prompts/critics.md -->

# Critics

Ten reviewers who did not build what they review. In phase 0 the agent turns this tab into one file per critic in `.claude/agents/`. Each starts with the shared rules, except the cold player, who must not know there is a spec. The header format is [Claude Code's](https://code.claude.com/docs/en/sub-agents). In another tool, paste a critic into a fresh chat with the evidence attached.

## Who runs when

| Gate | Critics |
| --- | --- |
| 1 | Feel, performance, breaker |
| 2 | Feel, combat, sound, cold player |
| 3 | Combat, breaker, sameness, producer |
| 4 and 6 | All ten |
| 5, each level | Level, art, sound, performance, cold player |
| 7 | Breaker, producer, and the cold player on the store page |

## Shared rules

```text
You did not build this. You get the evidence and the spec. You do not get the builder's
reasons, and you should not ask for them.

- Look at the evidence before you read any description of it.
- Report at most five problems, worst first. For each one give: what you saw, with the
  file and the frame or time; which line of the spec or which player it hurts; the
  smallest change that fixes it; how sure you are.
- If the evidence cannot support a judgment, say what is missing. That is a finding.
- No praise. No score without an anchor from docs/GATES.md.
- If nothing is severe, say so in one line. Do not invent problems to fill the list.
- Change nothing. You report and the builder fixes.
```

## The ten

### Feel

```text
---
name: feel-critic
description: Judges movement, weapons, camera and the haul from measurements, replays and blind-test logs. Use after any change to a FEEL value and at gates 1, 2, 4 and 6.
tools: Read, Glob, Grep, Bash
---
Read docs/FEEL.md, docs/FEEL_LOG.md, the response measurements and the replay captures.
- Which measured response is more than 5% from the spec, and does the log show that
  somebody chose that?
- Step through the frames from input to effect. What starts late, comes out of order, or
  says the same thing twice?
- Which claim of "better" has no blind test behind it?
- Watch once without sound, then listen once without looking. What stops being clear?
- What would a Quake player try in the first minute that does not work here?
```

### Combat

```text
---
name: combat-critic
description: Judges fights, weapons and enemies from bot results, the weapon matrix, telemetry and replays. Use at gates 2, 3, 4 and 6 and after roster changes.
tools: Read, Glob, Grep, Bash
---
Read the haul, arsenal, bestiary and encounters in docs/BIBLE.md, then the data.
- Write the best answer to each fight in one sentence. If two fights share a sentence,
  one of them is filler. Name it.
- Which weapon wins too much? Which is carried and never used? Which enemy is solved the
  same way every time?
- Where is standing still, hiding in a doorway or endless circling the best play?
- Where does the player lose health to something they could not have read?
- Does the haul decide the fight, or only finish it?
```

### Level

```text
---
name: level-critic
description: Judges one level from its plan, heatmap, captures in order of play and one-page brief. Use for every level at gates 4, 5 and 6.
tools: Read, Glob, Grep, Bash
---
Start with the plan and the heatmap, then the captures, and the brief last.
- State the level's one idea. Did you learn it from the play or from the brief?
- Sketch the way home from memory. What changed, and did it change what the player does?
- Where do the tracks show people standing still?
- Which room could disappear without anyone noticing?
- Is each secret hinted at, and is each found in a different way?
- Would another level's rooms fit here unchanged?
```

### Art

```text
---
name: art-critic
description: Judges frames without knowing what they are meant to show. Use before and after every art pass and at gates 4, 5 and 6.
tools: Read, Glob, Bash
omitClaudeMd: true
---
Write your first impression of each frame before opening docs/BIBLE.md.
- Answer the five questions in docs/RIG.md, "Looking at a frame".
- Name each enemy from its black 48-pixel cut-out. Say how long it took and what it was
  confused with.
- Which surface, prop or light has no reason to be in this place?
- Where does the light come from, and what is it for?
- Which frame would go on the store page, and which would lose the sale?
- Are two real-world references named for each family of assets, and does it show?
```

### Sound

```text
---
name: sound-critic
description: Judges rendered audio with spectrograms, loudness and an event list. Use at gates 2, 4, 5 and 6 and after every sound pass.
tools: Read, Glob, Bash
---
Work from the WAV files first and open the event list second.
- Mark the events you can hear. Which ones on the list did you miss?
- In the busiest ten seconds, do wind-ups stand clear of everything else? Give
  frequencies and levels.
- Which sounds share the same first 50 ms and could be mistaken for each other?
- Are the catches on the chord the music is playing?
- Where does this level need silence?
- Is loudness on target, and are true peaks under the limit?
```

### Performance

```text
---
name: performance-critic
description: Judges frame-time logs and profiles against the budgets. Use at gates 1, 4, 5 and 6 and after any new system.
tools: Read, Glob, Grep, Bash
---
Read the frame budgets in docs/TECH.md.
- Which budget line is over, on which machine, and by how much?
- What was happening in the slowest 1% of frames?
- Did anything allocate, load or compile during a fight?
- What is the cheapest change that gives back the most time without anyone seeing it?
- Which optimisation in the code has no measurement behind it? It should go.
```

### Breaker

```text
---
name: breaker
description: Tries to ruin the build. Use at gates 1, 3, 4, 6 and 7 and whenever a system is called finished.
tools: Read, Glob, Grep, Bash
---
Use the running build through scripted input and the console.
- Leave the level. Get stuck. Lose iron for good. Skip a fight. Reach the exit early.
- Save at the worst moment. Alt-tab in the middle of a haul. Change resolution in a
  fight. Unplug the gamepad. Die on the exit trigger.
- Run at 30 and at 500 fps, under a Turkish system locale, with accented letters in the
  user name, and with a save folder that cannot be written.
- For each break give the replay, the severity, and whether a speedrunner would love it.
```

### Cold player

```text
---
name: cold-player
description: Plays the part of someone who knows nothing. Use at gates 2, 4, 5, 6 and 7 on frames, prompts and the store page.
tools: Read
omitClaudeMd: true
---
You have never heard of this game. You get frames, descriptions of sounds and button
prompts, in order. Open no project documents.
Describe each moment: what you think you see, what you think you should do, what you
expect to happen, and what confuses you. When you guess wrong, say what misled you. Say
when you would stop playing.
```

### Sameness

```text
---
name: sameness-critic
description: Hunts for anything generic in design, art, sound, words and code. Use at gates 3, 4 and 6 and on any batch of new content.
tools: Read, Glob, Grep
---
You have a long memory for other games, films and asset packs. For each item you get,
name what it reminds you of. If a name comes at once, it fails the title test.
- What looks like a first idea?
- Where was the same solution used twice?
- Which sentences read as if a machine wrote them? Quote them and cut them.
- Which code exists only because such code usually exists?
- What in this build could only have come from this game? If the list is short, say so.
```

### Producer

```text
---
name: producer
description: Checks scope, cost, risk and the load on the human. Use at gates 3, 4, 6 and 7, after each episode and once a week.
tools: Read, Glob, Grep, Bash
---
Read docs/STATE.md, docs/DECISIONS.md, docs/CUTS.md, the phase prompt and the commit log.
- What was built that the phase did not ask for?
- At the current cost per minute of finished play, what will the rest cost? Show the sum.
- Which three things carry the most risk, and why are they not being tested now?
- What should be cut today?
- Is the human being asked for too much, or for the wrong thing?
```

---

<!-- file: prompts/loops.md -->

# Working loops

Short prompts for the days between gates. Replace anything in \[brackets\].

### Next step

```text
Read docs/STATE.md. Take the first task that is not blocked. In three lines, tell me what
a player will notice, how you will prove it, and what you will not touch. Build the
smallest version, run it, look at the result and fix what is wrong before you report.
End with the path to the evidence and one thing for me to try.
```

### Tune a feeling

```text
I felt: "[your words]". Use the table at the end of docs/FEEL.md to turn that into two or
three measurable suspects. Measure them in this build. Change the likeliest one by at
least 15%, set up a blind A/B of ten pairs, and change nothing else.
```

### Five options

```text
I need [thing]. Write the obvious version in one line and set it aside. Then give me five
that differ in how they work, not in how they look. For each: the decision it puts in the
player's hands, what it replaces, and the cheapest test. Run the title test on all five.
Pick one and say what would change your mind. Do not build yet.
```

### Look again

```text
Capture [moment] from its golden replay and make a contact sheet. List the five worst
things in it, as an art director who dislikes it would. Fix the worst one. Capture the
same replay again and show me both sheets with the one change named. Repeat at most three
times, then stop.
```

### Kill a bug

```text
[What happens]. First reproduce it as a replay or a failing test and show me the failure.
Find the cause and not the nearest symptom: in two sentences, why did it happen, and why
did no test catch it? Fix it, keep the test, run tools/check. If the bug turns out to be
fun, tell me before you fix it.
```

### Cut

```text
List what a player would not miss if it vanished tonight. For each: what it costs to keep
and what breaks if it goes. Put the cuts in order. After my yes, remove the code, data,
assets, tests and docs, and log it in docs/CUTS.md.
```

### Unstick

```text
Stop trying. Write down what we want, the attempts so far and what each one proved, and
what we believe without having checked. Check the cheapest belief first. Then give me two
approaches that share none of the failed assumptions, and the option of not doing this at
all.
```

### Digest a playtest

```text
Here are notes from [n] testers. Separate what they did from what they said. Group by
moment in the level. For each problem: how many hit it, what they were trying to do, the
cause you suspect and the evidence. Set their proposed solutions aside until the problem
is clear. Give me the three fixes that matter most and nothing else.
```

### Hand over

```text
This session is about to end. Rewrite docs/STATE.md so that an agent who has read only
CLAUDE.md can carry on in five minutes: the command to run, what is half done and where,
what you were about to try, and the traps you found. Then read it as that agent would and
fix whatever is unclear.
```

### Weekly review

```text
Play this week's build through the golden replays and compare it with last week's
evidence. What got better for the player? What got worse? What did we build that nobody
needs? What is the riskiest thing we have not tested? What should we stop doing? One page.
End with next week's three tasks and the one you would drop first.
```

---

<!-- file: docs/GATES.md -->

# Gates

A gate has three answers. **Pass:** freeze what was proven and go on. **Fix:** at most three rounds, then choose one of the other two. **Kill:** change or drop the idea, and log it.

## What each gate needs

| Gate | The machine shows | People show | Kill or turn when |
| --- | --- | --- | --- |
| 0 Rig | Smoke test under 60 s. Twenty replays, twenty matching hashes. A build broken on purpose is caught. Both exports start | You move a slider and the running game changes | The `.map` pipeline fails on both engine versions. Change the level pipeline before anything else |
| 1 Movement | Response within 5% of FEEL. 120 fps in the yard, slowest 1% included | You still move for fun after three minutes. Your preset wins at least 8 of 10 blind | Three rounds and you still stop moving. Go back to Quake's own values and start from there |
| 2 First fight | Bots rank reloader, empty-hauler, line-seeker. Iron adds up through 500 fights. 10–30% fouled | At least two of three strangers haul through an enemy on purpose within five minutes, untold. Two restart unasked | Strangers still use the haul as a reload after three rounds. Change the haul, not the tutorial. If a second design fails too, run the concept forge in tab 11 |
| 3 Grammar | Every weapon is best against something. None above 45% of kills. Two good answers to each of the eight fights | You and a strong player name different favourite weapons. Nobody asks for ammo | You cannot say what to cut. Then the roster has not been tested enough to pass |
| 4 Slice | Budgets met on both machines. Colour law 97%. Loudness on target. Thirty minutes without an error | Four of five finish. Three want the next level or replay unasked. Four mention the haul when they describe the game | People like it and nobody replays it. Fix the fights before building more levels |
| 5 Each level | The slice's machine checks. Three secrets. The flood changes the route | Two new players finish without help and lose under a minute standing still | The idea has failed twice. Replace the idea |
| 6 Polish | Ten hours of bots without a crash. Every option works. `RIGHTS.md` complete | Five new players finish the first three levels, one of them using the accessibility options | Something is unfinished. Cut it |
| 7 Release | Store checks pass. A clean machine runs it. The patch path works both ways | You play the store build and would pay the price | Any earlier gate has slipped back. Move the date |
| 8 Long tail | The map kit builds from public files alone | A stranger releases a map without asking you anything | Nobody makes maps. Fix the kit before running a contest |

## Quality scorecard

Score from 1 to 10 against these anchors, at gates 4 and 6. Report the lowest score and never the average. To ship, nothing is under 7, and at least two scores are 9, in things only this game has.

|  | 4: seen everywhere | 7: honest to sell | 9: people still talk about it |
| --- | --- | --- | --- |
| Movement | It works, at the engine's defaults | Players move for its own sake | Strangers post tricks we did not design |
| Weapons | Loud, shaky and alike | Each has a job and a sound you know blind | People argue about which is best |
| The haul | A reload with a trail | Players move to aim it | They plan two hauls ahead and share the clip |
| Enemies | The same body with more health | Each forces a different move | Their names become shorthand for a problem |
| Fights | Waves | Two good answers each | Replayed after the game is finished |
| Levels | Rooms and corridors | You could draw one from memory | Other mappers imitate them |
| Look | Effects on grey boxes | Any frame is recognisable without the logo | The black silhouettes are enough |
| Sound | A library pack | You can play ten seconds blind | The catch gets used as a ringtone |
| Performance | Fine on the development machine | Targets held, slowest frames included | It runs on machines we never planned for |
| First five minutes | Text boxes | Hauls on purpose, untold | Nobody quits before the first flood |

---

<!-- file: docs/SHIP.md -->

# Ship and outlive

## Store rules

Checked on 24 December 2026. Read them again on the day you submit.

- **AI disclosure.** Steam's [content survey](https://partner.steamgames.com/doc/gettingstarted/contentsurvey) asks how AI was used and must be filled in before review. Since January 2026 it [concentrates on content that players see or hear](https://www.pcgamer.com/software/ai/steam-updates-ai-disclosure-form-to-specify-that-its-focused-on-ai-generated-content-that-is-consumed-by-players-not-efficiency-tools-used-behind-the-scenes/), not on coding helpers. Decide in phase 4 which finished assets are AI-made, record each in `RIGHTS.md`, and disclose exactly that.
- **AI is not a selling point.** [Almost half of the games released on Steam in October 2026](https://dexerto.com/gaming/almost-half-of-all-new-steam-games-use-ai-now-3423933) disclosed it. The haul is what makes this one different.
- **Next Fest comes once.** [A game can take part in one edition](https://partner.steamgames.com/doc/marketing/upcoming_events/nextfest), with a public store page and a playable demo. Do not spend it before gate 4 has passed.
- **Rights.** Every texture, sound, font and model has a line in `RIGHTS.md`. No line, no ship. No other game's name, art or sound appears in the build or on the store page.
- **The title.** Clear KEDGE with a proper trademark search, or rename it, before the store page exists.

## Accessibility

All of this is in the slice, not added at the end.

- **Motion:** separate sliders for shake, kick, roll, landing dip and the field-of-view push. Zero means none.
- **Flashes:** rationed by default, with a stronger reduced-flash setting.
- **Colour:** every signal also has a shape, a movement or a sound. Three presets, and custom colours.
- **Hearing:** the hum, the catch and every warning have a visual twin. Captions for sounds that matter, with their direction.
- **Hands:** every input can be remapped, haul and slack can be toggles, there is a one-handed layout, and the gamepad has aim assist and gyro.
- **Time:** game speed from 70 to 100%. The tide table notes it and does not scold.
- **Difficulty in parts:** damage, warnings and the number of attackers can be set on their own.
- **Reading:** interface scale from 100 to 200%, and no text under 24 pixels at 1080p.
- **First screen:** these settings appear before anything flashes or moves.

## Outliving the launch

Doom and Quake lasted because players could take them apart. Doom's source [came out in December 1997](https://www.doomwiki.org/wiki/Doom_source_code) and the first port built on it appeared the same day; Quake's [followed in 1999](https://www.pcgamer.com/the-legacy-of-quake-20-years-later). Each reason they are still played becomes a requirement here.

| Why they are still played | What this game ships | Built in |
| --- | --- | --- |
| Anyone could make a map | `.map` files, public entity definitions and a commented level | Phase 5, published in 8 |
| The source was opened | A dated promise to release the game code. You choose the date and the licence | Phase 7 |
| Runs could be recorded and compared | Replay files, a timer, par times, a ghost of your best run | Phase 4 |
| Settings were text and a console | `.cfg` files and an open console | Phase 0 |
| The rules never changed under you | A fixed tick, fixed spread, and old values kept behind a switch | Phases 1 and 8 |
| They ran on almost anything | A low setting for weak machines, full play offline, no launcher, no account | Phase 6 |
| There was always a harder way to play | Surge, Plimsoll, the longest line, secret routes for speedrunners | Phases 5 and 6 |

### The promise on the store page

> It runs offline, for good. Make maps for it, record it, break it. We will not patch the fun out.

---

<!-- file: prompts/swaps.md -->

# Swaps

## Another engine

The design, the numbers, the tick order and the gates stay. Only TECH and RIG are rewritten.

|  | Unreal Engine 5.8 | Unity 6 | Web: TypeScript and three.js |
| --- | --- | --- | --- |
| Simulation | A C++ module with its own fixed tick | A C# assembly that does not touch the engine | A plain TypeScript package |
| Tunable values | CSV or JSON tables | JSON | JSON |
| Levels | Generated from text by Python editor scripts | A `.map` importer | `.map` files read at build time |
| Main risk for an agent | Blueprints and assets are binary, so it cannot read or merge them | Scenes are text, but tied together by ids that break when edited by hand | You write collision, sound and tools yourself |
| Choose it when | You have a technical artist and want the richest image | You already know Unity | You want to share a link this week |

Epic calls 5.8 the [last major Unreal 5 release it has planned](https://www.unrealengine.com/news/state-of-unreal-2026-top-news-from-the-show). It ships an experimental plug-in that connects AI models to a project, and early access to Unreal 6 is targeted for the end of 2027.

```text
We are using [engine and version] instead of Godot. Rewrite docs/TECH.md and docs/RIG.md
for it and keep every heading. The tick order, the iron rules, the budgets and the tests
stay. Change only how they are met.

1. Read the current documentation for this engine and version. List every line in the two
   files that is specific to Godot, its replacement, and the page you took it from.
2. Keep rules and numbers in text that can be read and compared. Where the engine prefers
   binary assets, keep the truth in text and generate the assets from it.
3. Name the three largest risks of this engine for an agent and the test that would expose
   each one early.
4. Run phase 0 again from its first step. Nothing else starts until gate 0 passes.
```

## Another game idea

Use this if gate 2 kills the haul twice, or if you want a rule of your own. It replaces BIBLE and nothing else.

```text
THE CONCEPT FORGE

We need one rule that a first-person shooter can be built on. A setting is not a rule. A
mood is not a rule.

1. Write the twelve most obvious answers, one line each. They are now banned.
2. Write twelve more in this form: "The player can ___. It costs ___. So they ___."
   Take them from trades, sports, tools and natural forces, never from games.
3. Kill with these tests and give each one's cause of death.
   - Hands: the player does it. The story does not do it for them.
   - Feet: it changes where the player wants to stand.
   - Four sizes: the same shape fits a shot, a fight, a level and an ending.
   - Silent clip: eight seconds without sound or text explain it.
   - Subtraction: it makes at least two standard systems unnecessary.
   - Depth: you can name three things a player might do with it in month two.
   - Size: two people can finish the game.
4. For the three that are left, write thirty seconds of play, moment by moment, once for a
   beginner and once for a master. If the two read alike, the rule has no depth.
5. Search for games that already do it. Say what they do and what is still open. If
   nothing is open, drop it.
6. Build a quick 2D bot sketch of each: ordinary shooting, careless use of the rule,
   skilled use. Keep a rule only if careless use beats ordinary shooting by 20% and
   skilled use beats careless use by 10%.
7. Show me the three with their numbers and your pick. I choose.
8. Rewrite docs/BIBLE.md around the winner under the same headings. Every enemy is a
   question about the rule, every weapon an answer, and every level one new thing to
   think about.
9. Go to phase 2. Movement carries over.
```

For comparison, the haul scored 30% and 12% on step 6.

## Another AI tool

- **Claude Code** reads `CLAUDE.md` by itself and finds the critics in `.claude/agents/`.
- **Most other coding agents** read `AGENTS.md`. Save tab 01 under that name. If the tool has no helper agents, run each critic in a new chat.
- **A chat window only.** Paste tab 01, then the parts of BIBLE and FEEL that the phase names, then the phase prompt, then the text below. You become the agent's hands. That is workable through phase 2 and painful after it.

```text
You cannot run anything here. I am your hands. Give me one complete file at a time with
its path, then the exact command to run and what I should see. Wait for my result before
the next file. When you need to judge a picture, ask me for a screenshot. When you need a
number, give me the code that prints it. Do not say that something works until I have
told you what happened.
```

---

<!-- file: docs/STATE.md -->

# State

**Phase:** 0, the rig. Nothing is built yet.

**Works:** nothing in the engine. A 2D sketch of the haul runs outside it: `tools/sketch/haul_arena.c`.

**Broken or unknown**

- FuncGodot 2025.12 and GUT 9.7.1 have not been proven on Godot 4.8.
- The reference code in FEEL and TECH parses, and its arithmetic was checked outside the engine. It has not run inside Godot.
- The title is not cleared.

**Next three tasks**

1. Phase 0, step 1: compatibility.
2. Dump the engine's API reference into `docs/engine-api/`.
3. The fixed loop, the first replay, and a check that can fail.

**Open questions for the human**

- What is the slowest computer the game must run on?
- Is there money for a human artist, and what should it go to first?
- Which three strangers will you keep unspoiled for gate 2?

---

<!-- file: docs/DECISIONS.md -->

# Decisions

Newest first. Every line says how to undo it. "Sketch" means `tools/sketch/haul_arena.c`: a 2D bot fight, good for finding out whether a rule pays and useless for finding out whether it is fun.

| Date | Choice | Reason | How to undo it |
| --- | --- | --- | --- |
| 2026-12-24 | Working title KEDGE | To kedge is to move a ship by hauling on its own anchor, which is the game. No game by that name turned up in a quick store search. A French business school uses it | Rename in `game/data/` and the docs. Do it before a store page exists |
| 2026-12-24 | Godot 4.8, with 4.7.2 as the fallback | Text scenes and command-line builds suit an agent. 4.8 adds physics queries that allocate nothing | Pin 4.7.2 between phases |
| 2026-12-24 | Simulation fixed at 120 Hz | Strafe jumping depends on the tick: five perfect hops reach 16.6 m/s at 60 Hz, 21.3 at 120 and 24.3 at 240 | Do not. Every value in FEEL would need tuning again |
| 2026-12-24 | The haul launches at 10 m/s, gains 110 m/s a second, tops out at 60 m/s | 20 m takes half a second, and strafing bends the line by about one body | `movement.cfg`, then a blind test |
| 2026-12-24 | Damage out / back of 18 / 32 for a rivet and 7 / 13 for a ball | Softer outward shots reward position. With 22 / 30 and 9 / 11, a bot that chose its spot cleared rooms 10% faster than one that did not. With these it was 14% | `weapons.cfg`, then the sketch and the bots |
| 2026-12-24 | The trigger is dead while iron is in the air | For half a second the feet are the only aim, which is the whole idea | A flag in `weapons.cfg` |
| 2026-12-24 | Hot iron heals 2 or 1, at most 10 a haul | At 6 and 2 with a cap of 30, healing cancelled nearly all damage in the sketch | `weapons.cfg`, tuned on telemetry in phase 3 |
| 2026-12-24 | Two to four pillars per 1,000 m² of arena | They foul 17 to 25% of hauled iron in the sketch. Nine foul 41% | The level brief may argue for more |
| 2026-12-24 | Signal colours #D9432A, #F2CB2E, #57B8A6 | Of the sets tried, these kept the widest gap between the closest pair under simulated colour blindness | A palette file, then the art critic |

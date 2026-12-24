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

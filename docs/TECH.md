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

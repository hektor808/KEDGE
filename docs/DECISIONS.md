# Decisions

Newest first. Every line says how to undo it. "Sketch" means `tools/sketch/haul_arena.c`: a 2D bot fight, good for finding out whether a rule pays and useless for finding out whether it is fun.

| Date | Choice | Reason | How to undo it |
| --- | --- | --- | --- |
| 2026-12-24 | Stay on Godot 4.8. The 4.7.2 fallback is not needed | FuncGodot 2025.12 and GUT 9.7.1 both work on it without a patch: ten brushes in, ten solids out, from the project and from a folder outside it, in the editor build and in both exports. Evidence: `evidence/p0/1-compatibility/` | Pin 4.7.2 between phases |
| 2026-12-24 | Levels are built from the `.map` when they load. No scene is baked in the editor | A stranger's map and ours take the same path, so mods cannot break apart from the game. It costs load time | Bake in `game/maps/map_loader.gd`, for our maps only |
| 2026-12-24 | GUT's editor plug-in stays switched off | On 4.8 it blocks the editor with a version dialog and calls api.github.com. The command line runner needs neither | Add it to `[editor_plugins]` in `game/project.godot` once GUT lists 4.8 |
| 2026-12-24 | Working title KEDGE | To kedge is to move a ship by hauling on its own anchor, which is the game. No game by that name turned up in a quick store search. A French business school uses it | Rename in `game/data/` and the docs. Do it before a store page exists |
| 2026-12-24 | Godot 4.8, with 4.7.2 as the fallback | Text scenes and command-line builds suit an agent. 4.8 adds physics queries that allocate nothing | Pin 4.7.2 between phases |
| 2026-12-24 | Simulation fixed at 120 Hz | Strafe jumping depends on the tick: five perfect hops reach 16.6 m/s at 60 Hz, 21.3 at 120 and 24.3 at 240 | Do not. Every value in FEEL would need tuning again |
| 2026-12-24 | The haul launches at 10 m/s, gains 110 m/s a second, tops out at 60 m/s | 20 m takes half a second, and strafing bends the line by about one body | `movement.cfg`, then a blind test |
| 2026-12-24 | Damage out / back of 18 / 32 for a rivet and 7 / 13 for a ball | Softer outward shots reward position. With 22 / 30 and 9 / 11, a bot that chose its spot cleared rooms 10% faster than one that did not. With these it was 14% | `weapons.cfg`, then the sketch and the bots |
| 2026-12-24 | The trigger is dead while iron is in the air | For half a second the feet are the only aim, which is the whole idea | A flag in `weapons.cfg` |
| 2026-12-24 | Hot iron heals 2 or 1, at most 10 a haul | At 6 and 2 with a cap of 30, healing cancelled nearly all damage in the sketch | `weapons.cfg`, tuned on telemetry in phase 3 |
| 2026-12-24 | Two to four pillars per 1,000 m² of arena | They foul 17 to 25% of hauled iron in the sketch. Nine foul 41% | The level brief may argue for more |
| 2026-12-24 | Signal colours #D9432A, #F2CB2E, #57B8A6 | Of the sets tried, these kept the widest gap between the closest pair under simulated colour blindness | A palette file, then the art critic |

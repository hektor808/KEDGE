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

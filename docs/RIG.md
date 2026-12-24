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

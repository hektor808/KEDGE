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

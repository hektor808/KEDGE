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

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

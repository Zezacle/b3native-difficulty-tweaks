# Difficulty Tweaks

**A Burnout 3: Takedown mod for [Burnout 3 Native](https://github.com/u0rhs/burnout3-native), by Zezacle**
[zezacle.github.io](https://zezacle.github.io/)

> This was vibe-coded with Claude. I understand if you just threw up a little.

Makes Burnout 3 harder. Limit how many times you can wreck, make crashes and rival hits wear your car down, and tighten up boost: burn it faster, cap your bar, shrink takedown rewards, make grinding along walls cost you, take away Aftertouch steering, and limit restarts in Grand Prix events.

Every setting is in **PC SETTINGS › MODS › Difficulty Tweaks**, and each one works on its own: turn on only the parts you want. Out of the box, every setting is at the game's own behaviour, so nothing changes until you choose.

---

## Requirements

- [Burnout 3 Native](https://github.com/u0rhs/burnout3-native) **1.4.0** or later
- Your own copy of Burnout 3: Takedown (PS2). This mod contains no game files.

## Installing

1. Download the latest release zip from [Releases](../../releases).
2. In the Burnout 3 Native launcher, go to **Mods → Open mods folder**.
3. Unzip the download there, so you have a `difficulty-tweaks` folder in the mods folder.
4. Back in the launcher, press **Look again**, turn the mod on, and approve it when asked.

---

## Where it applies

- **World Tour** and **Single Events**, for one player.
- **Split screen** Races and Road Rage, for two players. Each player has their own wreck count, damage, toasts and Health HUD.
- **Event types:** Races (including Face-Offs), Eliminators, Burning Laps (and Single Event Time Attack, which plays the same way) and Road Rage.
- **Boost settings** apply to the human players' boost bars only. Rivals keep the game's own boost.
- **Crash events and online play are never changed.**
- This mod changes gameplay, so the port keeps your ghosts and best times from runs with it in a separate folder. World Tour progress and medals still count as normal.

---

## Settings at a glance

| Setting | Options | Default |
|---|---|---|
| Wreck Limit | Off, Wreckless, 1, 2, 3 | Off |
| Visual/Functional Damage | Off, Visual, Functional | Off |
| Damage Severity | Light, Vanilla, Heavy, Severe | Vanilla |
| Severity Apply to Road Rage | Off, On | Off |
| Disable Aftertouch Control | Off, On | Off |
| Boost Burn Rate | 50%, 67%, 100%, 133%, 150%, 200% | 100% |
| Boost Segments | 4, 3, 2, 1 | 4 |
| Takedown Rewards | 100%, 75%, 50%, 25%, 0% | 100% |
| Wall Grind Drains Boost | Off, 50%, 100% | Off |
| Limited GP Restarts | Off, 0, 1, 2 | Off |
| Health HUD | Off, Simple, Detailed | Off |
| Debug Mode | Off, Log Only, Log + HUD | Off |

---

## Wreck Limit

*How many wrecks you are allowed. Wreckless means you crash and the event ends.*

The number is how many wrecks you **survive**. The next wreck takes you out of the event.

| Option | What happens |
|---|---|
| Wreckless | Your first wreck ends the event. |
| 1 | Wreck once and you are on your last life; the next ends it. |
| 2 | Two wrecks survived, the third ends it. |
| 3 | Three wrecks survived, the fourth ends it. |
| Off | Wrecks never end the event on their own (see [No Wreck Limit](#no-wreck-limit)). |

- Every crash counts as a wreck, including being taken down by a rival.
- The wreck that leaves you on your last life puts your car into **Damage Critical**. How that looks depends on Visual/Functional Damage.

**Being taken out:**

| Event | Result |
|---|---|
| Race, Face-Off | You are out of the race, with no finishing place and **no medal**. |
| Grand Prix race | As a Race, and the race counts as a **DNF**: you score last place's points, and every car that finished behind you scores one place higher. |
| Burning Lap | The lap ends with no time and **no medal**. |
| Eliminator | You are eliminated, exactly as the game eliminates the last car on a lap. The medal is the game's own result. |
| Road Rage | Your car is wrecked, the game's normal ending. The medal your takedowns earned is kept. |

In split screen, a player who is out sits out the rest of the event while the other keeps racing.

---

## Visual/Functional Damage and Damage Severity

**Visual/Functional Damage:** *Whether or not damage to your vehicle should be Visual or Functional. Functional Damage means Rival hits deal damage, and can push you into Damage Critical.*

**Damage Severity:** *How much damage your vehicle takes. Light: Half Rival Damage. Heavy: Increased Slam/Crash Damage + Wall Grinding Damage. Severe: Heavy + Rival Bumps/Grinding Damage.*

These two work together in Races, Eliminators and Burning Laps. Road Rage keeps its own damage unless [Severity Apply to Road Rage](#severity-apply-to-road-rage) is on.

Your car's health is never changed before your first wreck of an event (Functional damage from rival hits aside).

### Off

The damage system is off: your car's health is never changed, and the Wreck Limit simply counts wrecks.

### Visual

Damage is for show only: your car looks worse after each wreck, and on your last life you're warned that you're at Damage Critical.

| Severity | What you see |
|---|---|
| Light | No damage until your last life. Then light damage (cracked glass) and a DAMAGE CRITICAL toast. |
| Vanilla | First wreck: cracked glass. Later wrecks: a panel comes off. Last life: heavy damage (smashed glass, panels off) and the DAMAGE CRITICAL toast. |
| Heavy | Damage builds up with each wreck, from cracked glass to the game's own Damage Critical on your last life (smoke, sparks, and its low-health warning). |
| Severe | As Heavy, but your first wreck already leaves heavy damage. |

Health after each wreck, with a Wreck Limit set:

| Severity | First wreck | Wrecks between | Last life |
|---|---|---|---|
| Light | 100 % | 100 % | 94 % + DAMAGE CRITICAL toast |
| Vanilla | 94 % | 89 % | 50 % + DAMAGE CRITICAL toast |
| Heavy | 94 % | Evenly lower | 5 % (the game's Damage Critical) |
| Severe | 85 % | Evenly lower | 5 % (the game's Damage Critical) |

With 1 wreck allowed, the first wreck is your last life.

### Functional (Races and Eliminators)

Damage is real. Wrecks and rival hits take health, like in Road Rage, and rival hits alone can push you into Damage Critical without a wreck.

| Damage taken | Light | Vanilla | Heavy | Severe |
|---|---|---|---|---|
| Wreck | 15 % | 15 % | 20 % | 20 % |
| Slam (rival) | 2 % | 4 % | 6 % | 6 % |
| Bump (rival) | – | – | – | 2 % |
| Grinding a rival | – | – | – | 0.5 % / sec |
| Grinding a wall | – | – | 0.5 % / sec | 1 % / sec |

Vanilla uses the game's own Road Rage damage, exactly as Road Rage does.

- While you have wrecks left, your health never drops below 5 %.
- If damage puts you into Damage Critical (below 10 % health) while you still have wrecks left, those wrecks are taken away: you're on your last life, and your next wreck ends the event.
- On your last life your car is at Damage Critical (5 %), with the game's own smoke, sparks and low-health warning.
- *Wall grinding* means riding or grinding along a wall for a quarter of a second or more while driving.

### Burning Laps

There are no rivals to deal damage, so Burning Laps always use **Visual**, even when Functional is selected, with the same Damage Severity.

### How health looks

| Health | Looks |
|---|---|
| 95 % and above | No visible damage. |
| Below 95 % | Cracked glass. |
| Below 90 % | Panels start coming off (more, the lower it gets). |
| Below 70 % | Smashed glass. |
| Below 10 % | Damage Critical: smoke, sparks and the game's low-health warning. |

### The DAMAGE CRITICAL toast

The DAMAGE CRITICAL toast (Visual Light and Vanilla) appears in the game's own toast style once your car is driving again after the wreck. It never pushes aside another toast that's already waiting; it waits its turn.

---

## Severity Apply to Road Rage

*Applies Damage Severity tweaks to Road Rage events. Can severely impact the balance/difficulty.*

- **Off** (default): Road Rage uses the game's own damage. Wrecks take 15 %, rival slams 4 %.
- **On**: Road Rage damage follows your Damage Severity:

| Damage taken | Light | Vanilla | Heavy | Severe |
|---|---|---|---|---|
| Wreck | 15 % | 15 % | 20 % | 20 % |
| Slam (rival) | 2 % | 4 % | 6 % | 6 % |
| Bump (rival) | – | – | – | 2 % |
| Grinding a rival | – | – | – | 0.5 % / sec |
| Grinding a wall | – | – | 0.5 % / sec | 1 % / sec |

- Road Rage's own wreck rules stay in place: a wreck while you're below 10 % health wrecks you out, and a wreck that would take more health than you have left leaves you on 1 %.
- Has no effect when Visual/Functional Damage is Off.
- With a Wreck Limit set, Road Rage also follows it: your health is the game's own until your last life, then Damage Critical; the wreck after that ends the event, and your medal is kept.

---

## Disable Aftertouch Control

*Disable controlling your car after a wreck.*

- **On:** once you wreck, the stick and d-pad no longer steer your car. Where it lands is up to the crash.
- **The Aftertouch button still works:** holding it still gives you slow motion.
- **Off** (default): Aftertouch works as normal.
- Works in all the covered events, including Road Rage and split screen. Crash events keep their steering.

---

## No Wreck Limit

With Wreck Limit set to Off, the other settings still work.

**Visual damage**, by severity:

| Severity | Damage |
|---|---|
| Light | No visual damage (it only appears on a last life). |
| Vanilla | 94 % after the first wreck, 89 % after each one after it. |
| Heavy | 94 %, then 30 points less each wreck, down to 5 %. |
| Severe | 85 %, then 30 points less each wreck, down to 5 %. |

- **Functional damage** works as above, with health never dropping below 5 %. In a Race or Eliminator, a crash while you're at Damage Critical (below 10 %) takes you out of the event, as in Road Rage. In a Grand Prix that's a DNF too, scored as last place.
- **Road Rage** plays exactly as normal.
- **The Health HUD** shows your health only.

---

## Boost

### Boost Burn Rate

*Adjust how fast Boost is expended. Higher percentage is more punishing.*

| Option | A full bar lasts |
|---|---|
| 50% | Twice as long |
| 67% | 1.5 times as long |
| 100% (default) | As normal |
| 133% | Three quarters as long |
| 150% | Two thirds as long |
| 200% | Half as long |

### Boost Segments

*Limit how many Boost Segments you can earn.*

| Option | Your bar |
|---|---|
| 4 (default) | The game's normal maximum: takedowns extend the bar up to 4 segments. |
| 3 | Grows to 3 segments at most. |
| 2 | Grows to 2 segments at most. |
| 1 | Never grows: always the starting bar. |

Takedowns still pay boost when your bar can't grow any more.

### Takedown Rewards

*How much boost is earned from Takedowns as a percentage of a 4 segment bar, so 25% = 1 segment.*

| Option | Each Takedown gives |
|---|---|
| 100% (default) | The game's normal reward: a full bar. |
| 75% | 3 segments' worth of boost |
| 50% | 2 segments' worth |
| 25% | 1 segment's worth |
| 0% | No boost |

- Boost is always capped at your bar's current size, so on a smaller bar a big reward still just fills it.
- Takedowns still extend your bar (up to your Boost Segments limit), whatever this is set to.

### Wall Grind Drains Boost

*Drains your boost when wall grinding. Percentage based on your set Boost Burn Rate.*

| Option | Effect |
|---|---|
| Off (default) | Walls never cost boost. |
| 50% | Grinding drains boost at half your Boost Burn Rate. |
| 100% | Grinding drains boost at your full Boost Burn Rate. |

- Only while riding or grinding along a wall for a quarter of a second or more, at **50 mph or faster**.
- Boosting while you grind drains your bar faster still (at 100%, twice as fast).
- Works in all the covered events, including Road Rage, whatever the damage settings.

---

## Limited GP Restarts

*Limit number of race restarts you're allowed in GP events.*

| Option | Race restarts per Grand Prix |
|---|---|
| Off (default) | As many as you like, as normal. |
| 0 | None after the first race. |
| 1, 2 | That many, shared across every race after the first. |

- **The first race is free.** Restart it as often as you like, since that's no different from going back to the menu and starting again.
- **From the second race on, every restart counts,** and the count lasts the rest of the Grand Prix. Use your restarts in race 2 and you have none left for the ones after it.
- **Restarting the whole Grand Prix is always allowed.** It takes you back to the first race with no points, and your restarts are back to full.
- **With none left,** answering Yes to "restart race?" in the pause menu takes you back to the pause menu, and **NO RESTARTS LEFT** appears on screen. On the end-of-race menu, Restart Race does nothing. Pick another option to carry on.
- **The port's Instant Restart** (Select + Start) follows the same rule: with none left, it leaves you on the pause menu.
- **Your restarts left** show near the top of the screen for a few seconds as each race after the first starts.
- Only Grand Prix events are affected. Restarting any other event works as normal.

---

## Health HUD

Your car's health and wrecks left at the upper right of the screen (in split screen, at the upper right of each player's view).

| Option | Shows |
|---|---|
| Off (default) | Nothing. |
| Simple | Your health, and your wrecks left when a Wreck Limit is set. Health turns red at Damage Critical; LAST LIFE is amber. |
| Detailed | Simple, plus each loss of health just below it, with its source, fading away after about 2 seconds. |

```
HEALTH 94
WRECKS LEFT 1        (or LAST LIFE, or OUT)

WRECK -15   SLAM -4   BUMP -2   CONTACT -0.5   WALL -1
```

Ongoing losses (grinding) add up into one number while they last. The HUD shows during the covered events, once the race clock is running.

---

## Debug Mode

For testing and reporting problems.

| Option | Effect |
|---|---|
| Off (default) | Nothing extra. |
| Log Only | Writes each event to the game's log file in plain words. In split screen, each line starts with `P1:` or `P2:`. Once per session it also lists the game's own Road Rage damage values. |
| Log + HUD | The same, also shown on screen at the upper left, together with the Health HUD in its Detailed form (whatever the Health HUD setting). |

Example log lines:

```
Wreck 1 in a Race: 1 more survivable
Wreck 2 in a Race: last life, Damage Critical (shown)
Wreck 3 in a Race (2 survivable): out
GP race 2 of 3: 1 of 1 restarts left
GP restart 1 of 1 used (race 2 of 3)
GP restart refused (pause menu): 1 of 1 used (race 3 of 3)
```

---

## Tips

- **A good first try:** Wreck Limit 2, Visual, Vanilla. Your car shows each wreck, and you get a clear warning before the one that ends it.
- **Tighter boost:** Boost Burn Rate 133%, Boost Segments 3 and Takedown Rewards 50%. Boost still matters, but you can't live on it.
- **Make every race count:** Limited GP Restarts on 1. One bad race after the first is forgivable, two are not.
- **For a real survival challenge:** Functional + Heavy or Severe, Boost Burn Rate 150%, Wall Grind Drains Boost on 100% and the Health HUD on Detailed.
- **Severity Apply to Road Rage** makes Road Rage much harder at Heavy and Severe. Try it once you're comfortable with the rest.

---

## Also by Zezacle

- **[Paradise Boost](https://github.com/Zezacle/b3native-paradise-boost):** Cars earn and use boost their own way, with three boost types: Stunt, Speed and Aggression. *(In development.)*
- **[Relentless Road Rage](https://github.com/Zezacle/b3native-relentless-road-rage):** After scoring Gold in World Tour Road Rage events, earn extra time per Takedown or remove the clock entirely.
- **[Shutup Stryker](https://github.com/Zezacle/b3native-shutup-stryker):** CrashFM DJ Stryker stops interrupting the bops.

---

## Reporting problems

Open an [issue](../../issues) with what happened and, ideally, the game's log from a run with **Debug Mode → Log Only** (`run-….log`, written by Burnout 3 Native for each session).

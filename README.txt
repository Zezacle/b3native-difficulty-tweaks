================================================================================
 DIFFICULTY TWEAKS  1.0
 A Burnout 3: Takedown (Burnout 3 Native) mod by Zezacle
 https://zezacle.github.io/
================================================================================

Makes Burnout 3 harder. Limit how many times you can wreck, make crashes and
rival hits wear your car down, and make grinding along walls cost you boost.

Every setting is in PC SETTINGS > MODS > Difficulty Tweaks. Each one works on
its own: turn on only the parts you want.


--------------------------------------------------------------------------------
 WHERE IT APPLIES
--------------------------------------------------------------------------------

 * World Tour and Single Events, for one player.

 * Split screen Races and Road Rage, for two players. Each player has their
   own wreck count, damage, toasts and Health HUD.

 * Event types covered: Races (including Face-Offs), Eliminators, Burning Laps
   (and Single Event Time Attack, which plays the same way) and Road Rage.
   Crash events and online play are never changed.

 * This mod changes gameplay, so the port keeps your ghosts and best times from
   runs with it in a separate folder. World Tour progress and medals still
   count as normal.


--------------------------------------------------------------------------------
 SETTINGS AT A GLANCE
--------------------------------------------------------------------------------

 Setting                        Options                              Default
 -----------------------------  -----------------------------------  ---------
 Wreck Limit                    Off, Wreckless, 1, 2, 3              2
 Visual/Functional Damage       Off, Visual, Functional              Visual
 Damage Severity                Light, Vanilla, Heavy, Severe        Vanilla
 Severity Apply to Road Rage    Off, On                              Off
 Wall Grind Drains Boost        Off, Light, Standard                 Off
 Health HUD                     Off, Simple, Detailed                Off
 Debug Mode                     Off, Log Only, Log + HUD             Off


--------------------------------------------------------------------------------
 WRECK LIMIT
--------------------------------------------------------------------------------

How many wrecks you are allowed. Wreckless means you crash and the event ends.

 * The number is how many wrecks you SURVIVE. The next wreck takes you out of
   the event.

     Wreckless   Your first wreck ends the event.
     1           Wreck once and you are on your last life; the next ends it.
     2           Two wrecks survived, the third ends it.
     3           Three wrecks survived, the fourth ends it.
     Off         Wrecks never end the event on their own (see "No Wreck
                 Limit" below).

 * Every crash counts as a wreck, including being taken down by a rival.

 * The wreck that leaves you on your last life puts your car into Damage
   Critical (how it looks depends on Visual/Functional Damage, below).

 * Being taken out:

     Race, Face-Off   You are out of the race, with no finishing place and NO
                      MEDAL.
     Burning Lap      The lap ends with no time and NO MEDAL.
     Eliminator       You are eliminated, exactly as the game eliminates the
                      last car on a lap. The medal is the game's own result.
     Road Rage        Your car is wrecked, the game's normal ending. The medal
                      your takedowns earned is kept.

   In split screen, a player who is out sits out the rest of the event while
   the other keeps racing.


--------------------------------------------------------------------------------
 VISUAL/FUNCTIONAL DAMAGE  and  DAMAGE SEVERITY
--------------------------------------------------------------------------------

Visual/Functional Damage: Whether or not damage to your vehicle should be
Visual or Functional. Functional Damage means Rival hits deal damage, and can
push you into Damage Critical.

Damage Severity: How much damage your vehicle takes. Light: Half Rival Damage.
Heavy: Increased Slam/Crash Damage + Wall Grinding Damage. Severe: Heavy +
Rival Bumps/Grinding Damage.

These two work together in Races, Eliminators and Burning Laps. Road Rage
keeps its own damage unless "Severity Apply to Road Rage" is on.

Your car's health is never changed before your first wreck of an event
(Functional damage from rival hits aside).

 OFF
   The damage system is off: your car's health is never changed, and the
   Wreck Limit simply counts wrecks.

 VISUAL
   Damage is for show only: your car looks worse after each wreck, and on your
   last life you are warned that you are at Damage Critical.

     Light       No damage until your last life. Then light damage (cracked
                 glass) and a DAMAGE CRITICAL toast.
     Vanilla     First wreck: cracked glass. Later wrecks: a panel comes off.
                 Last life: heavy damage (smashed glass, panels off) and the
                 DAMAGE CRITICAL toast.
     Heavy       Damage builds up with each wreck, from cracked glass to the
                 game's own Damage Critical on your last life (smoke, sparks,
                 and its low-health warning).
     Severe      As Heavy, but your first wreck already leaves heavy damage.

   Health after each wreck (with a Wreck Limit set):

     Severity    First wreck   Wrecks between   Last life
     ----------  ------------  ---------------  ---------------------------
     Light       100 %         100 %            94 %   + DAMAGE CRITICAL toast
     Vanilla     94 %          89 %             50 %   + DAMAGE CRITICAL toast
     Heavy       94 %          Evenly lower     5 %    (game's Damage Critical)
     Severe      85 %          Evenly lower     5 %    (game's Damage Critical)

   With 1 wreck allowed, the first wreck is your last life.

 FUNCTIONAL  (Races and Eliminators)
   Damage is real. Wrecks and rival hits take health, like in Road Rage, and
   rival hits alone can push you into Damage Critical without a wreck.

     Damage taken            Light    Vanilla   Heavy    Severe
     ----------------------  -------  --------  -------  ----------
     Wreck                   15 %     15 %      20 %     20 %
     Slam (rival)            2 %      4 %       6 %      6 %
     Bump (rival)            -        -         -        2 %
     Grinding a rival        -        -         -        0.5 % / sec
     Grinding a wall         -        -         0.5 %/s  1 % / sec

   Vanilla uses the game's own Road Rage damage, exactly as Road Rage does.

   * While you have wrecks left, your health never drops below 5 %.

   * If damage puts you into Damage Critical (below 10 % health) while you
     still have wrecks left, those wrecks are taken away: you are on your last
     life, and your next wreck ends the event.

   * On your last life your car is at Damage Critical (5 %), with the game's
     own smoke, sparks and low-health warning.

   * Wall grinding means riding or grinding along a wall for a quarter of a
     second or more while driving.

 BURNING LAPS
   There are no rivals to deal damage, so Burning Laps always use VISUAL, even
   when Functional is selected (with the same Damage Severity).

 HOW HEALTH LOOKS
     95 % and above   No visible damage.
     Below 95 %       Cracked glass.
     Below 90 %       Panels start coming off (more, the lower it gets).
     Below 70 %       Smashed glass.
     Below 10 %       Damage Critical: smoke, sparks and the game's low-health
                      warning.

 THE DAMAGE CRITICAL TOAST
   The DAMAGE CRITICAL toast (Visual Light and Vanilla) appears in the game's
   own toast style once your car is driving again after the wreck. It never
   pushes aside another toast that is already waiting; it waits its turn.


--------------------------------------------------------------------------------
 SEVERITY APPLY TO ROAD RAGE
--------------------------------------------------------------------------------

Applies Damage Severity tweaks to Road Rage events. Can severely impact the
balance/difficulty.

 * Off (default): Road Rage uses the game's own damage. Wrecks take 15 %,
   rival slams 4 %.

 * On: Road Rage damage follows your Damage Severity:

     Damage taken            Light    Vanilla   Heavy    Severe
     ----------------------  -------  --------  -------  ----------
     Wreck                   15 %     15 %      20 %     20 %
     Slam (rival)            2 %      4 %       6 %      6 %
     Bump (rival)            -        -         -        2 %
     Grinding a rival        -        -         -        0.5 % / sec
     Grinding a wall         -        -         0.5 %/s  1 % / sec

 * Road Rage's own wreck rules stay in place: a wreck while you are below 10 %
   health wrecks you out, and a wreck that would take more health than you
   have left leaves you on 1 %.

 * Has no effect when Visual/Functional Damage is Off.

 * With a Wreck Limit set, Road Rage also follows it: your health is the
   game's own until your last life, then Damage Critical; the wreck after that
   ends the event (your medal is kept).


--------------------------------------------------------------------------------
 NO WRECK LIMIT
--------------------------------------------------------------------------------

With Wreck Limit set to Off, the other settings still work:

 * Visual damage, by severity:
     Light       No visual damage (it only appears on a last life).
     Vanilla     94 % after the first wreck, 89 % after each one after it.
     Heavy       94 %, then 30 points less each wreck, down to 5 %.
     Severe      85 %, then 30 points less each wreck, down to 5 %.

 * Functional damage works as above, with health never dropping below 5 %. In
   a Race or Eliminator, a crash while you are at Damage Critical (below 10 %)
   takes you out of the event, as in Road Rage.

 * Road Rage plays exactly as normal.

 * The Health HUD shows your health only.


--------------------------------------------------------------------------------
 WALL GRIND DRAINS BOOST
--------------------------------------------------------------------------------

Grinding against walls drains boost. Light: 50% Boost Burn Rate. Standard:
100% Boost Burn Rate.

 * Off (default)   Walls never cost boost.
 * Light           Grinding drains boost at half the speed boosting uses it.
 * Standard        Grinding drains boost as fast as boosting uses it.

 * Only while riding or grinding along a wall for a quarter of a second or
   more, at 50 mph or faster.

 * Boosting while you grind drains your bar faster still (with Standard,
   twice as fast).

 * Works in all the covered events, including Road Rage, whatever the damage
   settings.


--------------------------------------------------------------------------------
 HEALTH HUD
--------------------------------------------------------------------------------

Your car's health and wrecks left at the upper right of the screen (in split
screen, at the upper right of each player's view).

 * Off (default)   Not shown.

 * Simple          Your health, and your wrecks left when a Wreck Limit is set:
                     HEALTH 94
                     WRECKS LEFT 1     (or LAST LIFE, or OUT)
                   Health turns red at Damage Critical; LAST LIFE is amber.

 * Detailed        Simple, plus each loss of health just below it, with its
                   source, fading away after about 2 seconds:
                     WRECK -15   SLAM -4   BUMP -2   CONTACT -0.5   WALL -1
                   Ongoing losses (grinding) add up into one number while they
                   last.

 * Shows during the covered events, once the race clock is running.


--------------------------------------------------------------------------------
 DEBUG MODE
--------------------------------------------------------------------------------

For testing and reporting problems.

 * Off (default)   Nothing extra.

 * Log Only        Writes each event to the game's log file in plain words,
                   for example:
                     Wreck 1 in a Race: 1 more survivable
                     Wreck 2 in a Race: last life, Damage Critical (shown)
                     Wreck 3 in a Race (2 survivable): out
                   In split screen, each line starts with P1: or P2:. Once per
                   session it also lists the game's own Road Rage damage
                   values.

 * Log + HUD       The same, also shown on screen at the upper left, together
                   with the Health HUD in its Detailed form (whatever the
                   Health HUD setting).


--------------------------------------------------------------------------------
 TIPS
--------------------------------------------------------------------------------

 * A good first try: Wreck Limit 2, Visual, Vanilla. Your car shows each wreck
   and you get a clear warning before the one that ends it.

 * For a real survival challenge: Functional + Heavy or Severe, with Wall
   Grind Drains Boost on Standard and the Health HUD on Detailed.

 * Severity Apply to Road Rage makes Road Rage much harder at Heavy and
   Severe. Try it once you are comfortable with the rest.

================================================================================

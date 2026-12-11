# Stage 4 — v1.8.7

Base: desenvolvimento 78ca3fb29c2b9a9f353b480f506676e25e05f16d (v1.8.6/build108).
The hoverboard stage and title-screen developer selection change.
The map, other stages and main branch are unchanged.

## Controls and poses

Normal maximum speed is 285 (was 375); acceleration 440 (was 900), reaching
cruise in about 0.65 seconds. Reverse braking uses 950. Boost stays 1250 with
the four existing pads. Gravity 900, manual descent 1200, manual jump -420,
release cap -180 and the existing spring/ramp impulses are preserved.
A 0.12-second input buffer and 0.09-second ledge grace ease manual jumping;
launch locks prevent that grace or B release from replacing a spring/ramp arc.
Air steering remains 340, excess launch speed eases toward 800 at 450/s².

Idle alternates original poses 01/02 every 0.48 seconds with aligned wheel
contact. Normal movement holds 10; fast motion holds 04, with animated wheels.
Airborne movement latches its launch pose, preventing alternating lean frames. Brake 05/06 and unmirrored bidirectional turn 11–14 remain.
The supplied crouching PNG is pose 15, normalized onto the same 190x200 canvas
without replacing any original sprites. Down/left stick down crouches manually.
S openings and their guided passage crouch automatically. Body height reduces
from 35 to 24 native units. Entry is captured at track height before sampled
floor edges can stop movement; it does not admit a high jump through a wall.
All three S paths preserve both directions and existing exits. The upper S's
right exit has no same-height continuation in the existing map; reverse entry
is tested airborne through that opening, not on an invented platform.

## Objective and enemies

Collect at least 20 gold coins and reach the flag. Rows follow safe floor layers;
arcs mark jump opportunities. Collection uses swept body contact at boost speed,
is one-shot, and displays sparkle and an original synthesized chime. The HUD
shows the count and the finish asks for 20 if short. Damage drops all held coins in a radial burst. They bounce, can be recovered
after 0.4 seconds, blink after 3.3 and expire after 4.5 seconds. Unrecovered
coins become available at their original positions, keeping the twenty-coin goal
reachable. Restart resets them. The finish locks player input and camera and
runs Laura beyond the right edge; the result appears only after she exits.

The eleven crabs remain. Four bees patrol bounded areas above explicit floor
layers; three wing poses animate independently of their fixed body/pivot.
Stomp defeats and bounces, unboosted side contact causes brake-pose recoil and
brief red flash, boost defeats without slowing the rider. Crabs retain alternating-depth throws.
Bees instead burst into pink puffs and golden sparkles, then disappear after
0.45 seconds: no flattened/flying bee corpse or moving wings remains.
All enemies share damage immunity. The new hurt sound is an original synthesized
arcade chirp, with no Sonic recording or melody. Existing pop/yelp stay intact.

## Validation

Run from the repository root:

```sh
for name in reference_contacts reference_motion reference_air_poses reference_objective reference_regressions; do
  g++ -std=c++17 -O2 -Wall -Wextra tests/$name.cpp -o /tmp/$name || exit 1
  /tmp/$name || exit 1
done
```

All probes run at 30/60/120 FPS. Contacts cover slopes, ramp rollback/launch/
landing, tall steps, every floor spring from above, lateral spring, loop opening/
early wall impact/reverse, underpass rock, variable jump and crab interactions.
Air probes retain the 921–942-unit boosted jump and about 98-unit held height;
tapped height remains about 44. New probes cover progressive acceleration,
both idle frames, reduced crouch body, S entry/exit in both directions,
one-shot swept coins, finish at 0/10/19/20/25 coins, flying patrol bounds and all
three bee interactions, jump buffering/grace and external impulse protection.
The scripted full route retains at least twenty coins and completes without recovery
resets at all three rates. The input policy is evaluated each display frame,
so timings and chosen jumps vary; this is not an identical-input replay.
Native SDL rendering checks crouch alignment, wing animation, coins and finish.
Physical Switch play-testing remains for the user; native/CI is not console QA.

## v1.8.6 regressions

A low jump starting at x3020/3040/3050 beside the x3072 ledge reproduced
penetration to y1256 on v1.8.5. Leading-body-edge sweeps now match adjacent
floor layers and block the vertical face independently of launch locks or
ascending/descending motion. Low jumps settle outside at x3063/y786; held
jumps clear the wall. Explicit ramps and guided loop/S sections retain their
own collision rules. No map artwork or stage layout was changed.

New regression probes cover that exact failure, a single stable airborne pose,
coin loss/radial directions/recovery/expiration/source respawn, bee pop staying
at the impact point, and automatic exit before the result. The full-route test
now applies coin loss on damage rather than only checking collection.

Title X opens/closes a four-stage selector, D-pad up/down chooses, A starts and
B cancels. Old title X/Y stage shortcuts and pause-X shortcut are removed.
Stage starts reuse the existing reset/music logic; the other stages' physics,
assets and layouts remain untouched. Native menu tests cover all four choices
and cancellation. Native SDL preview checks the actual rendering code. Physical
Switch verification remains for the user.

## v1.8.7 — consecutive S entry and versioned output

Reproduced the second S failure by approaching the first at x6120 with boost:
all three frame rates stopped at x6688/y891 with only one curve completed.
The global 0.4-second exit cooldown outlasted the boosted run between entries.
Cooldown now applies only to the path just exited. Both adjacent S paths pass
on the first approach in both directions, normal and boosted, at 30/60/120 FPS;
the original cooldown still prevents immediate recapture by the same path.

The finish and both HUD messages derive their goal from requiredCoins=20.
The full-route input policy now goes back for missed/restored coins if damage
leaves it below the goal at the flag; no test grants coins to bypass the goal.

Makefile produces LauraAdventure-v$(GAME_VERSION).nro. GitHub Actions verifies
and uploads that exact versioned filename, so the file inside the ZIP carries
the same version as the artifact. Clean removes stale versioned NRO outputs.

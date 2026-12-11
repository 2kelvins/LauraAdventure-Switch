# Stage 4 — v1.8.5

Base: desenvolvimento fad557bd203c1e02287f33735aeff27652269f30 (v1.8.4/build105).
Only the hoverboard stage and its asset/audio/build integration change.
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
contact. Normal movement cycles 07–10 by actual distance travelled; fast motion
cycles 03/04. Brake 05/06 and unmirrored bidirectional turn 11–14 remain.
The supplied crouching PNG is pose 15, normalized onto the same 190x200 canvas
without replacing any original sprites. Down/left stick down crouches manually.
S openings and their guided passage crouch automatically. Body height reduces
from 35 to 24 native units. Entry is captured at track height before sampled
floor edges can stop movement; it does not admit a high jump through a wall.
All three S paths preserve both directions and existing exits. The upper S's
right exit has no same-height continuation in the existing map; reverse entry
is tested airborne through that opening, not on an invented platform.

## Objective and enemies

Collect at least 10 gold coins and reach the flag. Rows follow safe floor layers;
arcs mark jump opportunities. Collection uses swept body contact at boost speed,
is one-shot, and displays sparkle and an original synthesized chime. The HUD
shows the count and the finish asks for 10 if short. Damage does not subtract
coins. Restart resets them.

The eleven crabs remain. Four bees patrol bounded areas above explicit floor
layers; three wing poses animate independently of their fixed body/pivot.
Stomp defeats and bounces, unboosted side contact causes brake-pose recoil and
brief red flash, boost throws without slowing the rider. Throws alternate depth.
All enemies share damage immunity. The new hurt sound is an original synthesized
arcade chirp, with no Sonic recording or melody. Existing pop/yelp stay intact.

## Validation

Run from the repository root:

```sh
for name in reference_contacts reference_motion reference_air_poses reference_objective; do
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
one-shot swept coins, finish at 0/9/10/15 coins, flying patrol bounds and all
three bee interactions, jump buffering/grace and external impulse protection.
The scripted full route collects 40–51 coins and completes without recovery
resets at all three rates. The input policy is evaluated each display frame,
so timings and chosen jumps vary; this is not an identical-input replay.
Native SDL rendering checks crouch alignment, wing animation, coins and finish.
Physical Switch play-testing remains for the user; native/CI is not console QA.

# Stage 4 — v1.8.3

Base verified on desenvolvimento: 3f3d52a6fefc24c323742da88124844d0349a268
(v1.8.1/build 102). The user approved the local preview and requested one commit plus the existing
Switch workflow. Soil texture now extends below the cut-off terrain edge; bridge
gaps, loop openings and physics are unchanged. The main branch is not involved.

The six reported videos were reviewed: IMG_1292/1293/1294/1295/1297/1299.mp4.
Collision still uses the existing stage4-collision.json; no map redesign or
sprite replacement. Terrain ripple filtering is separate from step/wall contact.
Only main.cpp's Stage::Hover input/audio/render cleanup integration is changed.

Quarter pipes now have distance-along-surface speed affected by slope gravity.
Low entry speed rolls back; a fast exit converts speed to the lip's tangent.
Landing adds a bounded downhill contribution (maximum 110 native units/s).
Manual B release cuts only manual jumps. Springs and ramp take-offs retain their
impulse. Board/body rotate together; airborne orientation relaxes near the apex.

Ground springs use a descending foot/cap sweep. The side spring at x3824 has a
left active face and turns Laura on the same floor, using frames 11–14. A jump
can clear it. Solid external loop walls recoil instead of capturing an airborne
rider; the valid entrance is a narrow track-height gate, in either direction.
Existing guided S curves also work in reverse. Two visible rock piles seal only
the unsafe lower loop opening; the upper loop route stays open.

Eleven patrolling crabs use explicit floor layers, away from ramp/loop entries.
Stomp: squash, pop and short bounce. Ordinary side hit: brief tint, knockback and
invulnerability. Boost: unchanged rider speed, original synthetic yelp, spinning
scaled throw. Throw depth alternates across stage retries, so a single enemy can
show both directions. No external sound samples are used.

## Native validation

```
g++ -std=c++17 -O2 -Wall -Wextra tests/reference_motion.cpp -o /tmp/reference-test
/tmp/reference-test
g++ -std=c++17 -O2 -Wall -Wextra tests/reference_contacts.cpp -o /tmp/contact-test
/tmp/contact-test
python3 tests/beach_falls.py
python3 tests/stage2_layout.py
```

30/60/120 FPS coverage: full route from the beginning, zero recovery resets;
bridge sag/contact/recovery; slow rollback; fast no-B launch with airtime/height;
slope landing; step blocked without jump, cleared with jump; ground spring hit
from above; side spring turnaround without vertical impulse; normal/reverse loop
entry; solid wall boost recoil; underpass barrier; rotation rate stability;
stationary held frame with moving wheel; short/held B jump; unchanged ramp/spring
impulses when B is released; crab stomp/normal hit/boost and both depth directions.
Manual jump heights measured about 49 (tap) and 123 (held) native units.

The local preview uses the real ReferenceScene/ReferenceMotion through native SDL
software rendering, not a mocked animation. Targeted scenarios are reset between
clips; the final enemy close-ups are shown at 0.4x. Actual movement, textures and
camera are shared with the game. Preview captions are test-only overlays.
Physical Switch validation remains for the user. The subsequent GitHub Actions
run validates the NRO build.

The optional rewarded upper route and extra collision-layer routes are deferred.

## Follow-up to build 103 (IMG_1312.mp4)

Reproduced grassy incline stalls at x5712 going right and x5024 going left.
Filtered floor samples differing by 10-16 pixels were not interpolated, so
continuous slopes became abrupt steps. Interpolate these adjacent samples and
scale the per-substep uphill allowance by actual horizontal travel during boost.
The tall-step, external loop-wall and quarter-pipe rules remain in effect.

The first seven crabs patrol explicit floor layers at x1510, 3230, 4630, 5920, 6480,
8050 and 9550. Tests cover patrol bounds/support plus the full route with enemies.
New no-jump regression checks climb both approaches at normal/boost speed at
30/60/120 FPS. Existing contact/route suites pass. The native preview was reviewed before publication. Physical Switch validation
remains for the user.

### Additional enemy/damage review

Eleven crabs total; added x420 (first pre-boost challenge), x2460 (raised platform),
x3560 (upper approach) and x8670 (lower route). Patrols respect floor continuity.
Side damage retains the facing toward the enemy while sliding backward at 280
units/s, overrides input for 0.32s, uses original brake sprite 06_freando_02,
flashes red for 0.16s and retains 0.85s immunity. Stomp/boost behavior unchanged.
Damage reaction tests run from both directions at 30/60/120 FPS; full-route
script now jumps visible enemies without boost, rather than walking into them.
All contact and full-route tests pass. Publication authorized by the user; future commits do not require separate approval.

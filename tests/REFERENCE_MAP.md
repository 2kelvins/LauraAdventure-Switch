# Stage 4 — v1.8.2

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

One patrolling crab is on the straight at x1510, clear of the ramp/loop entry.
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

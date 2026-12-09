# Stage 4 — v1.8.4

Base: desenvolvimento 744bd25a2aed9ca9d7f584bfb87299d234902bf0 (v1.8.3/build104).
Only the hoverboard stage changes. User authorizes commits without a separate
approval step. Main and the other stages are unchanged.

## Air and animation

Ground boost remains 1250 native map units/s. Gravity is now 900 (was 715);
manual jump descent uses 1200. Manual jump impulse stays -420, release cap -180.
Air steering is 340 units/s² and never accelerates toward ground boost speed.
Launch velocity above 800 eases toward 800 at 450 units/s²; no instant speed cut.
Ramp tangent launch, manual B height, spring impulses and loop paths remain.
Sonic 1 disassembly's separate air steering and jump-only release handling were
studied as reference; these are original hoverboard tuning values, not a port.
Reference: https://github.com/sonicretro/s1disasm/blob/AS/_incObj/01%20Sonic.asm

Idle selects original 02_parado_02, wheels only. Braking uses frames 05/06;
ordinary direction reversals use all four 11–14 turn frames (reverse order when
turning back). Turn images already encode direction and are not mirrored again.
Damage continues to use brake pose, brief red flash and knockback input lock.

## Boosts and springs

Four ground pads at x1460, 5100, 7030 and 9260 replace the previous nine.
Floor springs at x820, 3504, 3628 and 3968 follow GHZ Act 1 object positions.
See assets/reference/ghz1-spring-reference.json for original coordinates and
pinned object blob SHA. They are anchored to our existing collision floors;
the original y808 spring cannot sit at its original height in this adaptation.
A custom support spring at x4820 remains necessary to reach the loop track from
the lower route with the shorter jump. The custom side spring at x3824 remains.
Floor springs now occupy one explicit layer each, not every floor at that X.
Yellow caps, dark outlines, visible coils and launch compression/rebound make
them easier to distinguish. Their resting cap is the collision surface.

The map, soil fill, grassy slope continuity, rocks sealing the unsafe underpass,
bridges, camera, pink trail and eleven crabs are preserved.

## Native validation

```
g++ -std=c++17 -O2 -Wall -Wextra tests/reference_contacts.cpp -o /tmp/contacts
/tmp/contacts
g++ -std=c++17 -O2 -Wall -Wextra tests/reference_motion.cpp -o /tmp/route
/tmp/route
g++ -std=c++17 -O2 -Wall -Wextra tests/reference_air_poses.cpp -o /tmp/air-poses
/tmp/air-poses
```

At 30/60/120 FPS: full route completes with all enemies and no recovery resets;
slopes, ramp launch/rollback/landing, real steps, all five floor springs from
above, lateral spring, loop opening/wall/reverse contact, underpass barrier,
variable jump, damage, braking/turn/idle selection and spring layers pass.
A same-height boost jump probe measures 921–942 units vs 1469–1500 before
(about 37% shorter); held jump height 98 vs 123.4 (about 20% lower). Tap height
is about 44. Endpoints are sampled at frame boundaries, hence the small range.
The full route test jumps visible enemies when there is no active boost.
Native SDL rendering visually checked upright idle, turning, braking and spring.
No physical Nintendo Switch test was performed by the agent.

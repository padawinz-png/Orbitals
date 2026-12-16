# Stage plan, stages 1–500 (galaxies I–C)

This is a plan only. No stages have been generated yet. The full per-stage data is in `stage-plan.json`.

## What "difficulty" means here
Difficulty is the **fewest moves possible** for a stage (the length of its shortest solution). A galaxy's score is the average over its 5 stages. On this measure, today's galaxies run from I = 37 to X = 108.

## Overall curve
- **Galaxy I:** kept exactly as it is.
- **Galaxies II–X:** the targets are today's numbers, so the current progression is kept. The existing stages already meet them.
- **Galaxies XI–C:** `avg = 108 + 38 × log10(g / 10)`. This rises gently from 110 at XI to 119 at XX, 135 at L and **146 at C**.
- **Buffer:** galaxy C is planned at 146, which leaves 4 moves under the 150 ceiling. A galaxy is accepted if its average lands within ±4 of its target, and it can never go above 150.

## Inside a galaxy
- Stages 1 to 5 are set at 0.81×, 0.90×, 0.99×, 1.09× and 1.21× of the galaxy average. These multipliers were measured from galaxies II–X.
- **Accept window per stage:** the target ±6%. When stages are generated, a board counts as a hit anywhere inside that window.
- **Finale:** stage 5 is always the spinning-ring finale, as it is today. Galaxies XX, XXX and so on up to C have two spinning rings.
- **Pushes:** the target is about 38% of moves for stages 1–4 and about 15% for the finale.
- Single stages can go above 150. The largest planned finale is 177 moves. Only the galaxy **average** is capped at 150.

## Eras (board sizes for the generator)
| Galaxies | Era | Avg moves | Rings | Sectors | Moons | Walls | Focus |
|---|---|---|---|---|---|---|---|
| I | Kept as is | 37 | 2–4 | 8–12 | 1–3 | light | Tutorial galaxy, unchanged |
| II–X | Foundations | 47 → 108 | 3–5 | 8–14 | 2–4 | light–med | Current curve |
| XI–XX | Wider orbits | 110 → 119 | 4–5 | 12–14 | 4 | medium | Longer walks between pushes |
| XXI–XXX | Crowded skies | 120 → 126 | 5 | 12–14 | 4–5 | medium | Moons block each other; order matters |
| XXXI–XL | Long carries | 127 → 131 | 5 | 14–16 | 4–5 | light | Moons carried far around a ring |
| XLI–L | Tight lanes | 131 → 135 | 5–6 | 12–14 | 5 | heavy | Narrow gaps, few safe pushes |
| LI–LX | Deep rings | 135 → 137 | 6 | 12–16 | 5 | medium | Inward/outward chains across 6 rings |
| LXI–LXX | Tangled orbits | 138 → 140 | 5–6 | 14–16 | 5 | med–heavy | Targets split across inner and outer rings |
| LXXI–LXXX | Clockwork | 140 → 142 | 6 | 14–16 | 5 | medium | Timing around the spinning ring |
| LXXXI–XC | Gauntlet | 142 → 144 | 6 | 14–16 | 5–6 | heavy | Mixed tricks from earlier eras |
| XCI–C | Grand finale | 144 → 146 | 6 | 16 | 5–6 | med–heavy | Hardest boards, plateau near 146 |

Rings × sectors stays at or below 96 cells, inside the solver's 128-cell packing limit.

## How stages will be generated later
1. Generate in batches of 10 galaxies.
2. Build random boards with the era's size, then solve each one for its fewest moves and fewest pushes.
3. Keep a board only if it lands in its stage's window, isn't a duplicate, and keeps the galaxy average within its window.
4. Store each board's shortest solution so hints and the ✦ perfect check work.

Galaxies CI–CVII (stages 501–535) are outside this plan. They keep repeating earlier stages until they're planned.

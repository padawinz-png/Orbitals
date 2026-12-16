# Orbitals design notes

## Shelved: Maelstrom (test chart)

Set aside for now and possibly coming back later.

- **Name:** Maelstrom
- **Mechanic:** a ✦ target sits on a ring that turns clockwise on its own, one sector every 1.6 seconds (`SPIN_EVERY`). The rest of the ring is clear. Anything on the ring rides along with it: moons, the comet and the target. A moon parked on the target stays scored while it turns.
- **Layout** (rings inner to outer; ring 3 turns):
  ```
  {name:"Maelstrom", rings:[".#...@.#", "..$.##.$", ".o......", "....o..."], spin:{ring:3,mode:'time'}}
  ```
- **Status:** the entry is kept, commented out, in `TEST_LEVELS` in `assets/index.html`. The engine still supports `mode:'time'`, which Vortex uses, so uncommenting the line brings the chart back.
- **Notes:** Hint and Auto-solve are off on time-turning charts because the solver can't plan around timing. The layout can be solved with the ring turning once per move (30+ moves), and a time-turning ring can always copy that: make one move right after each turn.

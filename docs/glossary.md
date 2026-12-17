# Orbitals glossary

Every term the game uses, with a one-line meaning.

## Pieces
- **Comet**: the piece you control. Swipe or tap to move it, and it trails a tail behind it.
- **Moon**: the pieces you push. You can push one moon at a time, and you can't pull.
- **Star target (✦)**: the dashed circle with a star where a moon must end up.
- **Moon on target**: a moon sitting on a ✦, shown with a ring around it.
- **Asteroid**: a hatched rock that blocks a cell.
- **Sun**: the centre of the stage. It's decoration only, and nothing can stand on it.

## The board
- **Ring / orbit**: one of the circles around the sun. Rings are counted from the inside out.
- **Sector**: one cell on a ring. All rings in a stage have the same number of sectors.
- **Clockwise / counter-clockwise**: moving along a ring.
- **Outward / inward**: moving to the next ring out or in, within the same sector.
- **Turning ring**: a ring drawn with a double line and ticks. It carries along everything on it: moons, the comet and targets.
- **Carousel stage**: a stage with a turning ring (a carousel) that moves one sector after every move, carrying what is on it. The first time a player meets one, a short two-card intro explains it.
- **Galaxy finales**: the 5th stage of each galaxy uses mechanics. Galaxy I has a carousel, II heavy moons, III twin moons; Galaxies IV–XX alternate the first carousel finales with two-mechanic mixes, XXI–LX mix two mechanics, LXI–CXX three, CXXI–CC four (two carousels turning opposite ways, wormholes with carousels, and so on). When a stage has two wormhole pairs, the second pair is light blue with two dots in the middle. Finale names hint at the main mechanic: Wheel (carousel), Gears (two carousels), Gate/Gates (wormholes), Twins, Anchor (heavy moons).
- **Turns per move**: a turning ring that steps one sector after each of your moves.
- **Turns on its own**: a turning ring that steps one sector every 1.6 seconds.

## Structure
- **Stage**: one puzzle. Called "Tabula" in Latin. The game says "stage" everywhere the player reads it, never "stage".
- **TAB. I, II, …**: the stage number shown in the title, in Roman numerals.
- **Stage names**: Galaxies I and II use Latin ordinals (Prima to Decima). Galaxies III to X use constellation names (Aquila to Libra).
- **Galaxy**: a group of 5 stages. There are 10 galaxies, I to X, and 50 stages.
- **Galaxy progress bar**: the five nodes under the title. A filled node is solved, and the ringed node is the current stage.
- **Theme**: each galaxy's colours and particles.
- **Theme names**: Antique Chart (Galaxy I, the original look), then Ink & Vellum, Astrolabe Dunes, Circuit Board, Origami, Art Deco, Blueprint, Synthwave, Chalkboard, Vinyl (II–X), Brass Orrery, Herbarium, Paper Cut, Pixel Arcade, Sunken Temple, Glacier, Orbital Station, Watercolour, Knitwear, Comic Pop, Kaleidoscope, Lily Pond, Terminal, Marble, Bauhaus, Woodcut (XI–XXVI), Holo Grid, Sunstone, Nebula Bloom, Rainy Window, Memphis, Disco, Newsprint, Graph Paper, Corkboard, Batik, Topographic (XXVII–XXXVII), Porcelain, Frost Halo, Cyan Pulsar, Ivory Eclipse (XXXVIII–XLI), then Risograph, Cyanotype, Swiss Poster, Constructivist, De Stijl, Subway Map, Oscilloscope, Radar Screen, Handheld LCD, Seven Segment, Verdigris, Eclipse Corona, Star Trails, Darkroom, Film Negative, Sheet Music, Modular Synth, Vaporwave, Glitch, Vector Arcade, Dot Matrix, E-Ink, Spreadsheet, Night Vision, X-Ray, Seismograph, Spectrum Analyzer, Isometric, Punch Card, Patent Drawing, Guilloche, Postage Stamp, Pointillism, Art Nouveau, Atomic Age, Pulsar Map, Solar Flare, Gravitational Lens, Event Horizon, Ringed Giant, Brushed Steel, Obsidian, Jade, Frosted Glass, Ballpoint Doodle, Highlighter, Collage, Suprematism, Screenprint, Duotone, Holographic Foil, Quilling, Kirigami, Tracing Paper, Flat Design, Gradient Mesh, Streamline Moderne, Station Clock, Weather Map, Tangram, Sonar, Wire Sculpture, Letterpress, Fresco, Bokeh, Single Line (XLII–CVII).
- **Stage 1 is the tutorial** (Primer). Its guide opens until it has been solved once. Every other stage moved up one place, except the galaxy finales, which stay as stage 5 of their galaxy; the last regular stage spilled into slot 201.
- **Stages 51–500** (galaxies XI–C): generated from the stage plan (docs/stage-plan), each one close to its target number of fewest moves. Each galaxy finale (stage 5) is a placeholder for now: a copy of stage 1.
- **Placeholder galaxies**: CI–CVII repeat the early stages until real stages are made. Galaxies I–C hold exactly 500 stages (finales still placeholders) until real stages are made. Set by `GALAXY_COUNT`; the copies carry `placeholder:true`. Galaxies II–X each redraw the background, sun, rings, moons, asteroids and targets (`THEME_ART`).
- **Test galaxy**: debug-only stages for trying new mechanics. They give no coins, unlocks or achievement progress.
- **Test stages**:
  - Vortex: the ring turns on its own.
  - Gemini Gears: two turning rings going opposite ways (ring 2 clockwise, ring 3 counter-clockwise), each carrying a target.
  - Ouroboros: a very long stage (over 200 moves) with two turning rings going opposite ways (ring 2 clockwise, ring 4 counter-clockwise).
  - Test Galaxy II holds the four mechanic playtests below (Wormholes, Twin moons, Locked lanes, Heavy moons). Their stages are titled TEST II.1 to II.4.
  - Wormholes: two linked swirls. A moon pushed into one pops out of the other. The comet walks over them normally.
  - Twin moons: two moons with a small companion and a dotted tether. Pushing one twin moves the other the same way, if it has room; if not, the other stays put.
  - Locked lanes: barred lanes between two rings. They open while a moon sits on the key target (marked with a small key) and shut again if it leaves.
  - Heavy moons: moons with a second outer ring. They roll along their own ring but can't be pushed in or out.
  - Maelstrom: shelved.
- **Unlocked**: the stages you can play. Solving a stage opens the next one.

## Scoring and results
- **Moves / pushes**: the counters at the top. A push is a move that shifts a moon.
- **Perfect (✦ perfect)**: solved in the fewest possible moves. Otherwise the win screen shows "(best N)".
- **Fewest pushes (◆)**: solved with the fewest pushes possible (walking is free). The win screen shows "◆ fewest pushes" or "fewest pushes possible: N". Perfect still counts moves.
- **Tabula completa**: stage solved.
- **Galaxia X completa**: galaxy finished.
- **Opus completum**: the last stage solved.

## Aids
- **Hint**: shows the next correct move. You get 1 per stage, and it comes back when you solve the stage yourself.
- **Undo**: takes back one move. You get 3 per stage, with the same refill rule as Hint.
- **Restart**: starts the stage over. It doesn't refill Hint or Undo.
- **Ad badge (▶ AD)**: appears on an empty Hint or Undo and offers a reward ad. It's a mock for now.

## Currency and shop
- **Coins**: the in-game currency. You earn 1 coin the first time you solve each stage, plus achievement rewards.
- **Shop**: the bag icon.
- **Shop releases**: the shop starts with the 3 cheapest comets and trails (`SHOP_STARTER`). Each completed galaxy adds the next comet and the next trail in price order, shown on a "Galaxy N rewards" card after the galaxy-complete flight. Items you own stay in your inventory either way.
- **Hint refill**: costs 5 coins.
- **Undo refill**: costs 3 coins.
- **Comets**: comet head cosmetics. Classic is free. Prices are scaled so buying everything (trails and comets) takes about 1,000 stages of earnings, 3,630 coins in total.
  - 40 coins: First Quarter, Last Quarter, Lodestar, Waning Crescent, Waxing Crescent.
  - 50 coins: Astrolabe, Waning Gibbous, Waxing Gibbous.
  - 60 coins: Mars.
  - 70 coins: Clockwork.
  - 80 coins: Full Moon, Nautilus, New Moon.
  - 90 coins: Ringed.
  - 100 coins: Blue Marble, Compass Rose.
  - 110 coins: Jupiter.
  - 120 coins: Sol.
  - 130 coins: Pearl.
  - 140 coins: Armillary.
  - 170 coins: Eclipse.
  - 190 coins: Event Horizon.
  - The Lunar Phases set is the 8 moon-phase comets.
- **Comet trails**: Classic is free.
  - 40 coins: Comet Dust, Planet Parade, Stardust.
  - 50 coins: Ink & Quill, Ribbon.
  - 60 coins: Halo Wake.
  - 70 coins: Meteor Shower.
  - 90 coins: Ember Wake.
  - 100 coins: Twin Tails.
  - 110 coins: Lightning, The Maw.
  - 120 coins: Quasar.
  - 130 coins: Aurora, Nebula.
  - 140 coins: Singularity.
  - 150 coins: Abyss, Prism.
  - 180 coins: Constellation.
- **Dark Star**: the special comet and its matching trail. It is never sold. It's the reward of the Dark Star achievement.
- **Unlimited undos (Premium)**: a one-time real-money purchase, $1.99 placeholder, and a mock checkout for now.

## Achievements
- **Achievements**: the medal icon. The top bar shows how many are completed out of the total and how many are ready to claim.
- **Rank**: a level within an achievement, such as Cartographer I, II, III. Each rank pays coins when you claim it.
- **Claim**: the button that collects the coins for a reached rank.
- **Perfect Orbits**: every 5 perfect stages. 20 coins per rank.
- **Light Touch**: every 5 stages solved in the fewest pushes possible. 20 coins per rank.
- **Cartographer**: every 10 stages completed. 5 coins per rank.
- **Steady Hand**: every 5 stages solved without using undo. 10 coins per rank.
- **Lone Navigator**: every galaxy finished without using a hint. 15 coins per rank.
- **Orbit Keeper**: moon pushes at 100, 500, 1000, 2500 and 5000. 10 coins per rank.
- **Stargazer**: reach all 10 galaxies. One-time, 50 coins.
- **Astronomer**: every 100 different stages completed. Endless ranks, 25 coins per rank.
- **Orbit Surveyor**: every 100 orbits charted, counting each stage's rings once. Endless ranks, 20 coins per rank.
- **Trailblazer**: every 10 comet trails owned. Classic doesn't count. 15 coins per rank.
- **Curator**: every 10 comets owned. Classic doesn't count. 15 coins per rank.
- **Dark Star (achievement)**: own every buyable trail and comet. One-time; claiming it unlocks the Dark Star set (comet and trail) instead of coins.
- **Galaxy Voyager**: every 5 galaxies completed. 25 coins per rank.

## Players and screens
- **Leaderboard**: the podium icon. It ranks local players by highest level or by most moves.
- **Player**: a local profile on the device, with its own progress.
- **Debug menu**: the DEBUG pill, for testing only:
  - Check for update now
  - Complete this stage
  - Auto-solve
  - Refill aids
  - Unlock all
  - Reset progress
  - Remove unlimited undos
  - Galaxy and stage jump
- **Comet (bottom-left button)**: the comet customization screen. Equip trails you own here; unowned ones link to the shop.
- **Stages (bottom-right button)**: the stage select, grouped by galaxy. Open, solved and perfect stages are marked, and locked ones are dimmed.
- **Settings (gear icon, left)**: switch player, manage players, and turn the moving background, animated trail and move animation on or off.
- **× close**: the button in the top-right corner of every pop-up.
- **Update banner**: appears when a newer page version is available.
- **Page version (v44…)**: the game's content version. It updates without reinstalling.
- **App version (v3)**: the installed APK shell.
- **Themes tab (inventory)**: reaching a galaxy unlocks its theme. Your comet → Themes lists unlocked themes; "Follow the galaxy" (default) uses each galaxy's own look, or pick one theme to keep everywhere (`themePick`, per player). The galaxy-travel animation still previews the next galaxy's real look.

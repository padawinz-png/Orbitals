# Orbitals playtest app

A Sokoban-style puzzle on a star chart: push the moons along their orbits onto the ✦ targets.

## How updates work
- The game is one web page, `assets/index.html`, bundled in the APK so it works offline.
- Each time the app opens it downloads `assets/index.html` from the `main`
  branch of this repository (which must be public). If its `content-version` is higher
  than the page being shown, the app saves it and shows an "Update" banner. Tapping it
  switches to the new version.
- **To publish a game update:** edit `assets/index.html`, raise
  `<meta name="content-version">` by 1, and push to `main`. No new APK needed.
  GitHub may take up to ~5 minutes to serve the new file.
- **If the Java code or `AndroidManifest.xml` changes:** raise `versionCode` in the
  manifest, set `min-app-version` in the page to that number, rebuild with `./build.sh`,
  and commit `Orbitals.apk`. Older apps then show a "Download" banner for the new APK.

## Build
`./build.sh` writes a signed `Orbitals.apk`. It needs `orbitals.keystore` next to it.
The key is not in this public repo; it is kept privately. Every APK update must be signed
with the same key, or Android refuses to install it over the old one.

## Levels
Levels live in the `LEVELS` list in `assets/index.html` (rings inner to outer; `#` asteroid,
`$` moon, `o` target, `*` moon on target, `@` comet). `tools/level_solver.py` generates
random levels and checks they can be solved:
`python3 tools/level_solver.py RINGS SECTORS MOONS ASTEROIDS TRIES SEED`.

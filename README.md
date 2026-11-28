# Slope Free

## Play online

[Play Slope Free](https://intrepion.github.io/kata-skifree-clone-codex-openai-gpt-5.5-light/) — free, playable in your browser.

A dependency-free browser SkiFree homage. Open `index.html` directly in a browser to play.

## Controls

- `ArrowLeft` / `ArrowRight`: steer
- `Z`: trick while airborne
- `Space`: start or restart
- Touch buttons: steer, trick, and start/restart on mobile-sized screens

## Gameplay

MVP 1 includes the downhill spine: a full-window snowfield, skier steering, seeded obstacle placement, forgiving collision, a short crash state, and one-key restart.

MVP 2 adds gates, jumps, a trick input, score bonuses, and local best persistence.

MVP 3 adds moving hazards, a staged yeti warning/sighting/chase arc, generated browser audio cues, New Slope and Reset Bests controls, and mobile touch verification.

## Verification

```sh
npm install
npm run check
```

## Arcade metadata

See [docs/arcade-metadata.md](docs/arcade-metadata.md) for the game-owned manifest and screenshot provenance.

## TypeScript source

Run `npm ci`, `npm run typecheck`, and `npm run build` before committing `game.ts` and emitted `game.js`. Pages continues to serve `game.js` directly.

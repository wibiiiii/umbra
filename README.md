# Umbra

Umbra is a single-player terminal game inspired by Undertale. Explore randomly generated locations, talk to Toriel, and resolve encounters through fighting or mercy.

## Features

- Three locations: Ruins, Snowdin, and Waterfall
- Random 20 × 55 maps with five rooms, connected corridors, an entrance and an exit
- Enemy markers on the map. Walk onto `!` to start a regular encounter, press T in Toriel's room to talk
- Six enemies: Napstablook, Toriel, Greater Dog, Papyrus, Shyren, and Undyne
- FIGHT timing bar: stop the marker with Space, timing determines attack strength
- ACT and SPARE: each enemy has an ACT action and a required number of acts before sparing
- Enemies attack with falling or horizontal bullets
- Experience and five player levels. Resolving an encounter gives 10 XP, level-ups improve stats and restore HP
- Toriel dialogue with five endings: snail fact, joke, peaceful advice, staying, and insisting on leaving
- Save/load

PDCurses source is bundled in `vendor/PDCurses` and compiled by CMake


## Controls

| Context | Key | Action |
| --- | --- | --- |
| Start menu | 1 | New game |
| Start menu | 2 | Load saved game |
| Exploration / dodging | WASD or arrow keys | Move |
| Exploration | T | Talk to Toriel while in her room |
| Exploration | Ctrl+S | Save |
| Exploration | L | Load |
| Battle menu | F | Fight using the timing bar |
| Timing bar | Space | Stop the marker |
| Battle menu | C | ACT |
| Battle menu | P | Spare if ready; otherwise spend the turn |
| Dialogue | 1, 2, 3 | Choose a displayed response |
| Dialogue choices | Q | Cancel the conversation |
| Main menu / exploration / battle | Q | Quit |
| Ending screen | Space | Close |

### Map symbols

- `@`: player
- `#`: wall
- Space: walkable floor or corridor
- `!`: unresolved ordinary encounter
- `T`: unresolved Toriel encounter
- `I`: location entrance
- `O`: location exit

## Progression

Resolve both encounters in a location to unlock progression to next location. Defeating and sparing count. In Toriel's dialogue, choose 3 then 2 to insist on leaving and begin her battle.

The route is Ruins → Snowdin → Waterfall. Previous locations are replaced when advancing. Leaving Waterfall after resolving its encounters completes the game.

## Save files

The game writes `umbra.s` in its current directory. Last save replaces the previous save, there is one slot and no autosave.

Saving/loading is available during exploration, not during a battle or dialogue. Starting a new game does not overwrite the existing file until new save.

## Credits

- Undertale, its characters, and the original dialogue: Toby Fox and the Undertale team. Umbra is an unofficial educational project.
- Dialogue reference: https://hushbugger.github.io/dialogue/
- PDCurses: https://github.com/wmcbrine/PDCurses 


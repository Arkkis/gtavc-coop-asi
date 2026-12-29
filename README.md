# Vice City Co-op

Two-player co-op for the original PC version of Vice City, as an ASI plugin. One player hosts and plays the story;
the other joins and plays in the same world. Works beside other ASI mods (both players need the same mods and settings: the
game warns and names any that differ).

Questions, bug reports and news: the [Discord server](https://discord.gg/hBREqxz3Sc), with a channel for each of the author's mods.

## Requirements

- **The 1.0 exe** of Vice City: the co-op plugin only knows that build. Steam and other later releases ship a newer exe: downgrade it
  first. Versions and downgrading: [PCGamingWiki](https://www.pcgamingwiki.com/wiki/Grand_Theft_Auto:_Vice_City)

  This project does not distribute game files or exes.
- **ASI Loader**: download the [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader/releases) by ThirteenAG.
  From the release assets, grab `dinput8.dll` and place it in your game's installation root directory (the folder containing the game exe).

## Installation

1. Download `GTAVC-Coop-<version>.zip` from this repository's Releases page.
2. Unzip it into the game folder (the one with the game exe and `dinput8.dll`). It adds a `scripts` folder (created if missing) holding
   the plugin `coopvc.asi` and `coopvc.ini.example` beside it; `README.txt`, `LICENSE.txt` and `CHANGELOG.txt` land in the game folder.
3. Optional: change the keys and the other settings in the game, under CO-OP in the main or pause menu (PLAYER, GAME, KEYS, NETWORK AND UPDATES). They are kept in
   `coopvc.ini` beside the plugin; `coopvc.ini.example` lists its lines. The keys: `host`, `join`,
   `online` (F1-F12, a letter or a digit; defaults F9, F10, F11) and `paste` (a letter or digit used with Ctrl; default V).
4. Optional: play as someone else. CO-OP > PLAYER > PLAYER in the menu offers the game's own characters (left and right change it at once, a letter jumps to the next name that starts with it); the other player sees your pick.
   For a skin of your own, put its `.dff` and `.txd` in `players/<name>/` in the game folder and pick it on the same row. Outfits: `<outfit>.dff`/`.txd` beside it (such as `player2`); a voice: `voice.sdt` and `voice.raw`. The other player sees your skin only if they have the same folder; otherwise the game's own model.

Both players need the same plugin version, and the same other mods.

With a mod that brings its own story script (a total conversion), free roam and its missions run linked, but its story is untested in co-op:
shared side jobs, two-player races, the other player's shop visits and interior doors, and the 100% checklist are off, and the host starts the side jobs.

## Playing

From the main menu's CO-OP page, or in game: **F9** hosts, **F10** joins the address in `coop.txt`, **F11** hosts online (Ctrl+V pastes an address into
the join box). The keys can be changed in the ini file.

## Building from source

The shared co-op core is a git submodule at `core/` (repo `gta-coop-core`): clone with it, `git clone --recursive <url of gtavc-coop-asi>`
(after a plain clone: `git submodule update --init`). Build with `core/tools/asi-lock-build.sh release` (clang-cl and the MSVC SDK, see
`core/AGENTS.md`); the plugin lands in `build-vc-release/coopvc.asi`.

## Licence

MIT, see `LICENSE`. Vice City is Rockstar Games' property; this project contains none of its code or files.

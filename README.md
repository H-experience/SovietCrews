# Your Shift Ends When the Road Ends

A mod (file name `SovietCrews.dll`) for **Workers & Resources: Soviet Republic**. Bulldozers, excavators, pavers, rollers and cranes go straight on to the next site instead of driving back to the construction office after every piece.

## The problem

Draw a long road in one go and one bulldozer builds it in one go. Click the same road together from pieces, with a junction here and there, assign them to an office yourself, and it goes wrong:

- After each piece the machine heads for home, even if the next piece starts right in front of it.
- Worse: a piece in the middle cannot be reached until the piece before it is finished. If you gave the pieces to an office yourself, the office tries anyway, fails, and **strikes the piece off its list without telling you**. Nobody ever builds it.

## What the mod does

- **Straight on.** When a machine has finished, it takes the next site of its own office where it is needed. High priority first, then the nearest.
- **Nothing gets lost.** Pieces that cannot be reached yet stay on the office's list and are built when it is their turn.
- **Waiting instead of commuting.** If a machine is needed again soon on the same road, it waits there, for example a roller while the next piece gets its asphalt. If nothing moves for 5 days, it drives home.

## Measured

Same save, same machines, all goods on site:

| Road | With the mod | Without |
|---|---|---|
| Gravel, 5 pieces, assigned by hand | all after 17 days | 1 piece, the rest never |
| Asphalt, 3 pieces, assigned by hand | all after 33 days | 1 piece, the rest never |
| Gravel, 5 pieces, office searches by itself | all after 17 days | all after 17 days |
| Asphalt, 3 pieces, office searches by itself | all after 34 days | 2 of 3 after 36 days |

## Roadworks Traffic

With [Traversable Construction Zones 0.2.3](https://steamcommunity.com/sharedfiles/filedetails/?id=3815518570) or [Roadworks Traffic 0.3.1](https://steamcommunity.com/sharedfiles/filedetails/?id=3848820629), crews can reach jobs across unfinished ground roads. Use only one version of Roadworks Traffic. Its speed limits still apply. Plans, unfinished bridges and tunnels do not provide a new route.

SovietCrews checks for working road routing when it first checks a road on each map. Look for `Roadworks Traffic active` in `SovietCrews.log`. If the check fails, the usual rules stay in effect. There is no new setting or save data.

## Not a cheat

- Machines drive every metre themselves, at their own speed and with their own fuel. The mod never moves anything by a jump.
- The game's own rules decide who may work where: goods, free places for machines, phases, priority, the offices you assigned.
- Machines low on fuel, worn out or ordered elsewhere go home as before. So do machines whose office is set to "only on trucks", if they are slower than 40 km/h.

## Good to know

- An office only works on its own list. The mod does not take sites from other offices.
- Trucks, buses, helicopters and construction trains work as before. Trains already go on to the next piece of track by themselves.
- The mod adds nothing to the save. You can remove it at any time.
- Multiplayer (RepublicMP) is not tested.

## Install

You need the Steam version, build 26953348. With any other build the mod switches itself off and says so.

**Use one loading method.** If you use either launcher, skip the bundled `loader` folder, including `xinput9_1_0.dll`. When switching from a manual install, remove the `SovietCrews.dll` line from `mods.txt`. Keep any loader needed by other mods. If you previously copied this plugin into the launcher's local plugins folder, move that copy out before using the Workshop version.

**With [Soviet Mod Loader](https://steamcommunity.com/sharedfiles/filedetails/?id=3839893111)** subscribe to this item, open `SovietModLoader.exe`, enable `SovietCrews` under Plugins and launch the game. The launcher finds the Workshop files automatically.

**With [TesmioLoader](https://steamcommunity.com/sharedfiles/filedetails/?id=3773169177)** subscribe to the mod, open `tesmiolauncher.exe` and check `SovietCrews.dll` under **Plugins**. Click **Launch**. Nothing to copy. On Linux, set this as launch option in Steam (right click the game, Properties, General) and start the game as always:

```
WINEDLLOVERRIDES=xinput9_1_0=n,b bash -c 'IFS=; exec ${@/SovietRepublic?*.exe/SovietRepublic/tesmiolauncher.exe}' -- %command%
```

**Manual installation without either launcher**

1. Close the game. Open its folder (Steam: right click, Manage, Browse local files).
2. From the Workshop item’s `plugins` folder (or the top level of the standalone ZIP), copy `SovietCrews.dll` there.
3. **If you already have a `mods.txt`** (RepublicMP, Enhanced Maps, Path Signals, Undo): add a last line `SovietCrews.dll` to it. Do not copy the loader.
   **If not:** also copy `xinput9_1_0.dll` and `mods.txt` from the folder `loader`.
4. Linux and Steam Deck only: in Steam right click the game, Properties, General, Launch options, and paste `WINEDLLOVERRIDES="xinput9_1_0=n,b" %command%`. Without it the mod does not start. All steps are in the [Linux guide](https://steamcommunity.com/sharedfiles/filedetails/?id=3865301722).

To remove a manual install, delete the line in `mods.txt`. `SovietCrews.log` in the game folder says what the mod did.

Optional `SovietCrews.ini` next to the DLL:

```ini
[SovietCrews]
; 0 = machines never wait at a site, they only go on if there is work right now
Wait=1
; longest wait in days
WaitDays=20
```

## Is the Workshop file built from this source?

You can check it. GitHub builds every [release](https://github.com/H-experience/SovietCrews/releases) from this source, and the release links to the build log, the checksums and a signed proof of origin. Compare the checksum of `SovietCrews.dll` from the `plugins` folder of the Workshop item with the one in the release of the same version. Or build it yourself: `./build.sh` with Zig 0.16.0 gives exactly the same file.

## Build and test

`./build.sh` needs [Zig](https://ziglang.org) 0.16.0. The tests in `tests/` run in the real game, invisibly and with a read-only copy of the game folder.

To test the unfinished approach, boot the planned lab save with `tools/boot.sh --tesmio SC_TESMIO=/path/to/tesmioloader --roadworks=/path/to/plugins`, then run `python3 tests/roadworks.py active`. Repeat from a fresh lab without the last boot argument and run `python3 tests/roadworks.py closed`.

Not affiliated with 3Division or Hooded Horse. No game code or game files are included.

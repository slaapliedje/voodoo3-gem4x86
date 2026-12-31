# 3dfx's Glide for gem4x86

For the Voodoo 3 and Banshee (h3) on [gem4x86](https://github.com/slaapliedje/gem4x86), from 3dfx's source as
[kept by Ozkan Sezer and others](https://github.com/sezero/glide). Not made or approved by 3dfx, whose trademark the name is.

| | For | Made by | Goes to |
|---|---|---|---|
| `GLIDE2X.DLL` | Windows programs | `tosx86/win/build.sh` (mingw) | `C:\WINDOWS\SYSTEM` |
| `GLIDE2X.OVL` | DOS programs | `tosx86/ovl/build.sh` (Open Watcom in `$WATCOM`) | the game's folder, in the place of its own |
| `libglide3.a` | gem4x86's own programs, Glide 3.10 | `tosx86/build.sh` (gem4x86's SDK) | |

`GLIDE2X.DLL` works on gem4x86 only, not on Windows: the kernel lends it the screen and the card (`tosx86/fxtos.c`).

Tried on one PC, an AMD K6-III+ with a Voodoo 3: Unreal Tournament, Quake (GLQuake), Myth: The Fallen Lords, Myth II and the beginning of Ultima IX (Windows), Tomb Raider (DOS). There is no 3DNow! code in it yet.

The licence is 3dfx's, in `LICENSE`: changes to Glide stay open. Without any warranty.

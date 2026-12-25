# Playing on two screens with PokeDaisy

[PokeDaisy](https://pokedaisy.com) is a free GB/GBC/GBA player for dual-screen Android handhelds. The game
runs on one screen; your party, bag and battle info show on the other. Pokémon Interstellar has its own
**game kit** for it: a small `.pdkit` file that tells the app where to look. It contains no game data.

> **Not tried on a real device yet.** It was tested with PokeDaisy's own desktop code. If something is off
> on your handheld, please open an issue.

## What you need

- PokeDaisy 1.7.2 or later
- The Pokémon Interstellar ROM, which you make yourself (below)
- The `.pdkit` file **of the same version**, from [Releases](https://github.com/Kiddsh9331/pokemon-interstellar/releases)

**A kit fits exactly one ROM.** With any other version the app falls back to reading the game by itself:
party, bag and money still show, but the extras below do not.

## Making the ROM for demo v0.99t

ROMs are not distributed here. You can build one on Linux or WSL, and you need no base ROM:

```bash
sudo apt install build-essential binutils-arm-none-eabi gcc-arm-none-eabi libnewlib-arm-none-eabi libpng-dev python3
git clone --depth 1 --branch v0.99t https://github.com/Kiddsh9331/pokemon-interstellar.git
cd pokemon-interstellar
make firered RELEASE=1 -j$(nproc)
sha1sum pokefirered-release.gba
```

`RELEASE=1` matters: the kit does not fit the development build. The last line must show:

```
0c2101ee3218dea8a8807cef80aa358333d77cbd
```

If it shows something else, your compiler is a different version (the kit was made with `arm-none-eabi-gcc` 14.2.1).
The game still plays, but the kit will not fit.

## Adding the kit

1. Copy the ROM and the `.pdkit` file to your handheld.
2. In PokeDaisy, go to **Settings > LIBRARY > GAME KITS > ADD A GAME KIT** and pick the `.pdkit` file.
   Opening the file with PokeDaisy works too.
3. Start the game.
4. For a full 16:9 picture, choose **EXPAND** under **SETTINGS > ASPECT**. Menus and other full-screen
   pictures keep their normal width.

## What the kit adds

- Picking moves and switching Pokémon by touch
  (in the two tag battles, switch with the buttons: a touch sends in the neighbour)
- A Pokédex, with pictures from your own ROM
- Guide pages: what to do next, items, shops and tips
- The next boss, with place and level (not its team)
- PC boxes, to look at only
- EXPAND, which fills a 16:9 screen with more of the map

There is no map picture. FLY, PC ANYWHERE and using items from the second screen are off on purpose, because
they could skip parts of the story. NO HMS NEEDED, EXP SHARE, LOW HP BEEP and LEVEL CAP are off because
they do not work well with this game.

**Playing without the kit?** Leave NO HMS NEEDED, EXP SHARE, LOW HP BEEP and DAY AND NIGHT switched off.

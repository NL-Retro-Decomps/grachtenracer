# Comparing the port with the original

The same race runs in two programs that both write down every boat in every frame:

- the original: `src/` built with Visual C++ 6.0, so the machine code of the game, with
  a few lines added in a copy (`build_reference.py` lists them);
- the port, with `--race-log`.

In both the clock goes on by 20 ms a frame, the random numbers start the same, there is
no sound, and the computer steers the player's boat, or a fixed list of keys does.
`racelog.cpp` is the same file in both programs.

```sh
python3 -I tools/build/build.py                 # the VC6 build, see the README of the repository
python3 -I port/compare/build_reference.py      # build/compare/GrachtenRacer.exe
```

Put `Media` of the installed game next to that program (a link will do) and start it with
Wine on a screen of 640x480. It takes its options from the environment:

| Variable | Option of the port | What it is |
|---|---|---|
| `RACE_LOG=Z:\path\original.log` | `--race-log FILE` | the file to write |
| `RACE_TRACK=1` | `--track 1` | the track |
| `RACE_CHARACTER=1` | `--character 1` | the player |
| `RACE_FRAMES=3000` | `--frames 3000` | how many frames |
| `RACE_KEYS=1` | `--keys` | keys steer instead of the computer |
| `RACE_NUDGE=100` | | the player starts that many millionths of a metre to the side |
| `RACE_HOLD=8000` | | keep the last frame on the screen for so many ms, for a picture |

The port plays the original game in such a race, whatever the settings say. With `--enhanced` it plays
the enhanced one: that shows whether a setting that should only change the picture changes the race.

Then:

```sh
python3 -I port/compare/compare.py original.log port.log
```

## How to read it

The original repeats itself to the last bit. The port can't match that: today's compilers
round in other places than Visual C++ 6.0. A race makes such a difference bigger and
bigger, as one boat then hits another one just a bit differently. So compare the original
with itself too, once without and once with `RACE_NUDGE`. The port is right when it
drifts away as slowly as the original does from itself after a nudge.

## Results of 24 December 2026

The port on Linux, against the original in Wine:

- All 16 tracks, the first 9 seconds (450 frames, the boats leave after 240): the boats are
  less than 7 mm apart on 13 tracks, and at most 46 cm on the other three. After a nudge of
  0.1 mm the original is up to 15 cm away from itself.
- The Amstel for 80 seconds, computer steering: port and original end up in different places,
  as does the original after a nudge. All boats together cover 9173 m in the port, and 8866
  to 9266 m in three runs of the original.
- The Amstel for 22 seconds with the keys: at most 8 m apart; the original after a nudge 46 m
  and 98 m.
- The picture at 640x480: the same but for two things. The original draws in 16-bit colour
  here, and half a pixel further down and to the right, as old versions of Direct3D do.

Not compared: a whole race to the finish, the port on Windows, and the sound (the original
needs the A3D library for it).

The port gives the drops of spray random numbers of their own. In the original they share
them with the rest of the race, where one drop a frame too late changed all that followed.
The test build of the original does the same.

# Website design direction

The owner chose "game-themed" with light and dark following the system
(2026-11-28), and later asked for the colors and feel of the game itself, drawn
by us rather than taken from the game files. The concrete choices below were
proposed by Claude from those answers; change anything here and the pages follow.

Dial: ENERGY 2 / RHYTHM 2 / MOTION 1

## Identity

- **Theme:** the game is a boat race through Amsterdam canals. The site takes its setting, colors and type from the game's intro and winner movies, but contains no game art, logos, screenshots or music: every shape is our own drawing. The footer's "no game files are hosted here" stays true.
- **Motif:** a canal scene along the top of every page (`grachtenweb/scene.py`): a hazy back row of houses, a front row of gabled canal houses in brick, stone and painted facades, and a humped brick bridge with an iron railing, as in the intro. The navigation sits on the water below it. In dark mode the scene is at dusk, with lit windows.
- **Progress:** a race lane. A red-and-white speedboat (like the one in the intro) sits at the matched share of the game code; the checkered flag is 100%.
- **Logo:** none. The name is set in text, in the game's title style.

## Palette

Measured from frames of `Intro.mpg` and `Winner.mpg`: olive-teal water
(`#5c7161`, `#79886a`), a hazy sage sky (`#8da892`, `#bdc3a2`), dark olive
shadows (`#2c2b1d`), the boat's red and white, and the winner movie's sunset gold
(`#da9434`).

| Token | Light (hazy day) | Dark (dusk) | Use |
|---|---|---|---|
| page | `#e6e9dc` | `#14160f` | background |
| card | `#f4f5ec` | `#1d2017` | tables, panels |
| ink | `#1f2318` | `#e7e8da` | text |
| muted | `#4a5240` | `#a6ab96` | secondary text |
| link | `#8f2c20` | `#f0a08c` | links |
| water | `#4d6156` | `#2a3a33` | the band with the navigation |
| button | `#a3322a` boat red | `#e8735c` | primary buttons |
| **matched** | `#c27c12` sunset gold | `#d28a24` | matched code, the chart line, current page |
| effective | `#008a7c` | `#14a090` | effective code |

Matched/effective pass every check of the dataviz validator in both modes
(lightness band, chroma, colorblind separation, contrast on the card surface).
All text passes WCAG AA on page, card and tint; the lowest is the navigation on
the water at 5.9:1.

## Type

- **Titles** (site name, page titles, the big percentage): heavy italic sans (Arial Black, falling back to bold italic Helvetica/Arial/DejaVu), like the game's "GRACHTEN RACER" and "THE END" titles. The site name is uppercase like the game's; nothing else is.
- **Verdana** (fallback DejaVu Sans) for text and **Trebuchet MS** for section headings: the typefaces of the web around 2000, when the game came out, and Verdana stays readable in dense tables.
- **Monospace** only for addresses and hex, where digits must line up.

## Motion

Hover and focus states only. The boat doesn't move on its own.

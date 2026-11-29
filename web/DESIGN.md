# Website design direction

On 2026-11-29 the owner compared three local prototypes. They chose prototype 2,
"Race-HUD", as the base for the whole site. They also asked for the lit-windows
city map from prototype 3, "Lichtjes", on the functions page. Earlier choices
still hold: the game's colours and feel, drawn by us rather than taken from the
game files (2026-11-28), and light and dark following the system. Claude proposed
the concrete values below. Change anything here and the pages follow.

Dial: ENERGY 3 / RHYTHM 2 / MOTION 2

## Identity

- **Theme:** the site is the game's race screen. A dark band at the top holds the title, the matched share as a large readout, slanted menu tabs and a canal at dusk. The band stays the same in light and dark mode, like the white-on-black title cards of the game's movies. The rest of the page follows the system theme.
- **Motif:** the slant (-14 degrees) and cut corners of racing game menus. They appear on the tabs, buttons, position boxes and panel corners, and nowhere else.
- **Cover:** the game's box cover sits beside the title on every page, because the owner asked for it (2026-11-29). It is the only game artwork on the site: a photo of the CD case front, straightened and cropped, credited to Davilex in the footer. The speed lines run in from the edge of the screen to the cover.
- **Canal:** the scene from `grachtenweb/scene.py` runs along the bottom of the band on every page: gabled houses, a humped bridge with an iron railing, lit windows. Every shape in it is our own drawing. No game files, screenshots or music are on the site, so the footer's "no game files are hosted here" stays true.
- **Progress:** on the home page the water becomes a race track. A red-and-white speedboat sits at the matched plus effective share of the game code. A checkpoint marks every 10%, and the checkered flag is 100%. The panel below shows the distance to the next checkpoint.
- **Results:** the home page reads like race results: the next checkpoint, a timing tower with the top five (plus an open slot while there are fewer than five), the latest finishes as a lap table, the chart and the steps to enter.
- **Logo:** none. The name is set in text, in heavy italic capitals like the game's title.

## The map on the functions page

Every game function is one window, in address order from the top left to the
bottom right, grouped into canal houses at dusk (`static/city.js`). A window
lights up gold when its function matches. Effective windows are half lit in teal,
and windows in progress have only a lit frame. The states differ in shape as well
as colour. The houses follow a fixed pattern, so the city looks the same on every
visit. The rows are balanced, so the last one is not a few houses on their own.

- **Filters:** when the list is filtered, the windows of the matching functions stand out and the rest of the city dims. The page carries the matches as one bit per function, so the map and the list always agree.
- **Use:** pointing at a window shows its address, name, size and status, and a click opens the function. A tap on a touch screen shows the same label with a link. The map is one tab stop: the arrow keys walk the functions (up and down go a floor), Page Up and Page Down jump a house, Home and End go to the ends, Enter opens and Escape closes.
- **Data:** `/api/map` sends all functions in one compact JSON (about 79 KB, 14 KB compressed). Its ETag is the latest build, so a browser downloads it again only after a new build of main. Without JavaScript, or when loading fails, the table below the map lists the same functions.

## Palette

The colours are drawn from the same frames of `Intro.mpg` and `Winner.mpg` as before:
the boat's red and white, the winner movie's sunset gold, and the olive water.

| Token | Light | Dark | Use |
|---|---|---|---|
| page | `#ecebe3` | `#10120e` | background |
| panel | `#fbfaf5` | `#181c15` | panels, tables |
| ink | `#12140f` | `#eff0e6` | text |
| muted | `#4b5044` | `#a9af9c` | secondary text |
| link | `#a3271c` | `#f4a58f` | links |
| button | `#b3261e` | `#c42d21` | primary buttons, step numbers |
| **matched** | `#b56f00` | `#d28a24` | matched code, the chart line, the checkpoint bar |
| effective | `#008a7c` | `#25b5a2` | effective code |

The band, the timing tower and the map panel are dark in both themes: `#0b0d0a`
with text `#f3f3ea`, labels `#b3b8a5`, gold `#eaa93f` for the current tab and the
positions, and links `#f6b3a1`. The map's lit windows are `#f5bb4b`, its effective
windows `#35d2bd`.

Checks, run on a local copy with the real progress file:

- **Status colours:** matched and effective pass every check of the dataviz validator in both modes: lightness band, chroma, colour-blind separation and contrast on the panel.
- **Map windows:** the window colours fail only the validator's dark lightness band. That is deliberate, because lit windows have to be brighter than the band allows. Colour-blind separation (13.4) and contrast pass.
- **Text:** passes WCAG AA on every page, in light and dark, on desktop and phone. The lowest measured contrast is 5.6:1.

## Type

- **Archivo** for text and headings. The site name is Archivo italic at weight 900 and 122% width, in capitals. Page and section titles are italic and slightly wide.
- **Saira** for readouts, numbers in tables, tabs, buttons and labels. It is made for screens like a race HUD, and its figures line up.
- **Monospace** only for addresses and hex, where digits must line up.
- Both fonts are under the SIL Open Font License 1.1 and are served by the site itself, so no request goes to a font service. `tools/subset_fonts.py` makes the four WOFF2 files from the upstream variable fonts, keeping Latin characters and only the weights and widths the CSS uses. The license texts are next to the fonts.

## Motion

On the home page the boat sails in from the start and the checkpoint bar fills,
once, on load. This draws the eye to how far the race has come. Both are skipped
when the system asks for reduced motion. Otherwise only hover and focus states
change. The map does not animate.

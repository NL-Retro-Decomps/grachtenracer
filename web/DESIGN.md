# Website design direction

On 2026-11-29 the owner chose a new look for the site: "Autorun", the menu that
opened when you put the game CD in. It replaces the earlier race-HUD look and
matches the hub at retrodecomps.nl, so the two read as one family. The race
parts stay: the boat on the canal, the checkpoints, the timing tower and the
lit-windows city map on the functions page. Earlier choices still hold: the
game's colours and feel, drawn by us rather than taken from the game files
(2026-11-28), and light and dark following the system. Claude proposed the
concrete values below. Change anything here and the pages follow.

Dial: ENERGY 3 / RHYTHM 2 / MOTION 2

## Identity

- **Theme:** the game's CD menu. The title band is the sky over the canal: late afternoon in light mode, night in dark mode with the windows lit. The title, the box cover, the matched share in a small window and the numbered menu sit in that sky; the canal houses and the bridge stand against it, and the race runs on the water below.
- **Motif:** the bevel, light on the top and left edges and dark on the bottom and right, the button language of CD menus of the time. It is on the menu, the buttons, the panels and the input fields, and panels cast a hard shadow like a window on the menu. Nothing else is decorated.
- **Menu:** numbered buttons: 1 Play, 2 Progress, 3 Functions, 4 Scoreboard, 5 How it works, 6 Manual, 7 Site status. Without the browser version in the image there is no Play, and the others move down one. The source on GitHub is linked from the footer (since 2026-12-20, when the manual took its place). The number keys follow them (`static/menu.js`), except while typing or with a modifier key held. The current page is orange. The buttons share the row equally, so the menu runs from the cover's left edge to the readout's right edge: one row on wide screens, three columns below 75rem, two on phones. Sign-in sits under the readout on desktop, beside it on tablets and below the menu on phones.
- **Cover:** the game's box cover sits beside the title on every page, because the owner asked for it (2026-11-29). It is the only game artwork on the site: a photo of the CD case front, straightened and cropped, credited to Davilex in the footer.
- **Canal:** the scene from `grachtenweb/scene.py`: gabled houses, a humped bridge with an iron railing, lit windows. Every shape in it is our own drawing. No game files, screenshots or music are on the site, so the footer's "no game files are hosted here" stays true.
- **Progress:** on the home page the water becomes a race track. A red-and-white speedboat sits at the matched plus effective share of the game code. A checkpoint marks every 10%, and the checkered flag is 100%. The panel below shows the distance to the next checkpoint.
- **Results:** the home page reads like race results: the next checkpoint, a timing tower with the top five (plus an open slot while there are fewer than five), the latest finishes as a lap table, the chart and the steps to enter.
- **Title:** set in Bungee capitals with a hard orange shadow, like the extruded logos on CD menus. There is no separate logo.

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

## Play

The game in the browser, agreed with the owner on 2026-12-24 (docs/PLAN.md, "The browser version"):

- **One panel:** it shows one thing at a time: choose your copy, copying with a progress bar, or ready to play. Errors come above it and say what to do.
- **Buttons:** Play and Play full screen are orange, and so is "Play in your browser" on the home page: they are what the page is for. The rest are ordinary buttons.
- **Saved games:** "Save as a file" and "Load from a file", in their own section under the panel. Loading asks first when it would replace something.
- **While playing:** the game covers the page and gets every key, also the number keys of the menu.
- **No screenshots:** the page has no pictures from the game, like the rest of the site.

## Milestones

Every 10% checkpoint of the matched bytes (the same count as the "Next checkpoint" panel) gets a celebration on the home page, chosen by the owner on 2026-12-20 (`static/milestones.js`):

- **When:** the first time a browser opens the home page after a new checkpoint. The browser remembers the highest checkpoint it has seen; a first visit celebrates the latest one, so every newcomer sees a show once. At 100% every visit to the home page gets the finale, also when the browser has seen it before.
- **Fireworks:** shells rise from the canal and burst over the houses, the grind machine's fireworks in the site's lights (window gold, orange, teal, the sky's pink). 7 seconds; 100% gets a 20-second show with more salvos.
- **Dancers:** the avatars of everyone in the checkpoint's stretch (up to 16, most points in the middle) hop along the bottom of the window with their names, each on its own beat; a coloured disc with the first letter when an avatar does not load.
- **Sound:** the bangs, whistles and crackles of the fireworks (Web Audio, from the grind machine) and one of the owner's cheering clips in `static/sounds/solved/` at random; the show lasts as long as the clip. Sound is on by default. The Sound switch starts and stops the music while the banner is open. A browser can hold sound back until the visitor has clicked on the page: then the banner offers **Play with sound**, and the first click or key (the Sound switch too, which then stays on) starts it.
- **Banner:** "40% matched!" with the date, the pull request and everyone who earned points in that stretch, most points first: the checkpoint's own entry of the Milestones list. 100% names everyone who earned points in the whole project, with their totals, and says "Finished! Every byte matches" with the checkered flag. Close or Escape ends it, with the fireworks, the avatars and the sound.
- **Switches:** "Fireworks" (fireworks and avatars) and "Sound" next to the Milestones heading, both on until the visitor turns them off, kept in the browser. The banner shows either way.
- **History:** reached checkpoints on the track turn gold and show their date on hover; the Milestones list under the checkpoint panel has every reached checkpoint with its people.
- **Simulator:** `python -m grachtenweb sim` (README).

## Palette

| Token | Light | Dark | Use |
|---|---|---|---|
| page | `#efe7d6` | `#0c1120` | background: the quay, or the canal at night |
| panel | `#fffaf0` | `#121a31` | panels, tables, the readout |
| ink | `#1a1530` | `#f1efe8` | text |
| muted | `#4c4658` | `#b8b6c9` | secondary text |
| link | `#24358a` | `#aebcff` | links |
| button | `#1f2a55` | `#25316a` | menu and buttons, with a lighter top-left and darker bottom-right edge |
| **accent** | `#ff7a1a` | `#ff7a1a` | the current menu item, sign-in, the title's shadow |
| matched | `#b56f00` | `#d28a24` | matched code, the chart line, the checkpoint bar |
| effective | `#008a7c` | `#25b5a2` | effective code |

The sky runs from `#f7e2b8` to `#ec9a62` in light mode and from `#070b1f` to
`#2b2f5e` in dark mode, the same as the hub. The timing tower and the map panel
are night panels in both themes: `#0b1022` with text `#f3f1ea`, labels
`#b8b6c9`, gold `#ffb347` for the positions and links `#ffc58f`. The map's lit
windows are `#f5bb4b`, its effective windows `#35d2bd`.

Checks, run on a local copy with the real progress file and on an empty site:

- **Status colours:** matched and effective pass every check of the dataviz validator against the new panels, in both modes: lightness band, chroma, colour-blind separation (11.6 light, 14.6 dark) and contrast.
- **Text:** no text falls below WCAG AA on any page, in light or dark, on desktop or phone.

## Type

- **Bungee** for the title, headings, the menu and the large numbers: chunky signage capitals like the CD menus of the time.
- **Barlow** for text, labels, buttons and numbers in tables: a plain grotesque close to Dutch road-sign lettering, with figures that line up.
- **Monospace** only for addresses and hex, where digits must line up.
- Both fonts are under the SIL Open Font License 1.1 and are served by the site itself, so no request goes to a font service. `tools/subset_fonts.py` makes the four WOFF2 files from the upstream files, keeping Latin characters. The license texts are next to the fonts.

## Motion

On the home page the boat sails in from the start and the checkpoint bar fills,
once, on load. This draws the eye to how far the race has come. Both are skipped
when the system asks for reduced motion. Otherwise only hover, press and focus
states change. The map does not animate.

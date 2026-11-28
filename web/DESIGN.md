# Website design direction

The owner chose "game-themed" with light and dark following the system
(2026-11-28). The concrete choices below were proposed by Claude from that
answer; change anything here and the pages follow.

Dial: ENERGY 2 / RHYTHM 2 / MOTION 1

## Identity

- **Theme:** the game is a boat race through Amsterdam canals. The site borrows the setting, not the game: no logos, screenshots, art or music from the game (see docs/PLAN.md, section 6).
- **Motif:** a row of canal-house gables (step, bell and neck gables) along the top of every page, drawn as simple shapes. Progress is shown as a race lane: the boat's position is the matched share of the game code, and the finish flag is 100%.
- **Logo:** none. The site name is set in text.

## Palette

| Token | Light | Dark | Use |
|---|---|---|---|
| page | `#f5efe3` warm paper | `#101c1c` night canal | background |
| card | `#fbf8f1` | `#172726` | tables, panels |
| ink | `#1c2626` | `#ebe6da` | text |
| muted | `#4b5755` | `#a7b1ae` | secondary text |
| link | `#8b3a26` brick | `#f0a184` | links |
| water | `#145452` canal green | `#7fd1c8` | header band, headings |
| **matched** (accent) | `#c9600c` Dutch orange | `#e57a24` | matched code, the boat, primary buttons |
| effective | `#00918c` | `#1fa89d` | effective code |

Matched/effective pass the colorblind-safety and contrast checks of the
dataviz validator in both modes; all text passes WCAG AA on every surface.

## Type

- **Verdana** (fallback DejaVu Sans) for text, **Trebuchet MS** for headings: the typefaces of the web around 2000, when the game came out, and Verdana stays readable in dense tables.
- **Monospace** only for addresses and hex, where digits must line up.

## Motion

Hover and focus states only. The boat doesn't move on its own.

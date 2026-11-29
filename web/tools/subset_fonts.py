"""Make the site's web fonts from the upstream font files.

The sources are under the SIL Open Font License 1.1, from the google/fonts
repository (downloaded 2026-11-29):

    ofl/bungee/Bungee-Regular.ttf      Bungee 2.000   sha256 c4f5361ce120af3e...
    ofl/barlow/Barlow-Regular.ttf      Barlow 1.408   sha256 95aa02c7c43096e0...
    ofl/barlow/Barlow-SemiBold.ttf     Barlow 1.408   sha256 86577cb32f8abe36...
    ofl/barlow/Barlow-Bold.ttf         Barlow 1.408   sha256 84e6a4d61e7c3e21...

The same fonts serve the hub at retrodecomps.nl. The site only shows Latin
text, so each file keeps the Latin characters, drops the hinting, and is saved
as WOFF2.

    pip install fonttools==4.60.1 brotli==1.1.0
    python tools/subset_fonts.py <folder with the four .ttf files>
"""
import sys
from pathlib import Path

from fontTools import subset
from fontTools.ttLib import TTFont

OUT = Path(__file__).resolve().parent.parent / 'grachtenweb' / 'static' / 'fonts'

# The "latin" range Google Fonts uses for its own subsets.
LATIN = ('U+0000-00FF,U+0131,U+0152-0153,U+02BB-02BC,U+02C6,U+02DA,U+02DC,U+0304,U+0308,U+0329,'
         'U+2000-206F,U+20AC,U+2122,U+2191,U+2193,U+2212,U+2215,U+FEFF,U+FFFD')

FONTS = [
    ('Bungee-Regular.ttf', 'bungee.woff2'),
    ('Barlow-Regular.ttf', 'barlow.woff2'),
    ('Barlow-SemiBold.ttf', 'barlow-semibold.woff2'),
    ('Barlow-Bold.ttf', 'barlow-bold.woff2'),
]


def make(source: Path, target: Path):
    font = TTFont(source)
    options = subset.Options()
    options.flavor = 'woff2'
    options.hinting = False
    # Tabular figures line up the numbers in tables and readouts.
    options.layout_features = options.layout_features + ['tnum', 'lnum', 'pnum', 'case']
    # Keep the copyright notice and the license fields.
    options.name_IDs = [0, 1, 2, 3, 4, 5, 6, 13, 14]
    sub = subset.Subsetter(options)
    sub.populate(unicodes=subset.parse_unicodes(LATIN))
    sub.subset(font)
    font.flavor = 'woff2'
    font.save(target)
    print(f'{target.name}: {source.stat().st_size // 1024} KB -> {target.stat().st_size // 1024} KB')


def main(folder: str):
    OUT.mkdir(parents=True, exist_ok=True)
    for source, target in FONTS:
        make(Path(folder) / source, OUT / target)


if __name__ == '__main__':
    main(sys.argv[1])

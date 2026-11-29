"""Make the site's web fonts from the upstream variable fonts.

The sources are under the SIL Open Font License 1.1 without reserved font names,
from the google/fonts repository (downloaded 2026-11-29):

    ofl/archivo/Archivo[wdth,wght].ttf          Archivo 2.001  sha256 0e094a7d3c7c4c25...
    ofl/archivo/Archivo-Italic[wdth,wght].ttf   Archivo 2.001  sha256 305d13b4eb80e62f...
    ofl/saira/Saira[wdth,wght].ttf              Saira 1.101    sha256 9d050fc5a01c85f7...
    ofl/saira/Saira-Italic[wdth,wght].ttf       Saira 1.101    sha256 965972c2543b7294...

The site only shows Latin text and uses a few weights and widths (see the
@font-face rules in site.css), so each file keeps those axis ranges and the
Latin characters, drops the hinting, and is saved as WOFF2.

    pip install fonttools==4.60.1 brotli==1.1.0
    python tools/subset_fonts.py <folder with the four .ttf files>
"""
import io
import sys
from pathlib import Path

from fontTools import subset
from fontTools.ttLib import TTFont
from fontTools.varLib import instancer

OUT = Path(__file__).resolve().parent.parent / 'grachtenweb' / 'static' / 'fonts'

# The "latin" range Google Fonts uses for its own subsets.
LATIN = ('U+0000-00FF,U+0131,U+0152-0153,U+02BB-02BC,U+02C6,U+02DA,U+02DC,U+0304,U+0308,U+0329,'
         'U+2000-206F,U+20AC,U+2122,U+2191,U+2193,U+2212,U+2215,U+FEFF,U+FFFD')

# Source file, output file, axis limits. A pair is a range that stays variable;
# a single number fixes the axis there.
FONTS = [
    ('Archivo[wdth,wght].ttf', 'archivo.woff2', {'wght': (400, 900), 'wdth': (100, 125)}),
    ('Archivo-Italic[wdth,wght].ttf', 'archivo-italic.woff2', {'wght': (400, 900), 'wdth': (100, 125)}),
    ('Saira[wdth,wght].ttf', 'saira.woff2', {'wght': (500, 800), 'wdth': 100}),
    ('Saira-Italic[wdth,wght].ttf', 'saira-italic.woff2', {'wght': (700, 800), 'wdth': 100}),
]


def make(source: Path, target: Path, limits: dict):
    font = instancer.instantiateVariableFont(TTFont(source), limits)
    # Write and read back: the subsetter expects every table fully built.
    buffer = io.BytesIO()
    font.save(buffer)
    buffer.seek(0)
    font = TTFont(buffer)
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
    for source, target, limits in FONTS:
        make(Path(folder) / source, OUT / target, limits)


if __name__ == '__main__':
    main(sys.argv[1])

# Third-party notices

## Noto fonts (language atlases)

The glyph atlases of the languages Japanese, Traditional Chinese, Thai and Vietnamese (`fonts\bsp_*\` in the game data, made by
`tools/loc/layer.py` / `tools/loc/fonts.py`) and the glyphs added to the game's own `fonts\arial18` and `fonts\viper19` are drawn from:

| Font | Source | Licence |
|---|---|---|
| Noto Sans | github.com/google/fonts `ofl/notosans` (Noto Project Authors) | SIL Open Font License 1.1 |
| Noto Sans JP | github.com/google/fonts `ofl/notosansjp` (Adobe, Reserved Font Name 'Source') | SIL Open Font License 1.1 |
| Noto Sans TC | github.com/google/fonts `ofl/notosanstc` (Adobe, Reserved Font Name 'Source') | SIL Open Font License 1.1 |
| Noto Sans Thai | github.com/google/fonts `ofl/notosansthai` (Noto Project Authors) | SIL Open Font License 1.1 |

The licence text with the copyright lines: [data/loc/OFL.txt](data/loc/OFL.txt). It goes with the data into every `fonts\bsp_*\` folder.
The font files are not in this repository: `python -B tools/loc/get_fonts.py` downloads them (checked by SHA-256).

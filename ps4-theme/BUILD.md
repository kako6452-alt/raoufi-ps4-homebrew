# Liquid Glass for PS4: build and install

Developed by Afghanistan Boy

`Image0/` is the complete theme root: every image, icon and colour setting. It has passed `validate_theme.py`. Two steps need Windows PS4 tools that couldn't run in the build environment: converting the audio, and packing the .pkg.

## 1. Check the folder
```
python validate_theme.py Image0
```

## 2. Audio (optional, but needed for the music and sound effects)
The PS4 reads music as ATRAC9 (`.at9`) and effects as `.vag`, both at 48 kHz. The 48 kHz source WAVs are in `Audio_WAV_48k/`.

```
mkdir Image0\sound
PS4_at9tool.exe -e -br 144 -wholeloop Audio_WAV_48k\bgm_home.wav Image0\sound\bgm_home.at9
```
Convert `se_cursor.wav`, `se_decide.wav` and `se_cancel.wav` to `.vag` with your VAG converter (vag2conw or MFAudio). Save them as:
`Image0\sound\se_cursor.vag`, `se_decide.vag`, `se_cancel.vag`

Then set `<homebgm-enable>True</homebgm-enable>` in `Image0/theme.xml` and run the validator again. Leave it at `False` if you skip the music, because `True` without `bgm_home.at9` makes the console fall back to its default music.

## 3. Pack the .pkg
**Easiest:** open a PS4 theme builder such as *PS4 Theme Tools* (ZimnyySTD) or *PS4 Ultimate Theme Creator*. Load the backgrounds, the 9 function icons, the 10 content icons and the colours below, then build. These tools write `param.sfo` and the `.gp4`, then call PkgTool for you.

**orbis-pub-gen (manual):** File > New Project > *System Software Theme Package*. Drag in the **contents** of `Image0` (`sce_sys`, `texture`, optionally `sound`, and `theme.xml`), not the `Image0` folder itself. Then set:

| Field | Value |
|---|---|
| Category | PS4 System Software Theme (`CATEGORY = ac`, `IRO_TAG = 2`) |
| Content ID | `AB0001-CUSA90420_00-LIQUIDGLASSTHEME` |
| Title | Liquid Glass |
| Provider | Afghanistan Boy |
| Version | 01.00 |
| Passcode | `00000000000000000000000000000000` (32 zeros) |

Known failure codes: a missing `IRO_TAG=2` installs it as an app (CE-37695-0), and the category `gd` crashes the console (CE-36329-3).

## Colour settings (already in theme.xml)
| Setting | Value | What it does |
|---|---|---|
| themecolor | 0 (Blue) | Built-in system tint, the closest to Glass Blue |
| fontcolor | #FFFFFFFF | White text |
| fontshadowcolor | #80050A1E | Soft navy shadow |
| focuscolor | #FF4DA3FF | Focus ring (Glass Blue) |
| homescreen-dimmer | #2EFFFFFF | Frosted glass band over the top function area |
| functionscreen-dimmer | #14FFFFFF | Light frost over the function screen |
| titlename-dimmer | #4D0A1430 | Dark glass behind game titles |

## Content icon slots
Builder tools ask for each slot by name. Assign them like this:

| Slot | File |
|---|---|
| Internet Browser | browser.png |
| Capture Gallery | capture_gallery.png |
| Share Play | share_play.png |
| TV & Video | tv_video.png |
| Library | library.png |
| Live from PlayStation | live_from_ps.png |
| USB Music Player | music.png |
| Disc | disc.png |
| Disc (thumbnail overlay) | disc_overlay.png |
| Folder | folder.png |

If you pack by hand with orbis-pub-gen, rename these files to the names used by a theme you've extracted before. The public docs I could reach give the content-icon folder and size, but not the exact file names. The function-icon names are confirmed.

## Regenerate or tweak
`Source/` has the generators (Python 3 + numpy + opencv + Pillow + scipy + rsvg-convert):
`wallpaper.py`, `icons.py`, `screens.py`, `sounds.py`. Edit the palette or shapes and re-run them.

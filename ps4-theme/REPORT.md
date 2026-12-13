# Liquid Glass for PS4: change report

PS4 themes can change only a fixed set of slots. This theme redesigns **every one of those slots** except the animated scene (covered below). Everything else on the PS4 is drawn by the system software, so a theme can't change it without modifying protected system files, which this project doesn't do.

## Redesigned (all theme-supported slots)
| Area | What was made | Spec |
|---|---|---|
| Home screen background | Liquid-glass scene: refractive lens, pill and droplets, layered ribbons, aurora colour field | 1920×1080 PNG |
| Function screen background | The same scene, heavily frosted (Control Centre feel) | 1920×1080 PNG |
| Function area icons (9) | Glass bubbles: Notifications, Friends, Communities, Events, Messages, Party, Trophies, Settings, Power | 128×128 RGBA |
| Focus glows (9) | Glowing focused versions of all 9 icons | 152×152 RGBA |
| Content icons (10) | Squircle glass tiles: Browser, Capture Gallery, Share Play, TV & Video, Library, Live, Music, Disc, Disc overlay, Folder | 512×512 RGBA |
| Font, shadow and focus colours | White text, navy shadow, Glass Blue focus ring | theme.xml |
| Dimmers (3) | Tuned so the PS4's own live overlays act as frosted-glass layers | theme.xml |
| System tint | Blue (0), the nearest of the 8 built-in tints | theme.xml |
| Sound effects (3) | Glass-chime cursor, select and cancel | 48 kHz WAV, needs .vag conversion |
| Home music | 64 s seamless ambient pad with glass bells | 48 kHz stereo WAV, needs .at9 conversion |
| Theme icon | Liquid-drop glass icon (Settings > Themes) | 512×512 |
| Theme art and preview | pic1 info art and the preview thumbnail | 1920×1080, 740×416 |

All artwork is original and drawn in code: no stock images and no Apple or Sony assets.

## Can't be changed by a PS4 theme
- **Quick Menu, Settings pages, the Notifications list and pop-ups, the Trophy screens, the Friends and Profile screens, and the Library app's inside screens.** These are system UI. A theme only reaches their function-area icons, which are done.
- **System font, layout, tile shape and size, menu transitions and focus animation.** These are fixed by the firmware. Rounded corners exist only inside the artwork.
- **Live background blur.** The PS4 can't blur in real time, so the frost is baked into the images. The dimmers add real translucent layers on top.
- **Notification, trophy, startup and power sounds.** Only the home music and the cursor, select and cancel effects can be changed.
- **Game tiles.** These show each game's own art.
- **Custom accent colours for the system tint.** Only the 8 built-in tints are allowed.

## Supported but not built yet
- **Animated (dynamic) background.** Themes can use a DDS frame scene, capped at 6 MiB and 48 frames. It needs a `plane.mdx` model file taken from an existing dynamic theme, which I couldn't author or test here. A slowly drifting glass scene is the natural next step.

## Not verified
- **Not tested on a console.** Every file has been checked against the documented sizes and formats (`validate_theme.py`, 34 checks), but nothing has been installed or applied on a PS4.
- **The .pkg isn't built.** Packing needs Windows PS4 tools (PkgTool or orbis-pub-gen, at9tool, a VAG converter). See BUILD.md.
- **Content-icon file names** are descriptive. Assign them by slot in your theme builder (table in BUILD.md).
- **Re-applying after reboot.** On a jailbroken PS4, custom themes need the jailbreak active on each boot to be applied again.

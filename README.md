# RAOUFI PS4 HOMEBREW

This repository contains **two** RAOUFI projects:

| Part | Folder | What it is |
|---|---|---|
| **Website dashboard** | repo root (`index.html`, `css/`, `js/`, `config/`, `assets/`) | The browser dashboard, served by GitHub Pages. Kept at the repo root so the live Pages URL keeps working. |
| **Native PS4 app** | [`ps4-app/`](ps4-app/) | A native SDL2 homebrew application that builds into an installable `.pkg` with the OpenOrbis toolchain. See [`ps4-app/README.md`](ps4-app/README.md). |
| Documentation | [`docs/`](docs/) | Build and structure notes. |

Both are **information & discovery** tools only — no jailbreak, exploit, or payload
execution. The native app's build/test status (including what is **not** yet built
or verified) is documented honestly in `ps4-app/README.md`.

---

## Website dashboard

A clean, PlayStation-inspired **application discovery and management dashboard** for
open-source PS4 homebrew. It runs in the PS4 Internet Browser, on desktops, and on
phones, and is fully usable with a controller.

> This is an **information and discovery** interface only.
> It does **not** jailbreak, exploit, or modify a console, and it hosts **no** payloads
> or binaries. Each app entry links to that project's official page.

Developed by **Afghanistan Boy**.

## Features

- PlayStation-inspired dark UI with accent theming and smooth animations
- Works in the PS4 Internet Browser, and on computers, iPhone and Android
- Full controller navigation (D-Pad / left stick / Cross / Circle) plus keyboard
- Firmware **information display** with manual selection and optional user-agent read
- Homebrew **library** with categories, search, descriptions, icons and author/license
- Three languages: **English**, **Persian (فارسی, RTL)** and **Swedish**
- **Offline caching** via a service worker (where the browser supports it)
- Settings: language, accent color, reduced-motion, reset — saved in the browser

## Project structure

```
index.html            Entry page and app shell
css/style.css         Core theme and components
css/responsive.css    Breakpoints for TV, tablet and phone
js/loader.js          Tiny XHR JSON loader (PS4-browser friendly)
js/languages.js       i18n dictionaries (en / fa / sv)
js/firmware.js        Firmware info module (display only)
js/library.js         Homebrew catalog loader + queries
js/controller.js      Gamepad + keyboard spatial navigation
js/app.js             App controller, views, settings, service worker
config/firmwares.json Firmware numbers (editable)
config/apps.json      Homebrew catalog (editable)
sw.js                 Service worker (offline cache)
manifest.json         Web app manifest
assets/               Icons
```

## Run locally

Because the app reads `config/*.json`, serve it over HTTP rather than opening the
file directly (the file also has embedded fallback data, so it still loads from
`file://`, just with the built-in sample catalog):

```bash
# Python 3
python3 -m http.server 8080
# then open http://localhost:8080
```

## Deploy on GitHub Pages

1. Create a new GitHub repository (for example `raoufi-ps4-homebrew`).
2. Upload every file in this folder to the repository root (keep the folder layout).
3. Go to **Settings → Pages**.
4. Under **Build and deployment → Source**, choose **Deploy from a branch**.
5. Select branch **main** and folder **/ (root)**, then **Save**.
6. Wait ~1 minute. Your site appears at
   `https://<your-username>.github.io/<repo-name>/`.
7. On your PS4, open the Internet Browser and go to that URL.

## Edit the catalog

Open `config/apps.json`. Each entry is information only:

```json
{
  "id": "example",
  "name": "Example App",
  "category": "tools",
  "author": "Author Name",
  "license": "MIT",
  "homepage": "https://example.com/project",
  "desc": { "en": "...", "fa": "...", "sv": "..." }
}
```

Categories live in the same file. Keep each project's original license and
attribution, and only link to official, publicly documented sources.

## License

MIT — see [LICENSE](LICENSE). Linked projects keep their own licenses.

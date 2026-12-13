#!/bin/sh
# Regenerates every asset into ../Image0, ../Preview and ../Audio_WAV_48k
cd "$(dirname "$0")"
python3 wallpaper.py ../Image0 && python3 icons.py ../Image0 && python3 screens.py ../Image0 ../Preview && python3 sounds.py ../Audio_WAV_48k && python3 ../validate_theme.py ../Image0

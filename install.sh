#!/bin/sh
# Installs the module into $HOME only and restarts kded6.
set -eu
cd "$(dirname "$0")"

SO=build/bin/kf6/kded/adwaitacolors.so
[ -f "$SO" ] || { echo "Run ./build.sh first" >&2; exit 1; }

install -Dm644 "$SO" "$HOME/.local/lib64/qt6/plugins/kf6/kded/adwaitacolors.so"
install -Dm644 dist/plasma-kded6-adwaita-colors.conf \
    "$HOME/.config/systemd/user/plasma-kded6.service.d/adwaita-colors.conf"

systemctl --user daemon-reload
systemctl --user restart plasma-kded6.service

echo "Installed. Enable with:"
echo "  kwriteconfig6 --file kdeglobals --group KDE --key ColorizeAdwaita --type bool --notify true"

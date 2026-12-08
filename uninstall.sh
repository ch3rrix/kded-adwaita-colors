#!/bin/sh
# Removes the module and everything it wrote into ~/.config/gtk-4.0.
set -eu

rm -f "$HOME/.local/lib64/qt6/plugins/kf6/kded/adwaitacolors.so"
rm -f "$HOME/.config/systemd/user/plasma-kded6.service.d/adwaita-colors.conf"
rmdir "$HOME/.config/systemd/user/plasma-kded6.service.d" 2>/dev/null || true

GTK4="${XDG_CONFIG_HOME:-$HOME/.config}/gtk-4.0"
rm -f "$GTK4/adwaita_colors.css"
[ -f "$GTK4/gtk.css" ] && sed -i "/^[[:space:]]*@import 'adwaita_colors.css';[[:space:]]*\$/d" "$GTK4/gtk.css"

kwriteconfig6 --file kdeglobals --group KDE --key ColorizeAdwaita --delete

systemctl --user daemon-reload
systemctl --user restart plasma-kded6.service
echo "Uninstalled."

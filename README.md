# kded-adwaita-colors

A backport of [kde-gtk-config!146](https://invent.kde.org/plasma/kde-gtk-config/-/merge_requests/146)
("theme libadwaita colours", part of Plasma 6.9) to Plasma 6.8, packaged as a standalone kded6 module.
Everything is installed into `$HOME` only.

The module makes libadwaita applications use the colors of the current Plasma color scheme.
It takes the `*_breeze` colors from `~/.config/gtk-4.0/colors.css`, which kde-gtk-config already writes.

## Building and installing

Building needs only `podman`: the compiler and the `-devel` packages are installed into a container
running the same Fedora release as the host.

```sh
./build.sh
./install.sh
```

`install.sh` does three things:
- copies `adwaitacolors.so` to `~/.local/lib64/qt6/plugins/kf6/kded/`;
- adds the drop-in `~/.config/systemd/user/plasma-kded6.service.d/adwaita-colors.conf`, which sets `QT_PLUGIN_PATH` so that kded6 can find the module;
- restarts `plasma-kded6.service`.

## Enabling and disabling

The key is the same as in Plasma 6.9: `[KDE] ColorizeAdwaita` in `kdeglobals`.
The `--notify` flag is required, otherwise the module is not told about the change.

```sh
kwriteconfig6 --file kdeglobals --group KDE --key ColorizeAdwaita --type bool --notify true
kwriteconfig6 --file kdeglobals --group KDE --key ColorizeAdwaita --type bool --notify false
```

GTK 4 applications that are already running have to be restarted.

When the option is on, the module writes `~/.config/gtk-4.0/adwaita_colors.css` and adds
`@import 'adwaita_colors.css';` to `gtk.css` after `@import 'colors.css';`.
When it is off, the module removes both the file and the import line.

## Flatpak

Applications need access to `~/.config/gtk-4.0`. Many already have it, Flatseal for example.
Others can be given access like this:

```sh
flatpak override --user --filesystem=xdg-config/gtk-4.0:ro
```

## After upgrading to Plasma 6.9

The module notices `/usr/share/themes/Breeze/adwaita_colors.css` from the new kde-gtk-config and stops doing anything.
The file names and the key match Plasma 6.9, so no settings need to be migrated.
After the upgrade the module can be removed with `./uninstall.sh`, but that also resets the ColorizeAdwaita option.
If you still want the colors afterwards, turn the option back on in System Settings → Colors.

## Uninstalling

```sh
./uninstall.sh
```

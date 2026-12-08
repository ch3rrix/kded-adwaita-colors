// Backport of kde-gtk-config!146 for Plasma 6.8
// (https://invent.kde.org/plasma/kde-gtk-config/-/merge_requests/146).
// Thanks to Kylie C, the author of that merge request. The stylesheet
// (css/adwaita_colors.scss) is taken from it.
//
// When [KDE] ColorizeAdwaita=true is set in kdeglobals, installs
// ~/.config/gtk-4.0/adwaita_colors.css and imports it from gtk.css right after
// the colors.css that kde-gtk-config already generates. The CSS maps the
// libadwaita named colors onto the *_breeze colors from colors.css.
// The key and the file names are the same as in Plasma 6.9, so switching to the
// upstream implementation later needs no migration.

#include "adwaitacolors.h"

#include <KConfigGroup>
#include <KPluginFactory>

#include <QDir>
#include <QFile>
#include <QLoggingCategory>
#include <QSaveFile>
#include <QStandardPaths>

K_PLUGIN_CLASS_WITH_JSON(AdwaitaColors, "adwaitacolors.json")

Q_LOGGING_CATEGORY(ADWAITACOLORS, "kded.adwaitacolors", QtInfoMsg)

namespace
{
const auto s_group = QStringLiteral("KDE");
const auto s_key = QStringLiteral("ColorizeAdwaita");
const auto s_cssName = QStringLiteral("adwaita_colors.css");
const auto s_cssResource = QStringLiteral(":/adwaitacolors/adwaita_colors.css");
const QByteArray s_colorsImport = QByteArrayLiteral("@import 'colors.css';");
const QByteArray s_adwaitaImport = QByteArrayLiteral("@import 'adwaita_colors.css';");

QString gtk4ConfigDir()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/gtk-4.0");
}

// Plasma 6.9+ ships this file with kde-gtk-config and handles the option itself.
bool upstreamHandlesIt()
{
    return !QStandardPaths::locate(QStandardPaths::GenericDataLocation, QStringLiteral("themes/Breeze/adwaita_colors.css")).isEmpty();
}

bool writeIfChanged(const QString &path, const QByteArray &contents)
{
    QFile existing(path);
    if (existing.open(QIODevice::ReadOnly) && existing.readAll() == contents) {
        return true;
    }
    existing.close();

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        qCWarning(ADWAITACOLORS) << "Cannot write" << path << file.errorString();
        return false;
    }
    file.write(contents);
    return file.commit();
}

// Adds or removes our @import line in gtk.css, keeping it after colors.css,
// since adwaita_colors.css refers to the colors defined there.
void updateGtkCss(bool enabled)
{
    const QString path = gtk4ConfigDir() + QStringLiteral("/gtk.css");

    QByteArray original;
    QFile file(path);
    if (file.open(QIODevice::ReadOnly)) {
        original = file.readAll();
        file.close();
    } else if (!enabled) {
        return; // nothing to remove
    }

    QList<QByteArray> lines;
    bool hasColorsImport = false;
    for (const QByteArray &line : original.split('\n')) {
        const QByteArray trimmed = line.trimmed();
        if (trimmed == s_adwaitaImport) {
            continue;
        }
        hasColorsImport = hasColorsImport || trimmed == s_colorsImport;
        lines.append(line);
    }
    while (!lines.isEmpty() && lines.constLast().trimmed().isEmpty()) {
        lines.removeLast();
    }

    if (enabled) {
        if (!hasColorsImport) {
            lines.append(s_colorsImport);
        }
        lines.append(s_adwaitaImport);
    }

    QByteArray result = lines.join('\n');
    if (!result.isEmpty()) {
        result.append('\n');
    }

    // Compare ignoring trailing whitespace: kde-gtk-config writes gtk.css without a final newline.
    if (result.trimmed() != original.trimmed()) {
        writeIfChanged(path, result);
    }
}
}

AdwaitaColors::AdwaitaColors(QObject *parent, const QVariantList &)
    : KDEDModule(parent)
    , m_kdeglobals(KSharedConfig::openConfig(QStringLiteral("kdeglobals")))
    , m_watcher(KConfigWatcher::create(m_kdeglobals))
{
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, &AdwaitaColors::onKdeglobalsChanged);
    apply();
}

void AdwaitaColors::onKdeglobalsChanged(const KConfigGroup &group, const QByteArrayList &names)
{
    if (group.name() == s_group && names.contains(s_key.toUtf8())) {
        apply();
    }
}

void AdwaitaColors::apply()
{
    if (upstreamHandlesIt()) {
        qCInfo(ADWAITACOLORS) << "kde-gtk-config already supports ColorizeAdwaita, this module is not needed anymore";
        return;
    }

    const bool enabled = m_kdeglobals->group(s_group).readEntry(s_key, false);
    const QString dir = gtk4ConfigDir();
    const QString cssPath = dir + QLatin1Char('/') + s_cssName;

    if (enabled) {
        QFile resource(s_cssResource);
        if (!resource.open(QIODevice::ReadOnly)) {
            qCWarning(ADWAITACOLORS) << "Missing embedded stylesheet" << s_cssResource;
            return;
        }
        QDir().mkpath(dir);
        if (writeIfChanged(cssPath, resource.readAll())) {
            updateGtkCss(true);
        }
    } else {
        updateGtkCss(false);
        if (QFile::exists(cssPath)) {
            QFile::remove(cssPath);
        }
    }

    qCInfo(ADWAITACOLORS) << "libadwaita colorization" << (enabled ? "enabled" : "disabled");
}

#include "adwaitacolors.moc"

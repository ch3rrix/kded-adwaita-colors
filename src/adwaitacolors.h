#pragma once

#include <KConfigWatcher>
#include <KDEDModule>

class AdwaitaColors : public KDEDModule
{
    Q_OBJECT

public:
    AdwaitaColors(QObject *parent, const QVariantList &args);

private:
    void onKdeglobalsChanged(const KConfigGroup &group, const QByteArrayList &names);
    void apply();

    KSharedConfigPtr m_kdeglobals;
    KConfigWatcher::Ptr m_watcher;
};

/*
   SPDX-FileCopyrightText: 2024-2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "activitiesbasemanager.h"
#include "pimcommonactivities_debug.h"
#include <PlasmaActivities/Consumer>
#include <algorithm>
using namespace PimCommonActivities;
ActivitiesBaseManager::ActivitiesBaseManager(QObject *parent)
    : QObject{parent}
    , mActivitiesConsumer(new KActivities::Consumer(this))
{
    const auto emitActivitiesChanged = [this]() {
        if (mEnabled) {
            Q_EMIT activitiesChanged();
        }
    };
    connect(mActivitiesConsumer, &KActivities::Consumer::currentActivityChanged, this, [emitActivitiesChanged](const QString &activityId) {
        qCDebug(PIMCOMMONACTIVITIES_LOG) << " switch to activity " << activityId;
        emitActivitiesChanged();
    });
    connect(mActivitiesConsumer, &KActivities::Consumer::activityRemoved, this, [emitActivitiesChanged](const QString &activityId) {
        qCDebug(PIMCOMMONACTIVITIES_LOG) << " Activity removed " << activityId;
        emitActivitiesChanged();
    });

    connect(mActivitiesConsumer, &KActivities::Consumer::serviceStatusChanged, this, [emitActivitiesChanged]() {
        emitActivitiesChanged();
    });

    connect(mActivitiesConsumer, &KActivities::Consumer::serviceStatusChanged, this, &ActivitiesBaseManager::activitiesChanged);
    if (mActivitiesConsumer->serviceStatus() != KActivities::Consumer::ServiceStatus::Running) {
        qCWarning(PIMCOMMONACTIVITIES_LOG) << "Plasma activities is not running: " << mActivitiesConsumer->serviceStatus();
    }
}

ActivitiesBaseManager::~ActivitiesBaseManager() = default;

bool ActivitiesBaseManager::isInCurrentActivity(const QStringList &lst) const
{
    if (mActivitiesConsumer->serviceStatus() != KActivities::Consumer::ServiceStatus::Running) {
        return true;
    }
    if (lst.contains(mActivitiesConsumer->currentActivity())) {
        return true;
    }
    const QStringList activities = mActivitiesConsumer->activities();
    // Account doesn't contain valid activities => show it.
    return !std::any_of(activities.cbegin(), activities.cend(), [&lst](const QString &str) {
        return lst.contains(str);
    });
}

QString ActivitiesBaseManager::currentActivity() const
{
    return mActivitiesConsumer->currentActivity();
}

bool ActivitiesBaseManager::enabled() const
{
    return mEnabled;
}

void ActivitiesBaseManager::setEnabled(bool newEnabled)
{
    if (mEnabled != newEnabled) {
        mEnabled = newEnabled;
        Q_EMIT activitiesChanged();
    }
}

QDebug operator<<(QDebug d, const PimCommonActivities::ActivitiesBaseManager::ActivitySettings &t)
{
    d << "enabled: " << t.enabled;
    d << "activities: " << t.activities;
    return d;
}

bool ActivitiesBaseManager::ActivitySettings::contains(const QString &str) const
{
    return activities.contains(str);
}

void ActivitiesBaseManager::ActivitySettings::changeActivities(bool added, const QString &currentActivity)
{
    if (added) {
        if (!activities.contains(currentActivity)) {
            activities.append(currentActivity);
        }
    } else {
        if (activities.contains(currentActivity)) {
            activities.removeAll(currentActivity);
        }
    }
    enabled = true;
}

#include "moc_activitiesbasemanager.cpp"

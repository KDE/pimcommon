/*
  SPDX-FileCopyrightText: 2015-2027 Laurent Montel <montel@kde.org>

  SPDX-License-Identifier: LGPL-2.0-or-later

*/

#include "blacklistakonadisearchemaillist.h"

#include <KEmailAddress>
#include <KLocalizedString>
#include <QEvent>
#include <QPainter>
#include <QSet>
using namespace PimCommon;

BlackListAkonadiSearchEmailList::BlackListAkonadiSearchEmailList(QWidget *parent)
    : QListWidget(parent)
{
    setSelectionMode(QAbstractItemView::ExtendedSelection);
    setSortingEnabled(true);
    setContextMenuPolicy(Qt::CustomContextMenu);
}

BlackListAkonadiSearchEmailList::~BlackListAkonadiSearchEmailList() = default;

void BlackListAkonadiSearchEmailList::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange) {
        generalPaletteChanged();
    }
    QListWidget::changeEvent(event);
}

void BlackListAkonadiSearchEmailList::setEmailBlackList(const QStringList &list)
{
    mEmailBlackList = list;
}

QHash<QString, bool> BlackListAkonadiSearchEmailList::blackListItemChanged() const
{
    QHash<QString, bool> result;
    for (int i = 0; i < count(); ++i) {
        QListWidgetItem *element = item(i);
        auto blackListItem = static_cast<PimCommon::BlackListAkonadiSearchEmailListItem *>(element);
        bool currentStatus = (blackListItem->checkState() == Qt::Checked);
        if (blackListItem->initializeStatus() != currentStatus) {
            result.insert(blackListItem->text(), currentStatus);
        }
    }
    return result;
}

void BlackListAkonadiSearchEmailList::setExcludeDomains(const QStringList &domain)
{
    mExcludeDomains = domain;
}

int BlackListAkonadiSearchEmailList::setEmailFound(const QStringList &list)
{
    mFirstResult = true;
    clear();
    // Sort only once, when all items are added
    setSortingEnabled(false);
    const QSet<QString> emailBlackList(mEmailBlackList.cbegin(), mEmailBlackList.cend());
    QSet<QString> emailsLower;
    QSet<QString> onlyEmails;
    for (const QString &mail : list) {
        bool excludeEmail = false;
        QString email;
        QString name;
        KEmailAddress::extractEmailAddressAndName(mail, email, name);

        const QString mailToLower = mail.toLower();
        const QString emailToLower = email.toLower();
        for (const QString &domain : std::as_const(mExcludeDomains)) {
            // Domain names are case insensitive
            if (email.endsWith(domain, Qt::CaseInsensitive)) {
                excludeEmail = true;
                break;
            }
        }
        if (!excludeEmail) {
            for (const QRegularExpression &excludeEmailRegularExpression : std::as_const(mExcludeEmailsRegularExpressions)) {
                if (email.contains(excludeEmailRegularExpression)) {
                    excludeEmail = true;
                    break;
                }
            }
        }
        if (excludeEmail) {
            continue;
        }
        if (!emailsLower.contains(mailToLower) && !onlyEmails.contains(emailToLower)) {
            auto item = new BlackListAkonadiSearchEmailListItem(this);
            if (emailBlackList.contains(mail)) {
                item->setCheckState(Qt::Checked);
                item->setInitializeStatus(true);
            } else {
                item->setCheckState(Qt::Unchecked);
            }
            item->setText(mail);
            emailsLower << mailToLower;
            onlyEmails << emailToLower;
        }
    }
    setSortingEnabled(true);
    return count();
}

void BlackListAkonadiSearchEmailList::generalPaletteChanged()
{
    const QPalette palette = viewport()->palette();
    QColor color = palette.text().color();
    color.setAlpha(128);
    mTextColor = color;
}

void BlackListAkonadiSearchEmailList::setExcludeEmailsRegularExpressions(const QStringList &newExcludeEmailsRegularExpressions)
{
    mExcludeEmailsRegularExpressions.clear();
    for (const QString &str : newExcludeEmailsRegularExpressions) {
        if (str.isEmpty()) {
            continue;
        }
        const QRegularExpression exp(str);
        if (exp.isValid()) {
            mExcludeEmailsRegularExpressions.append(exp);
        }
    }
}

void BlackListAkonadiSearchEmailList::paintEvent(QPaintEvent *event)
{
    if (mFirstResult && (!model() || model()->rowCount() == 0)) {
        QPainter p(viewport());

        QFont font = p.font();
        font.setItalic(true);
        p.setFont(font);

        if (!mTextColor.isValid()) {
            generalPaletteChanged();
        }
        p.setPen(mTextColor);

        p.drawText(QRect(0, 0, width(), height()), Qt::AlignCenter, i18n("No result found"));
    } else {
        QListWidget::paintEvent(event);
    }
}

BlackListAkonadiSearchEmailListItem::BlackListAkonadiSearchEmailListItem(QListWidget *parent)
    : QListWidgetItem(parent)
    , mInitializeStatus(false)
{
    setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);
}

BlackListAkonadiSearchEmailListItem::~BlackListAkonadiSearchEmailListItem() = default;

bool BlackListAkonadiSearchEmailListItem::initializeStatus() const
{
    return mInitializeStatus;
}

void BlackListAkonadiSearchEmailListItem::setInitializeStatus(bool initializeStatus)
{
    mInitializeStatus = initializeStatus;
}

#include "moc_blacklistakonadisearchemaillist.cpp"

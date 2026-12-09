/*
   SPDX-FileCopyrightText: 2017-2026 Laurent Montel <montel@kde.org>

   SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once
#include <memory>

namespace Akonadi
{
class Session;
}

namespace PimCommon
{
/**
 * @brief The AddresseeLineEditAkonadi class
 * \author Laurent Montel <montel@kde.org>
 */
class AddresseeLineEditAkonadi
{
public:
    explicit AddresseeLineEditAkonadi();
    ~AddresseeLineEditAkonadi();

    [[nodiscard]] Akonadi::Session *akonadiSession() const;

private:
    mutable std::unique_ptr<Akonadi::Session> m_akonadiSession;
};
}

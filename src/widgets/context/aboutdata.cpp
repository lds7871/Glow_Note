/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "aboutdata.hpp"
#include "config-glownote.hpp"
#include <KLocalizedString>
using namespace Qt::Literals::StringLiterals;
AboutData::AboutData()
    : KAboutData(u"glownote"_s,
                 i18n("GlowNote"),
                 QStringLiteral(GLOWNOTE_VERSION),
                 i18n("Your handy, infinite  brainstorming tool!"),
                 KAboutLicense::GPL_V3,
                 i18nc("Copyright text, keep the © symbol and the en dash for "
                       "the year range",
                       "© 2025–%1 GlowNote authors",
                       u"2026"_s))
{
    setProductName("glownote"_ba);
    setOrganizationDomain("kde.org"_ba);
}

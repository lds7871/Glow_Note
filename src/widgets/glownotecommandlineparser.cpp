/*
 * SPDX-FileCopyrightText: 2025-2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "glownotecommandlineparser.hpp"
#include "config-glownote.hpp"
#include <KLocalizedString>
#include <QCommandLineParser>
using namespace Qt::Literals::StringLiterals;
GlowNoteCommandLineParser::GlowNoteCommandLineParser(QCommandLineParser *parser)
{
    initializeCommandLine(parser);
}

void GlowNoteCommandLineParser::initializeCommandLine(QCommandLineParser *parser)
{
    parser->addOption(QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::FullScreen), i18nc("@info:shell", "Fullscreen")));
    parser->addOption(QCommandLineOption(QStringList() << optionParserFromEnum(OptionParser::Debug), i18nc("@info:shell", "Activate Debug Mode")));
    QCommandLineOption selfTestOption(optionParserFromEnum(OptionParser::SelfTest), QStringLiteral("internal, for automated testing"));
    selfTestOption.setFlags(QCommandLineOption::HiddenFromHelp);
    parser->addOption(selfTestOption);
}

QString GlowNoteCommandLineParser::optionParserFromEnum(OptionParser e)
{
    switch (e) {
    case OptionParser::FullScreen:
        return u"fullscreen"_s;
    case OptionParser::Debug:
        return u"debug"_s;
    case OptionParser::SelfTest:
        return u"self-test"_s;
    }
    return {};
}

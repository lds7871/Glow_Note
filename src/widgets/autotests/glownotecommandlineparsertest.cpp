/*
 * SPDX-FileCopyrightText: 2025 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "glownotecommandlineparsertest.hpp"
#include "config-glownote.hpp"
#include "glownotecommandlineparser.hpp"
#include <QTest>
QTEST_GUILESS_MAIN(GlowNoteCommandLineParserTest)
using namespace Qt::Literals::StringLiterals;

GlowNoteCommandLineParserTest::GlowNoteCommandLineParserTest(QObject *parent)
    : QObject{parent}
{
}

void GlowNoteCommandLineParserTest::shouldHaveDefaultValues()
{
    QCOMPARE(GlowNoteCommandLineParser::optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::FullScreen), u"fullscreen"_s);
    QCOMPARE(GlowNoteCommandLineParser::optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::Debug), u"debug"_s);
    QCOMPARE(GlowNoteCommandLineParser::optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::SelfTest), u"self-test"_s);
}

#include "moc_glownotecommandlineparsertest.cpp"

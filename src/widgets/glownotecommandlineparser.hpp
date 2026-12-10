/*
 * SPDX-FileCopyrightText: 2025 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

#include "libglownotewidgets_export.h"
#include <QString>
class QCommandLineParser;
class LIBGLOWNOTEWIDGETS_EXPORT GlowNoteCommandLineParser
{
public:
    enum class OptionParser : uint8_t {
        FullScreen = 0,
        Debug,
        SelfTest,
    };
    explicit GlowNoteCommandLineParser(QCommandLineParser *parser);
    ~GlowNoteCommandLineParser() = default;

    [[nodiscard]] static QString optionParserFromEnum(OptionParser e);

private:
    void initializeCommandLine(QCommandLineParser *parser);
};

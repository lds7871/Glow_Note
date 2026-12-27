// SPDX-FileCopyrightText: 2025 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later


#include <QApplication>
#include <QCommandLineParser>
#include <QStyle>
#include <QStyleFactory>

#include <KIconTheme>
#include <KLocalizedString>
#include <KStyleManager>
#include <QTimer>

#include <memory>

#include "config-glownote.hpp"
#include "context/aboutdata.hpp"
#include "glownotecommandlineparser.hpp"
#include "window/window.hpp"

// signal handler for SIGINT & SIGTERM
#ifdef Q_OS_UNIX
#include <KSignalHandler>
#include <signal.h>
#include <unistd.h>
#endif

using namespace Qt::Literals::StringLiterals;
int main(int argc, char *argv[])
{
    KIconTheme::initTheme();
    QApplication a{argc, argv};
    a.setDesktopFileName(u"glownote"_s);
    a.setWindowIcon(QIcon(u":/glownote/glownote.svg"_s));

    KStyleManager::initStyle();

    // The app ships its own light/dark palettes (UIContext::themePalette())
    // and therefore needs a style that actually honours the application
    // palette. KStyleManager can only enforce a KDE style (Breeze & co.);
    // on Windows those plugins are usually absent, so the platform default
    // style (windows11 / windowsvista) stays active. Those native styles
    // paint most elements with their own code plus the system accent color
    // and ignore the palette: selection highlights vanish (dark mode), menu
    // and item text render white-on-light (light mode), check indicators use
    // the accent color, etc. Fusion ships with Qt on every platform and is
    // fully palette-aware, so fall back to it whenever a native Windows
    // style was resolved. On other platforms (or when a KDE style is
    // available) this is a no-op.
    if (const QStyle *const resolvedStyle = a.style()) {
        if (QString::fromLatin1(resolvedStyle->metaObject()->className()).startsWith(QLatin1StringView("QWindows"))) {
            a.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
        }
    }

    KLocalizedString::setApplicationDomain("glownote"_ba);

#if HAVE_WHATSNEWSNGSUPPORT
    KAboutData aboutData = KAboutData::fromAppStreamForApplication();
    aboutData.setCopyrightStatement(i18nc("Copyright text, keep the © symbol and the en dash for the year range", "© 2025–%1 GlowNote authors", u"2026"_s));
    aboutData.setVersion(GLOWNOTE_VERSION);
    aboutData.setComponentName(u"glownote"_s);
#else
    KAboutData aboutData = AboutData();
#endif
    aboutData.addAuthor(i18nc("@info:credit", "Prayag Jain"), i18n("Maintainer"), u"prayagjain2@gmail.com"_s);
    aboutData.addAuthor(i18nc("@info:credit", "Laurent Montel"), i18n("Developer"), u"montel@kde.org"_s);
    aboutData.addAuthor(i18nc("@info:credit", "Abdelhadi Wael"), i18n("GSoc 2026 developper (Improve text component)"), u"waelhadi380@gmail.com"_s);
    aboutData.addAuthor(i18nc("@info:credit", "Nikolay Kochulin"), i18n("Bug Fixing. Import/Export Files"), u"basiqueevangelist@yandex.ru"_s);

    QCoreApplication::setApplicationVersion(QString::fromUtf8(GLOWNOTE_VERSION));

    QCommandLineParser parser;
    aboutData.setupCommandLine(&parser);
    const GlowNoteCommandLineParser commandLineParser(&parser);

    parser.addPositionalArgument(QStringLiteral("file"), i18nc("@info:shell", "An optional argument 'file' "), QStringLiteral("[file]"));
    parser.setApplicationDescription(i18n("Your handy, infinite brainstorming tool!"));

    parser.process(a);
    aboutData.processCommandLine(&parser);

    KAboutData::setApplicationData(aboutData);

    auto w = std::make_unique<MainWindow>(
#if HAVE_WHATSNEWSNGSUPPORT
        aboutData.releases()
#endif
    );
    if (parser.isSet(commandLineParser.optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::FullScreen))) {
        w->viewFullScreen(true);
    }
    if (parser.isSet(commandLineParser.optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::Debug))) {
        w->activeDebug();
    }

    const QStringList &args = parser.positionalArguments();

    if (!args.isEmpty()) {
        w->loadFile(args.constFirst());
    }

#ifdef Q_OS_UNIX
    /**
     * Set up signal handler for SIGINT and SIGTERM
     */
    KSignalHandler::self()->watchSignal(SIGINT);
    KSignalHandler::self()->watchSignal(SIGTERM);
    QObject::connect(KSignalHandler::self(), &KSignalHandler::signalReceived, &a, [&w](int signal) {
        if (signal == SIGINT || signal == SIGTERM) {
            printf("Shutting down...\n");
            w->close();
        }
    });
#endif

    w->show();

    if (parser.isSet(GlowNoteCommandLineParser::optionParserFromEnum(GlowNoteCommandLineParser::OptionParser::SelfTest))) {
        QTimer::singleShot(std::chrono::milliseconds(250), &a, &QCoreApplication::quit);
    }
    const int ret = a.exec();
    w.reset();
    // KSelectAction & co. delete their menu with deleteLater(): process it now that the event loop is gone
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    return ret;
}

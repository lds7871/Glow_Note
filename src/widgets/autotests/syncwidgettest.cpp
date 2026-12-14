/*
 * SPDX-FileCopyrightText: 2026 The GlowNote Project contributors
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "syncwidgettest.hpp"

#include "dialog/sync/configuresyncwidget.hpp"
#include "dialog/sync/syncconnectionwidget.hpp"
#include "dialog/sync/syncfileswidget.hpp"

#include <QCheckBox>
#include <QLineEdit>
#include <QPushButton>
#include <QStandardPaths>
#include <QTableWidget>
#include <QTest>
#include <QVBoxLayout>

QTEST_MAIN(SyncWidgetTest)

using namespace Qt::StringLiterals;

SyncWidgetTest::SyncWidgetTest(QObject *parent)
    : QObject{parent}
{
    QStandardPaths::setTestModeEnabled(true);
}

void SyncWidgetTest::shouldHaveDefaultValues()
{
    const ConfigureSyncWidget w;

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);

    auto m_connectionWidget = w.findChild<SyncConnectionWidget *>(u"m_connectionWidget"_s);
    QVERIFY(m_connectionWidget);

    auto m_filesWidget = w.findChild<SyncFilesWidget *>(u"m_filesWidget"_s);
    QVERIFY(m_filesWidget);

    // 服务器连接分组：是否启用默认不启用
    auto m_enabled = w.findChild<QCheckBox *>(u"m_enabled"_s);
    QVERIFY(m_enabled);
    QCOMPARE(m_enabled->isChecked(), false);

    // 链接服务器输入框 + 测试链接按钮
    auto m_url = w.findChild<QLineEdit *>(u"m_url"_s);
    QVERIFY(m_url);
    auto m_testButton = w.findChild<QPushButton *>(u"m_testButton"_s);
    QVERIFY(m_testButton);

    // 已同步文件分组：文件表格 + 刷新/下载按钮
    auto m_table = w.findChild<QTableWidget *>(u"m_table"_s);
    QVERIFY(m_table);
    QCOMPARE(m_table->columnCount(), 3);
    QCOMPARE(m_table->rowCount(), 0);
    auto m_refreshButton = w.findChild<QPushButton *>(u"m_refreshButton"_s);
    QVERIFY(m_refreshButton);
    auto m_downloadButton = w.findChild<QPushButton *>(u"m_downloadButton"_s);
    QVERIFY(m_downloadButton);
    QCOMPARE(m_downloadButton->isEnabled(), false);
}

#include "moc_syncwidgettest.cpp"
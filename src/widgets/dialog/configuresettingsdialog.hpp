/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once
#include "config-glownote.hpp"
#include "libglownotewidgets_private_export.h"
#include <KPageDialog>
class ConfigureGeneralWidget;
class ConfigureMiscWidget;
class ConfigureInputWidget;
class ConfigureSyncWidget;

class LIBGLOWNOTEWIDGETS_TESTS_EXPORT ConfigureSettingsDialog : public KPageDialog
{
    Q_OBJECT
public:
    explicit ConfigureSettingsDialog(QWidget *parent = nullptr);
    ~ConfigureSettingsDialog() override;

private:
    LIBGLOWNOTEWIDGETS_NO_EXPORT void readConfig();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void writeConfig();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void slotAccepted();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void load();
    LIBGLOWNOTEWIDGETS_NO_EXPORT void slotRestoreDefaults();
    ConfigureGeneralWidget *const mConfigureGeneralWidget;
    ConfigureInputWidget *const mConfigureInputWidget;
    KPageWidgetItem *mConfigureInputWidgetPage = nullptr;
    KPageWidgetItem *mConfigureGeneralWidgetPage = nullptr;
    ConfigureSyncWidget *const mConfigureSyncWidget;
    KPageWidgetItem *mConfigureSyncWidgetPage = nullptr;
#if WITH_DBUS
    ConfigureMiscWidget *const mConfigureMiscWidget;
    KPageWidgetItem *mConfigureMiscWidgetPage = nullptr;
#endif
};

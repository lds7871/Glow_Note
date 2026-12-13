// SPDX-FileCopyrightText: 2026 Prayag Jain <prayagjain2@gmail.com>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QFrame>

class Canvas;

class Frame : public QFrame
{
    Q_OBJECT
public:
    explicit Frame(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    // The canvas widget behind this HUD frame, used as the compositing base
    // for the translucent background; cached after the first lookup.
    [[nodiscard]] Canvas *canvasWidget() const;
    mutable Canvas *m_canvas{nullptr};
};

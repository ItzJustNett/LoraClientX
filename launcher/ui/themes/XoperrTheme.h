// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Minecraft Launcher
 *  Glassmorphism Theme with Purple/Fuchsia Gradients
 */
#pragma once

#include "FusionTheme.h"

class XoperrTheme : public FusionTheme {
   public:
    virtual ~XoperrTheme() {}

    QString id() override;
    QString name() override;
    QString tooltip() override;
    bool hasStyleSheet() override;
    QString appStyleSheet() override;
    QPalette colorScheme() override;
    double fadeAmount() override;
    QColor fadeColor() override;
};

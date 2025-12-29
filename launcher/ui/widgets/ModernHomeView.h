// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern Home View Widget
 */

#pragma once

#include <QWidget>

namespace Ui {
class ModernHomeView;
}

class ModernHomeView : public QWidget {
    Q_OBJECT

public:
    explicit ModernHomeView(QWidget* parent = nullptr);
    ~ModernHomeView() override;

    void setVersionName(const QString& versionName);
    void setLaunchEnabled(bool enabled);

signals:
    void launchClicked();
    void versionClicked();

private:
    Ui::ModernHomeView* ui;
};

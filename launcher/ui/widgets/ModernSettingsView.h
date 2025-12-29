#pragma once

#include <QWidget>

namespace Ui {
class ModernSettingsView;
}

class ModernSettingsView : public QWidget {
    Q_OBJECT

public:
    explicit ModernSettingsView(QWidget* parent = nullptr);
    ~ModernSettingsView() override;

signals:
    void openGlobalSettings();
    void openAccountSettings();
    void openJavaSettings();
    void openInstanceFolder();

private slots:
    void onOpenGlobalSettings();
    void onOpenAccountSettings();
    void onOpenJavaSettings();
    void onOpenInstanceFolder();

private:
    Ui::ModernSettingsView* ui;
};

// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern Sidebar Widget
 *  Vertical navigation sidebar with glassmorphism design
 */

#pragma once

#include <QWidget>
#include <QPushButton>
#include <QButtonGroup>
#include <QString>

enum class NavigationTab {
    Home,
    Versions,
    News,
    Settings
};

class ModernSidebar : public QWidget {
    Q_OBJECT

public:
    explicit ModernSidebar(QWidget* parent = nullptr);
    ~ModernSidebar() override = default;

    void setActiveTab(NavigationTab tab);
    NavigationTab activeTab() const { return m_activeTab; }

signals:
    void tabChanged(NavigationTab tab);

private:
    void setupUI();
    QPushButton* createNavButton(const QString& iconText, const QString& label, NavigationTab tab);
    void onButtonClicked(NavigationTab tab);

    // UI Elements
    QWidget* m_logoWidget;
    QButtonGroup* m_buttonGroup;
    QPushButton* m_homeButton;
    QPushButton* m_versionsButton;
    QPushButton* m_newsButton;
    QPushButton* m_settingsButton;

    NavigationTab m_activeTab;
    QWidget* m_activeIndicator;
};

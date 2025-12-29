// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern Sidebar Widget
 */

#include "ModernSidebar.h"

#include <QVBoxLayout>
#include <QLabel>

ModernSidebar::ModernSidebar(QWidget* parent)
    : QWidget(parent)
    , m_activeTab(NavigationTab::Home)
{
    setObjectName("sidebarWidget");
    setFixedWidth(96);
    setupUI();
}

void ModernSidebar::setupUI()
{
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 32, 8, 32);
    mainLayout->setSpacing(16);

    // Logo
    m_logoWidget = new QWidget(this);
    m_logoWidget->setFixedSize(64, 64);

    auto* logoLayout = new QVBoxLayout(m_logoWidget);
    logoLayout->setContentsMargins(0, 0, 0, 0);

    auto* logoButton = new QPushButton("X", m_logoWidget);
    logoButton->setObjectName("logoButton");
    logoButton->setFixedSize(48, 48);
    logoButton->setCursor(Qt::PointingHandCursor);

    logoLayout->addWidget(logoButton, 0, Qt::AlignCenter);

    mainLayout->addWidget(m_logoWidget, 0, Qt::AlignHCenter);

    // Spacer
    mainLayout->addSpacing(32);

    // Navigation Buttons
    m_buttonGroup = new QButtonGroup(this);
    m_buttonGroup->setExclusive(true);

    // Using unicode symbols instead of SVG icons
    m_homeButton = createNavButton("⌂", "Home", NavigationTab::Home);
    m_versionsButton = createNavButton("◉", "Versions", NavigationTab::Versions);
    m_newsButton = createNavButton("▣", "News", NavigationTab::News);

    mainLayout->addWidget(m_homeButton);
    mainLayout->addWidget(m_versionsButton);
    mainLayout->addWidget(m_newsButton);

    // Spacer to push settings to bottom
    mainLayout->addStretch();

    // Settings button at bottom
    m_settingsButton = createNavButton("⚙", "Settings", NavigationTab::Settings);
    mainLayout->addWidget(m_settingsButton);

    // Set initial active tab
    setActiveTab(NavigationTab::Home);
}

QPushButton* ModernSidebar::createNavButton(const QString& iconText, const QString& label, NavigationTab tab)
{
    auto* button = new QPushButton(this);
    button->setCheckable(true);
    button->setCursor(Qt::PointingHandCursor);
    button->setMinimumHeight(72);
    button->setMaximumHeight(72);

    auto* layout = new QVBoxLayout(button);
    layout->setContentsMargins(8, 12, 8, 12);
    layout->setSpacing(4);

    // Icon - using unicode symbol instead of SVG
    auto* iconLabel = new QLabel(button);
    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setFixedSize(24, 24);
    iconLabel->setText(iconText);
    iconLabel->setStyleSheet("font-size: 20px; color: #9ca3af;");

    // Label
    auto* textLabel = new QLabel(label, button);
    textLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(iconLabel, 0, Qt::AlignCenter);
    layout->addWidget(textLabel, 0, Qt::AlignCenter);

    // Connect button click
    connect(button, &QPushButton::clicked, this, [this, tab]() {
        onButtonClicked(tab);
    });

    m_buttonGroup->addButton(button);

    return button;
}

void ModernSidebar::onButtonClicked(NavigationTab tab)
{
    if (m_activeTab != tab) {
        setActiveTab(tab);
        emit tabChanged(tab);
    }
}

void ModernSidebar::setActiveTab(NavigationTab tab)
{
    m_activeTab = tab;

    // Update button checked states
    m_homeButton->setChecked(tab == NavigationTab::Home);
    m_versionsButton->setChecked(tab == NavigationTab::Versions);
    m_newsButton->setChecked(tab == NavigationTab::News);
    m_settingsButton->setChecked(tab == NavigationTab::Settings);
}

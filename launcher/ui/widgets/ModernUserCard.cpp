// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern User Card Widget
 */

#include "ModernUserCard.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStyle>

ModernUserCard::ModernUserCard(QWidget* parent)
    : QPushButton(parent)
{
    setObjectName("userCard");
    setCursor(Qt::PointingHandCursor);
    setMinimumSize(220, 64); // Increased minimum size for better visibility
    setupUI();
}

void ModernUserCard::setupUI()
{
    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(24, 8, 16, 8);
    mainLayout->setSpacing(16);

    // Username and type info
    auto* textLayout = new QVBoxLayout();
    textLayout->setSpacing(2);

    m_usernameLabel = new QLabel("SteveCrafter", this);
    m_usernameLabel->setObjectName("username");

    m_accountTypeLabel = new QLabel("MICROSOFT", this);
    m_accountTypeLabel->setObjectName("accountType");

    textLayout->addWidget(m_usernameLabel);
    textLayout->addWidget(m_accountTypeLabel);

    mainLayout->addLayout(textLayout);

    // Avatar with online status
    auto* avatarContainer = new QWidget(this);
    avatarContainer->setFixedSize(40, 40);

    auto* avatarLayout = new QVBoxLayout(avatarContainer);
    avatarLayout->setContentsMargins(0, 0, 0, 0);

    m_avatarLabel = new QLabel(avatarContainer);
    m_avatarLabel->setObjectName("avatar");
    m_avatarLabel->setFixedSize(40, 40);
    m_avatarLabel->setScaledContents(true);

    // Load default avatar
    QPixmap defaultAvatar(":/images/avatar-steve.jpg");
    if (!defaultAvatar.isNull()) {
        m_avatarLabel->setPixmap(defaultAvatar);
    } else {
        m_avatarLabel->setText("S");
        m_avatarLabel->setAlignment(Qt::AlignCenter);
        m_avatarLabel->setProperty("fallback", true);
    }

    avatarLayout->addWidget(m_avatarLabel);

    // Status dot
    m_statusDot = new QWidget(this);
    m_statusDot->setObjectName("statusDot");
    m_statusDot->setFixedSize(12, 12);
    m_statusDot->setProperty("online", true);
    m_statusDot->move(avatarContainer->width() - 8, avatarContainer->height() - 8);

    mainLayout->addWidget(avatarContainer);

    // Chevron down icon - using unicode instead of SVG
    m_chevronIcon = new QLabel(this);
    m_chevronIcon->setFixedSize(16, 16);
    m_chevronIcon->setText("▼");
    m_chevronIcon->setAlignment(Qt::AlignCenter);

    mainLayout->addWidget(m_chevronIcon);
}

void ModernUserCard::setUsername(const QString& username)
{
    m_usernameLabel->setText(username);
}

void ModernUserCard::setAccountType(const QString& accountType)
{
    m_accountTypeLabel->setText(accountType.toUpper());
}

void ModernUserCard::setAvatar(const QPixmap& avatar)
{
    if (!avatar.isNull()) {
        m_avatarLabel->setPixmap(avatar.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void ModernUserCard::setOnlineStatus(bool online)
{
    m_statusDot->setProperty("online", online);
    m_statusDot->style()->unpolish(m_statusDot);
    m_statusDot->style()->polish(m_statusDot);
}

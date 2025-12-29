// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern User Card Widget
 *  Displays active account information in a glassmorphism card
 */

#pragma once

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QString>
#include <QPixmap>

class ModernUserCard : public QPushButton {
    Q_OBJECT

public:
    explicit ModernUserCard(QWidget* parent = nullptr);
    ~ModernUserCard() override = default;

    void setUsername(const QString& username);
    void setAccountType(const QString& accountType);
    void setAvatar(const QPixmap& avatar);
    void setOnlineStatus(bool online);

    // Note: clicked() signal is inherited from QPushButton

private:
    void setupUI();

    QLabel* m_usernameLabel;
    QLabel* m_accountTypeLabel;
    QLabel* m_avatarLabel;
    QWidget* m_statusDot;
    QLabel* m_chevronIcon;
};

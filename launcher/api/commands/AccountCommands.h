// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (C) 2025
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#pragma once

#include <QJsonObject>
#include <QString>

namespace API {

class Controller;

/**
 * @brief Handler for account management commands
 */
class AccountCommands {
public:
    explicit AccountCommands(Controller* controller);

    // Account query commands
    void handleAccountList(const QJsonObject& command);

    // Account management commands
    void handleAccountAddMSA(const QJsonObject& command);
    void handleAccountAddOffline(const QJsonObject& command);
    void handleAccountRemove(const QJsonObject& command);
    void handleAccountSetDefault(const QJsonObject& command);
    void handleAccountRefresh(const QJsonObject& command);

private:
    Controller* m_controller;
};

} // namespace API

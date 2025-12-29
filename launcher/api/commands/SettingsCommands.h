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
#include <QStringList>

namespace API {

class Controller;

/**
 * @brief Handler for settings management commands
 */
class SettingsCommands {
public:
    explicit SettingsCommands(Controller* controller);

    // Settings query commands
    void handleSettingsList(const QJsonObject& command);
    void handleSettingsGet(const QJsonObject& command);

    // Settings modification commands
    void handleSettingsSet(const QJsonObject& command);
    void handleSettingsReset(const QJsonObject& command);

private:
    Controller* m_controller;

    // List of known settings keys
    static const QStringList s_knownSettings;
};

} // namespace API

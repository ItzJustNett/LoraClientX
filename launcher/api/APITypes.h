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
#include "BaseInstance.h"
#include "minecraft/auth/MinecraftAccount.h"
#include "settings/Setting.h"

namespace API {

/**
 * @brief Helper functions to convert Qt/Launcher objects to JSON
 */
class Types {
public:
    /**
     * @brief Convert a BaseInstance to JSON
     * @param instance The instance to convert
     * @param includeDetails If true, includes extended information
     * @return JSON representation of the instance
     */
    static QJsonObject instanceToJson(const InstancePtr& instance, bool includeDetails = false);

    /**
     * @brief Convert a MinecraftAccount to JSON
     * @param account The account to convert
     * @return JSON representation of the account (excluding sensitive data)
     */
    static QJsonObject accountToJson(const MinecraftAccountPtr& account);

    /**
     * @brief Convert a Setting to JSON
     * @param key The setting key
     * @param setting The setting object
     * @return JSON representation with type, default, and current value
     */
    static QJsonObject settingToJson(const QString& key, const std::shared_ptr<Setting>& setting);

    /**
     * @brief Get account state as a string
     * @param state The account state
     * @return String representation of the state
     */
    static QString accountStateToString(AccountState state);
};

} // namespace API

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

#include "APITypes.h"
#include "minecraft/MinecraftInstance.h"

namespace API {

QJsonObject Types::instanceToJson(const InstancePtr& instance, bool includeDetails)
{
    if (!instance) {
        return QJsonObject();
    }

    QJsonObject obj;
    obj["id"] = instance->id();
    obj["name"] = instance->name();
    obj["iconKey"] = instance->iconKey();
    obj["notes"] = instance->notes();
    obj["isRunning"] = instance->isRunning();
    obj["totalPlayTime"] = static_cast<qint64>(instance->totalTimePlayed());
    obj["lastLaunch"] = instance->lastLaunch();

    // Instance type
    obj["instanceType"] = instance->instanceType();

    // Group information
    // Note: group info is stored in InstanceList, not in the instance itself
    // We'll need to set this from the caller

    // Managed pack info
    if (instance->isManagedPack()) {
        QJsonObject managedPack;
        managedPack["type"] = instance->getManagedPackType();
        managedPack["id"] = instance->getManagedPackID();
        managedPack["name"] = instance->getManagedPackName();
        managedPack["versionId"] = instance->getManagedPackVersionID();
        managedPack["versionName"] = instance->getManagedPackVersionName();
        obj["managedPack"] = managedPack;
    }

    // Try to get Minecraft-specific info if available
    auto minecraftInstance = std::dynamic_pointer_cast<MinecraftInstance>(instance);
    if (minecraftInstance) {
        // Note: version info is in the PackProfile, not directly accessible here
        // We can add it later if needed
    }

    if (includeDetails) {
        obj["instanceRoot"] = instance->instanceRoot();
        obj["gameRoot"] = instance->gameRoot();

        // Add settings if requested
        // Note: We'll handle settings separately to avoid circular dependencies
    }

    return obj;
}

QJsonObject Types::accountToJson(const MinecraftAccountPtr& account)
{
    if (!account) {
        return QJsonObject();
    }

    QJsonObject obj;
    obj["id"] = account->internalId();
    obj["profileName"] = account->profileName();
    obj["profileId"] = account->profileId();
    obj["type"] = account->typeString();
    obj["ownsMinecraft"] = account->ownsMinecraft();
    obj["state"] = accountStateToString(account->accountState());

    // Display string for UI
    obj["displayName"] = account->accountDisplayString();

    // Do NOT include sensitive data like access tokens

    return obj;
}

QJsonObject Types::settingToJson(const QString& key, const std::shared_ptr<Setting>& setting)
{
    if (!setting) {
        return QJsonObject();
    }

    QJsonObject obj;
    obj["key"] = key;

    QVariant defaultValue = setting->defValue();
    QVariant currentValue = setting->get();

    // Convert QVariant to appropriate JSON type
    auto variantToJson = [](const QVariant& var) -> QJsonValue {
        switch (var.typeId()) {
            case QMetaType::Bool:
                return var.toBool();
            case QMetaType::Int:
            case QMetaType::LongLong:
                return var.toLongLong();
            case QMetaType::Double:
                return var.toDouble();
            case QMetaType::QString:
                return var.toString();
            case QMetaType::QStringList:
                return QJsonArray::fromStringList(var.toStringList());
            default:
                return var.toString();
        }
    };

    obj["default"] = variantToJson(defaultValue);
    obj["current"] = variantToJson(currentValue);

    // Determine type
    QString typeStr = "unknown";
    switch (defaultValue.typeId()) {
        case QMetaType::Bool:
            typeStr = "bool";
            break;
        case QMetaType::Int:
        case QMetaType::LongLong:
            typeStr = "int";
            break;
        case QMetaType::Double:
            typeStr = "double";
            break;
        case QMetaType::QString:
            typeStr = "string";
            break;
        case QMetaType::QStringList:
            typeStr = "stringlist";
            break;
        default:
            typeStr = "string";
            break;
    }
    obj["type"] = typeStr;

    return obj;
}

QString Types::accountStateToString(AccountState state)
{
    switch (state) {
        case AccountState::Unchecked:
            return "unchecked";
        case AccountState::Offline:
            return "offline";
        case AccountState::Working:
            return "working";
        case AccountState::Online:
            return "online";
        case AccountState::Errored:
            return "errored";
        case AccountState::Expired:
            return "expired";
        case AccountState::Disabled:
            return "disabled";
        case AccountState::Gone:
            return "gone";
        default:
            return "unknown";
    }
}

} // namespace API

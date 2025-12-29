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

#include "SettingsCommands.h"
#include "../APIController.h"
#include "../APIProtocol.h"
#include "../APITypes.h"

#include "Application.h"
#include "InstanceList.h"
#include "settings/SettingsObject.h"
#include "settings/Setting.h"

#include <QJsonObject>
#include <QJsonArray>

namespace API {

// Comprehensive list of known launcher settings
const QStringList SettingsCommands::s_knownSettings = {
    // Java settings
    "JavaPath",
    "MinMemAlloc",
    "MaxMemAlloc",
    "PermGen",
    "JvmArgs",
    "IgnoreJavaCompatibility",
    "IgnoreJavaWizard",

    // Window settings
    "LaunchMaximized",
    "WindowWidth",
    "WindowHeight",
    "WindowX",
    "WindowY",
    "WindowState",
    "WindowGeometry",
    "ConsoleMaxLines",
    "ConsoleOverflowStop",

    // Instance settings
    "InstanceDir",
    "CentralModsDir",
    "IconsDir",

    // UI settings
    "IconTheme",
    "ApplicationTheme",
    "Language",
    "ShowConsole",
    "AutoCloseConsole",
    "ShowConsoleOnError",
    "LogPrePostOutput",

    // Update settings
    "AutoUpdate",
    "UpdateChannel",
    "UseSystemLocale",

    // Minecraft settings
    "ShowGameTime",
    "ShowGlobalGameTime",
    "RecordGameTime",

    // Network settings
    "ProxyType",
    "ProxyAddr",
    "ProxyPort",
    "ProxyUser",
    "ProxyPass",

    // Wrapper commands
    "WrapperCommand",
    "PreLaunchCommand",
    "PostExitCommand",

    // Miscellaneous
    "CloseAfterLaunch",
    "QuitAfterGameStop",
    "EnableFeralGamemode",
    "EnableMangoHud",
    "UseNativeOpenAL",
    "UseNativeGLFW",
    "CustomGLFWPath",
    "CustomOpenALPath"
};

SettingsCommands::SettingsCommands(Controller* controller)
    : m_controller(controller)
{
}

void SettingsCommands::handleSettingsList(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Get scope (global or instance)
    QString scope = params.value("scope").toString("global");
    QString instanceId = params.value("instanceId").toString();

    SettingsObjectPtr settings;

    if (scope == "global") {
        settings = m_controller->application()->settings();
    } else if (scope == "instance" && !instanceId.isEmpty()) {
        auto instances = m_controller->application()->instances();
        if (!instances) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance list not available", "NOT_AVAILABLE", requestId));
            return;
        }

        auto instance = instances->getInstanceById(instanceId);
        if (!instance) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance not found", "INSTANCE_NOT_FOUND", requestId));
            return;
        }

        settings = instance->settings();
    } else {
        m_controller->writeEvent(Protocol::createErrorEvent("Invalid scope or missing instanceId", "INVALID_PARAMETER", requestId));
        return;
    }

    if (!settings) {
        m_controller->writeEvent(Protocol::createErrorEvent("Settings not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Build settings object
    QJsonObject settingsObj;

    for (const QString& key : s_knownSettings) {
        if (settings->contains(key)) {
            auto setting = settings->getSetting(key);
            if (setting) {
                settingsObj[key] = Types::settingToJson(key, setting);
            }
        }
    }

    QJsonObject result;
    result["scope"] = scope;
    result["settings"] = settingsObj;

    if (!instanceId.isEmpty()) {
        result["instanceId"] = instanceId;
    }

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void SettingsCommands::handleSettingsGet(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Get scope (global or instance)
    QString scope = params.value("scope").toString("global");
    QString instanceId = params.value("instanceId").toString();
    QJsonArray keys = params.value("keys").toArray();

    if (keys.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing keys parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    SettingsObjectPtr settings;

    if (scope == "global") {
        settings = m_controller->application()->settings();
    } else if (scope == "instance" && !instanceId.isEmpty()) {
        auto instances = m_controller->application()->instances();
        if (!instances) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance list not available", "NOT_AVAILABLE", requestId));
            return;
        }

        auto instance = instances->getInstanceById(instanceId);
        if (!instance) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance not found", "INSTANCE_NOT_FOUND", requestId));
            return;
        }

        settings = instance->settings();
    } else {
        m_controller->writeEvent(Protocol::createErrorEvent("Invalid scope or missing instanceId", "INVALID_PARAMETER", requestId));
        return;
    }

    if (!settings) {
        m_controller->writeEvent(Protocol::createErrorEvent("Settings not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Get requested settings
    QJsonObject values;

    for (const QJsonValue& keyValue : keys) {
        QString key = keyValue.toString();
        if (settings->contains(key)) {
            QVariant value = settings->get(key);
            values[key] = QJsonValue::fromVariant(value);
        }
    }

    QJsonObject result;
    result["scope"] = scope;
    result["values"] = values;

    if (!instanceId.isEmpty()) {
        result["instanceId"] = instanceId;
    }

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void SettingsCommands::handleSettingsSet(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Get scope (global or instance)
    QString scope = params.value("scope").toString("global");
    QString instanceId = params.value("instanceId").toString();
    QJsonObject values = params.value("values").toObject();

    if (values.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing values parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    SettingsObjectPtr settings;

    if (scope == "global") {
        settings = m_controller->application()->settings();
    } else if (scope == "instance" && !instanceId.isEmpty()) {
        auto instances = m_controller->application()->instances();
        if (!instances) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance list not available", "NOT_AVAILABLE", requestId));
            return;
        }

        auto instance = instances->getInstanceById(instanceId);
        if (!instance) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance not found", "INSTANCE_NOT_FOUND", requestId));
            return;
        }

        settings = instance->settings();
    } else {
        m_controller->writeEvent(Protocol::createErrorEvent("Invalid scope or missing instanceId", "INVALID_PARAMETER", requestId));
        return;
    }

    if (!settings) {
        m_controller->writeEvent(Protocol::createErrorEvent("Settings not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Set values
    int successCount = 0;
    QJsonArray errors;

    for (auto it = values.begin(); it != values.end(); ++it) {
        QString key = it.key();
        QJsonValue jsonValue = it.value();

        // Convert JSON value to QVariant
        QVariant value;
        if (jsonValue.isBool()) {
            value = jsonValue.toBool();
        } else if (jsonValue.isDouble()) {
            value = jsonValue.toInt();  // Prefer int for whole numbers
        } else if (jsonValue.isString()) {
            value = jsonValue.toString();
        } else if (jsonValue.isArray()) {
            QStringList list;
            for (const QJsonValue& item : jsonValue.toArray()) {
                list.append(item.toString());
            }
            value = list;
        } else {
            QJsonObject error;
            error["key"] = key;
            error["error"] = "Unsupported value type";
            errors.append(error);
            continue;
        }

        if (settings->set(key, value)) {
            successCount++;
        } else {
            QJsonObject error;
            error["key"] = key;
            error["error"] = "Failed to set value";
            errors.append(error);
        }
    }

    QJsonObject result;
    result["updated"] = successCount;
    result["scope"] = scope;

    if (!errors.isEmpty()) {
        result["errors"] = errors;
    }

    if (!instanceId.isEmpty()) {
        result["instanceId"] = instanceId;
    }

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void SettingsCommands::handleSettingsReset(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Get scope (global or instance)
    QString scope = params.value("scope").toString("global");
    QString instanceId = params.value("instanceId").toString();
    QJsonArray keys = params.value("keys").toArray();

    if (keys.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing keys parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    SettingsObjectPtr settings;

    if (scope == "global") {
        settings = m_controller->application()->settings();
    } else if (scope == "instance" && !instanceId.isEmpty()) {
        auto instances = m_controller->application()->instances();
        if (!instances) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance list not available", "NOT_AVAILABLE", requestId));
            return;
        }

        auto instance = instances->getInstanceById(instanceId);
        if (!instance) {
            m_controller->writeEvent(Protocol::createErrorEvent("Instance not found", "INSTANCE_NOT_FOUND", requestId));
            return;
        }

        settings = instance->settings();
    } else {
        m_controller->writeEvent(Protocol::createErrorEvent("Invalid scope or missing instanceId", "INVALID_PARAMETER", requestId));
        return;
    }

    if (!settings) {
        m_controller->writeEvent(Protocol::createErrorEvent("Settings not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Reset settings
    int resetCount = 0;

    for (const QJsonValue& keyValue : keys) {
        QString key = keyValue.toString();
        if (settings->contains(key)) {
            settings->reset(key);
            resetCount++;
        }
    }

    QJsonObject result;
    result["reset"] = resetCount;
    result["scope"] = scope;

    if (!instanceId.isEmpty()) {
        result["instanceId"] = instanceId;
    }

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

} // namespace API

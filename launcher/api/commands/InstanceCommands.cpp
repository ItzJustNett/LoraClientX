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

#include "InstanceCommands.h"
#include "../APIController.h"
#include "../APIProtocol.h"
#include "../APITypes.h"

#include "Application.h"
#include "InstanceList.h"
#include "BaseInstance.h"
#include "minecraft/MinecraftInstance.h"
#include "minecraft/VanillaInstanceCreationTask.h"
#include "InstanceImportTask.h"
#include "FileSystem.h"

#include <QFileInfo>

namespace API {

InstanceCommands::InstanceCommands(Controller* controller)
    : m_controller(controller)
{
}

void InstanceCommands::handleInstanceList(const QJsonObject& command)
{
    Q_UNUSED(command);

    QJsonArray instances;
    auto instanceList = m_controller->application()->instances();

    if (instanceList) {
        for (int i = 0; i < instanceList->count(); i++) {
            auto instance = instanceList->at(i);
            QJsonObject instanceJson = Types::instanceToJson(instance, false);

            // Add group information
            QString group = instanceList->getInstanceGroup(instance->id());
            if (!group.isEmpty()) {
                instanceJson["group"] = group;
            }

            instances.append(instanceJson);
        }
    }

    // Also include groups list
    QJsonArray groups;
    if (instanceList) {
        QStringList groupNames = instanceList->getGroups();
        for (const QString& groupName : groupNames) {
            groups.append(groupName);
        }
    }

    QJsonObject response;
    response["type"] = "instanceList";

    QJsonObject data;
    data["instances"] = instances;
    data["groups"] = groups;
    response["data"] = data;

    m_controller->writeEvent(response);
}

void InstanceCommands::handleInstanceGet(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString instanceId = params.value("instanceId").toString();

    if (instanceId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing instanceId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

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

    // Get detailed instance information
    QJsonObject instanceData = Types::instanceToJson(instance, true);

    // Add group
    QString group = instances->getInstanceGroup(instance->id());
    if (!group.isEmpty()) {
        instanceData["group"] = group;
    }

    // Add settings (selected ones)
    auto settings = instance->settings();
    if (settings) {
        QJsonObject settingsObj;
        QStringList importantSettings = {
            "MinMemAlloc", "MaxMemAlloc", "PermGen",
            "JavaPath", "JvmArgs", "IgnoreJavaCompatibility",
            "PreLaunchCommand", "PostExitCommand", "WrapperCommand"
        };

        for (const QString& key : importantSettings) {
            if (settings->contains(key)) {
                QVariant value = settings->get(key);
                settingsObj[key] = QJsonValue::fromVariant(value);
            }
        }
        instanceData["settings"] = settingsObj;
    }

    m_controller->writeEvent(Protocol::createSuccessEvent(instanceData, requestId));
}

void InstanceCommands::handleInstanceCreate(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Required parameters
    QString name = params.value("name").toString();
    QString version = params.value("version").toString();

    if (name.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing 'name' parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    if (version.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing 'version' parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    // Optional parameters
    QString group = params.value("group").toString();
    QString iconKey = params.value("iconKey").toString("default");

    // For simplicity, we'll create a basic Minecraft instance
    // In a full implementation, you'd need to resolve the version through the version list
    // For now, we'll just report that instance creation via API needs more infrastructure

    m_controller->writeEvent(Protocol::createErrorEvent(
        "Instance creation requires version resolution infrastructure - not yet implemented in API",
        "NOT_IMPLEMENTED",
        requestId
    ));

    // TODO: Implement full instance creation
    // 1. Resolve version from version list
    // 2. Create VanillaCreationTask with resolved version
    // 3. Set instance name, group, icon
    // 4. Use InstanceList::wrapInstanceTask() to wrap the task
    // 5. Connect to APIController for progress tracking
    // 6. Start the task
}

void InstanceCommands::handleInstanceUpdate(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString instanceId = params.value("instanceId").toString();

    if (instanceId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing instanceId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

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

    // Get changes object
    QJsonObject changes = params.value("changes").toObject();
    if (changes.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("No changes provided", "MISSING_PARAMETER", requestId));
        return;
    }

    // Apply changes
    bool modified = false;

    if (changes.contains("name")) {
        instance->setName(changes["name"].toString());
        modified = true;
    }

    if (changes.contains("notes")) {
        instance->setNotes(changes["notes"].toString());
        modified = true;
    }

    if (changes.contains("iconKey")) {
        instance->setIconKey(changes["iconKey"].toString());
        modified = true;
    }

    if (changes.contains("group")) {
        instances->setInstanceGroup(instance->id(), changes["group"].toString());
        modified = true;
    }

    if (modified) {
        instance->saveNow();
        instances->saveNow();
    }

    QJsonObject result;
    result["updated"] = modified;
    result["instanceId"] = instance->id();

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void InstanceCommands::handleInstanceDelete(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString instanceId = params.value("instanceId").toString();

    if (instanceId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing instanceId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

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

    // Check if instance is running
    if (instance->isRunning()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Cannot delete running instance", "INSTANCE_RUNNING", requestId));
        return;
    }

    // Check if we should trash or permanently delete
    bool useTrash = params.value("trash").toBool(true);

    bool success = false;
    if (useTrash) {
        success = instances->trashInstance(instanceId);
    } else {
        instances->deleteInstance(instanceId);
        success = true;
    }

    QJsonObject result;
    result["deleted"] = success;
    result["instanceId"] = instanceId;
    result["trashed"] = useTrash;

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void InstanceCommands::handleInstanceExport(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString instanceId = params.value("instanceId").toString();
    QString outputPath = params.value("outputPath").toString();

    if (instanceId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing instanceId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    if (outputPath.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing outputPath parameter", "MISSING_PARAMETER", requestId));
        return;
    }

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

    // Validate output path
    QFileInfo outputInfo(outputPath);
    if (!outputInfo.dir().exists()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Output directory does not exist", "INVALID_PATH", requestId));
        return;
    }

    // Export functionality requires ExportToZipTask which may not be available in API mode
    m_controller->writeEvent(Protocol::createErrorEvent(
        "Instance export not yet implemented in API mode",
        "NOT_IMPLEMENTED",
        requestId
    ));
}

void InstanceCommands::handleInstanceImport(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString source = params.value("source").toString();
    QString name = params.value("name").toString();
    QString group = params.value("group").toString();

    if (source.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing source parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    // Validate source path or URL
    bool isUrl = source.startsWith("http://") || source.startsWith("https://");

    if (!isUrl) {
        QFileInfo sourceInfo(source);
        if (!sourceInfo.exists()) {
            m_controller->writeEvent(Protocol::createErrorEvent("Source file does not exist", "INVALID_PATH", requestId));
            return;
        }
    }

    // Create import task (requires parent widget which we don't have in API mode)
    auto importTask = new InstanceImportTask(QUrl::fromUserInput(source), nullptr);

    if (!name.isEmpty()) {
        importTask->setName(name);
    }

    if (!group.isEmpty()) {
        importTask->setGroup(group);
    }

    // Send acknowledgment
    m_controller->writeEvent(Protocol::createAckEvent(true, requestId));

    // Start async operation
    m_controller->startAsyncOperation(requestId, importTask);
}

} // namespace API

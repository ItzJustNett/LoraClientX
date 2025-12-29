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

#include "APIController.h"
#include "APIProtocol.h"
#include "APITypes.h"
#include "commands/InstanceCommands.h"
#include "commands/AccountCommands.h"
#include "commands/SettingsCommands.h"

#include "Application.h"
#include "BuildConfig.h"
#include "LaunchController.h"
#include "InstanceList.h"
#include "minecraft/auth/AccountList.h"

#include <QJsonArray>
#include <QSysInfo>
#include <QCoreApplication>
#include <stdio.h>

namespace API {

Controller::Controller(Application* app, QObject* parent)
    : QObject(parent)
    , m_app(app)
    , m_stdin(stdin, QIODevice::ReadOnly)
    , m_stdout(stdout, QIODevice::WriteOnly)
    , m_stderr(stderr, QIODevice::WriteOnly)
    , m_stdinNotifier(nullptr)
{
    // Create command handlers
    m_instanceCommands = new InstanceCommands(this);
    m_accountCommands = new AccountCommands(this);
    m_settingsCommands = new SettingsCommands(this);

    // Set up stdin notifier to read commands asynchronously
    m_stdinNotifier = new QSocketNotifier(fileno(stdin), QSocketNotifier::Read, this);
    connect(m_stdinNotifier, &QSocketNotifier::activated, this, &Controller::readStdin);
}

Controller::~Controller()
{
    // Clean up all active operations
    for (auto it = m_activeOperations.begin(); it != m_activeOperations.end(); ++it) {
        if (it.value()) {
            it.value()->deleteLater();
        }
    }
    m_activeOperations.clear();
    m_taskConnections.clear();

    // Delete command handlers
    delete m_instanceCommands;
    delete m_accountCommands;
    delete m_settingsCommands;
}

int Controller::run()
{
    // Send ready event
    writeEvent({{"type", "ready"}});

    // Connect quit signal to quit the application
    connect(this, &Controller::quitRequested, qApp, &QCoreApplication::quit);

    // Start the Qt event loop (this allows async tasks to run)
    return qApp->exec();
}

void Controller::readStdin()
{
    // Read all available lines from stdin
    while (!m_stdin.atEnd()) {
        QString line = m_stdin.readLine();
        if (line.isEmpty()) {
            continue;
        }

        QString parseError;
        QJsonObject command = Protocol::parseCommand(line, &parseError);

        if (command.isEmpty()) {
            writeEvent(Protocol::createErrorEvent(parseError));
            continue;
        }

        processCommand(command);
    }
}

void Controller::writeEvent(const QJsonObject& event)
{
    QString serialized = Protocol::serializeEvent(event);
    m_stdout << serialized;
    m_stdout.flush();
}

void Controller::startAsyncOperation(const QString& requestId, Task* task)
{
    if (!task) {
        return;
    }

    // Clean up old operation with same requestId if it exists
    if (m_activeOperations.contains(requestId)) {
        cleanupAsyncOperation(requestId);
    }

    m_activeOperations[requestId] = task;
    QList<QMetaObject::Connection> connections;

    // Connect progress signal
    connections << connect(task, &Task::progress, this, [this, requestId](qint64 current, qint64 total) {
        int percent = (total > 0) ? static_cast<int>((current * 100) / total) : -1;
        writeEvent(Protocol::createProgressEvent("progress", percent, requestId));
    });

    // Connect status signal
    connections << connect(task, &Task::status, this, [this, requestId](QString statusMsg) {
        writeEvent(Protocol::createProgressEvent(statusMsg, -1, requestId));
    });

    // Connect succeeded signal
    connections << connect(task, &Task::succeeded, this, [this, requestId]() {
        writeEvent(Protocol::createSuccessEvent(QJsonObject(), requestId));
        cleanupAsyncOperation(requestId);
    });

    // Connect failed signal
    connections << connect(task, &Task::failed, this, [this, requestId](QString reason) {
        writeEvent(Protocol::createErrorEvent(reason, "TASK_FAILED", requestId));
        cleanupAsyncOperation(requestId);
    });

    m_taskConnections[requestId] = connections;

    // Start the task
    task->start();
}

void Controller::cleanupAsyncOperation(const QString& requestId)
{
    // Disconnect all signals
    if (m_taskConnections.contains(requestId)) {
        for (const auto& conn : m_taskConnections[requestId]) {
            disconnect(conn);
        }
        m_taskConnections.remove(requestId);
    }

    // Delete the task
    if (m_activeOperations.contains(requestId)) {
        Task* task = m_activeOperations[requestId];
        if (task) {
            task->deleteLater();
        }
        m_activeOperations.remove(requestId);
    }
}

void Controller::processCommand(const QJsonObject& command)
{
    QString cmd = Protocol::getCommandName(command);

    if (cmd.isEmpty()) {
        writeEvent(Protocol::createErrorEvent("Missing 'cmd' field"));
        return;
    }

    // Route to appropriate handler
    // System commands
    if (cmd == "ping") {
        handlePing(command);
    } else if (cmd == "appInfo") {
        handleAppInfo(command);
    } else if (cmd == "quit") {
        handleQuit(command);
    }
    // Instance commands
    else if (cmd == "instanceList" || cmd == "versionList") {  // versionList for backward compatibility
        m_instanceCommands->handleInstanceList(command);
    } else if (cmd == "instanceGet") {
        m_instanceCommands->handleInstanceGet(command);
    } else if (cmd == "instanceCreate") {
        m_instanceCommands->handleInstanceCreate(command);
    } else if (cmd == "instanceUpdate") {
        m_instanceCommands->handleInstanceUpdate(command);
    } else if (cmd == "instanceDelete") {
        m_instanceCommands->handleInstanceDelete(command);
    } else if (cmd == "instanceExport") {
        m_instanceCommands->handleInstanceExport(command);
    } else if (cmd == "instanceImport") {
        m_instanceCommands->handleInstanceImport(command);
    } else if (cmd == "launch") {
        handleLaunch(command);
    }
    // Account commands
    else if (cmd == "accountList") {
        m_accountCommands->handleAccountList(command);
    } else if (cmd == "accountAddMSA") {
        m_accountCommands->handleAccountAddMSA(command);
    } else if (cmd == "accountAddOffline") {
        m_accountCommands->handleAccountAddOffline(command);
    } else if (cmd == "accountRemove") {
        m_accountCommands->handleAccountRemove(command);
    } else if (cmd == "accountSetDefault") {
        m_accountCommands->handleAccountSetDefault(command);
    } else if (cmd == "accountRefresh") {
        m_accountCommands->handleAccountRefresh(command);
    }
    // Settings commands
    else if (cmd == "settingsList") {
        m_settingsCommands->handleSettingsList(command);
    } else if (cmd == "settingsGet") {
        m_settingsCommands->handleSettingsGet(command);
    } else if (cmd == "settingsSet") {
        m_settingsCommands->handleSettingsSet(command);
    } else if (cmd == "settingsReset") {
        m_settingsCommands->handleSettingsReset(command);
    }
    // Unknown command
    else {
        writeEvent(Protocol::createErrorEvent(QString("Unknown command: %1").arg(cmd), "UNKNOWN_COMMAND"));
    }
}

// Command handlers

void Controller::handlePing(const QJsonObject& command)
{
    Q_UNUSED(command);
    writeEvent({{"type", "pong"}});
}

void Controller::handleAppInfo(const QJsonObject& command)
{
    Q_UNUSED(command);

    QJsonObject info;
    info["type"] = "appInfo";
    info["appName"] = QStringLiteral("PrismLauncher");
    info["version"] = BuildConfig.printableVersionString();
    info["qtVersion"] = QString::fromUtf8(qVersion());
    info["os"] = QSysInfo::prettyProductName();
    info["kernel"] = QSysInfo::kernelType() + QStringLiteral(" ") + QSysInfo::kernelVersion();

    // Add data path
    info["dataPath"] = m_app->dataRoot();

    // Add capabilities
    QJsonArray capabilities;
    if (m_app->capabilities() & Application::SupportsMSA) {
        capabilities.append("MSA");
    }
    if (m_app->capabilities() & Application::SupportsFlame) {
        capabilities.append("Flame");
    }
    if (m_app->capabilities() & Application::SupportsGameMode) {
        capabilities.append("GameMode");
    }
    if (m_app->capabilities() & Application::SupportsMangoHud) {
        capabilities.append("MangoHud");
    }
    info["capabilities"] = capabilities;

    writeEvent(info);
}

void Controller::handleVersionList(const QJsonObject& command)
{
    Q_UNUSED(command);

    QJsonArray instances;
    auto instanceList = m_app->instances();

    if (instanceList) {
        for (int i = 0; i < instanceList->count(); i++) {
            auto instance = instanceList->at(i);
            QJsonObject instanceJson = Types::instanceToJson(instance, false);

            // Add group information (stored in InstanceList, not in the instance)
            QString group = instanceList->getInstanceGroup(instance->id());
            if (!group.isEmpty()) {
                instanceJson["group"] = group;
            }

            instances.append(instanceJson);
        }
    }

    QJsonObject response;
    response["type"] = "versionList";
    response["instances"] = instances;

    writeEvent(response);
}

void Controller::handleLaunch(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString instanceId = params.value("instanceId").toString();

    // Find the instance
    auto instances = m_app->instances();
    InstancePtr instance = nullptr;

    if (instanceId.isEmpty() && instances && instances->count() > 0) {
        // No ID specified, use first instance
        instance = instances->at(0);
    } else if (!instanceId.isEmpty() && instances) {
        // Find instance by ID
        instance = instances->getInstanceById(instanceId);
    }

    if (!instance) {
        writeEvent(Protocol::createErrorEvent("Instance not found", "INSTANCE_NOT_FOUND", requestId));
        return;
    }

    // Create launch controller
    LaunchController* launcher = new LaunchController();
    launcher->setInstance(instance);

    // Set online/offline mode
    bool online = params.value("online").toBool(true);
    launcher->setOnline(online);

    // Set demo mode
    bool demo = params.value("demo").toBool(false);
    launcher->setDemo(demo);

    // Handle account selection (if provided)
    QString accountId = params.value("accountId").toString();
    if (!accountId.isEmpty()) {
        auto accounts = m_app->accounts();
        if (accounts) {
            for (int i = 0; i < accounts->count(); i++) {
                auto account = accounts->at(i);
                if (account->internalId() == accountId) {
                    launcher->setAccountToUse(account);
                    break;
                }
            }
        }
    }

    // Send initial acknowledgment
    if (!requestId.isEmpty()) {
        writeEvent(Protocol::createAckEvent(true, requestId));
        startAsyncOperation(requestId, launcher);
    } else {
        // No requestId, just start it
        startAsyncOperation("launch", launcher);
    }
}

void Controller::handleQuit(const QJsonObject& command)
{
    Q_UNUSED(command);
    writeEvent({{"type", "bye"}});
    emit quitRequested();
}

} // namespace API

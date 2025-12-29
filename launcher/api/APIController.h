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

#include <QMap>
#include <QMetaObject>
#include <QObject>
#include <QTextStream>
#include <QSocketNotifier>
#include "tasks/Task.h"

class Application;

namespace API {

class InstanceCommands;
class AccountCommands;
class SettingsCommands;

/**
 * @brief Main API controller that manages stdin/stdout communication and command routing
 */
class Controller : public QObject {
    Q_OBJECT

public:
    explicit Controller(Application* app, QObject* parent = nullptr);
    ~Controller();

    /**
     * @brief Run the API event loop
     * Reads commands from stdin and processes them until EOF or quit command
     * @return Exit code
     */
    int run();

    /**
     * @brief Write an event to stdout
     * @param event The JSON event object to write
     */
    void writeEvent(const QJsonObject& event);

    /**
     * @brief Start tracking an async operation
     * Connects Task signals to API events
     * @param requestId The request ID for this operation
     * @param task The task to track
     */
    void startAsyncOperation(const QString& requestId, Task* task);

    /**
     * @brief Get the Application instance
     * @return Pointer to the Application
     */
    Application* application() const { return m_app; }

signals:
    /**
     * @brief Emitted when quit command is received
     */
    void quitRequested();

private slots:
    /**
     * @brief Process a single command
     * @param command The parsed command object
     */
    void processCommand(const QJsonObject& command);

    /**
     * @brief Clean up a completed async operation
     * @param requestId The request ID to clean up
     */
    void cleanupAsyncOperation(const QString& requestId);

    /**
     * @brief Read and process commands from stdin
     */
    void readStdin();

private:
    Application* m_app;
    QTextStream m_stdin;
    QTextStream m_stdout;
    QTextStream m_stderr;
    QSocketNotifier* m_stdinNotifier;

    // Track active async operations
    QMap<QString, Task*> m_activeOperations;
    QMap<QString, QList<QMetaObject::Connection>> m_taskConnections;

    // Command handlers
    InstanceCommands* m_instanceCommands;
    AccountCommands* m_accountCommands;
    SettingsCommands* m_settingsCommands;

    // System command handlers
    void handlePing(const QJsonObject& command);
    void handleAppInfo(const QJsonObject& command);
    void handleVersionList(const QJsonObject& command);
    void handleLaunch(const QJsonObject& command);
    void handleQuit(const QJsonObject& command);
};

} // namespace API

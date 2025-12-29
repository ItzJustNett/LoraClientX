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

#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QTextStream>

namespace API {

/**
 * @brief Handles JSON protocol parsing and serialization for the launcher API
 *
 * This class manages line-delimited JSON communication over stdin/stdout.
 * Each line contains a single JSON object representing either a command or an event.
 */
class Protocol {
public:
    /**
     * @brief Parse a JSON command from a string
     * @param line The input line to parse
     * @param errorOut Optional pointer to receive error message
     * @return Parsed JSON object, or empty object if parsing failed
     */
    static QJsonObject parseCommand(const QString& line, QString* errorOut = nullptr);

    /**
     * @brief Serialize a JSON event to a string
     * @param event The event object to serialize
     * @return Compact JSON string with newline
     */
    static QString serializeEvent(const QJsonObject& event);

    /**
     * @brief Create an error event object
     * @param message Error message
     * @param code Optional error code
     * @param requestId Optional request ID for async operations
     * @return JSON error event
     */
    static QJsonObject createErrorEvent(const QString& message,
                                       const QString& code = QString(),
                                       const QString& requestId = QString());

    /**
     * @brief Create a success event object
     * @param data Optional data payload
     * @param requestId Optional request ID for async operations
     * @return JSON success event
     */
    static QJsonObject createSuccessEvent(const QJsonObject& data = QJsonObject(),
                                          const QString& requestId = QString());

    /**
     * @brief Create a progress event object
     * @param stage Current operation stage
     * @param percent Progress percentage (0-100, or -1 for indeterminate)
     * @param requestId Request ID for the async operation
     * @return JSON progress event
     */
    static QJsonObject createProgressEvent(const QString& stage,
                                           int percent,
                                           const QString& requestId);

    /**
     * @brief Create an acknowledgment event object
     * @param accepted Whether the command was accepted
     * @param requestId Request ID being acknowledged
     * @return JSON ack event
     */
    static QJsonObject createAckEvent(bool accepted, const QString& requestId);

    /**
     * @brief Extract command name from a parsed command object
     * @param command The parsed command object
     * @return Command name, or empty string if not found
     */
    static QString getCommandName(const QJsonObject& command);

    /**
     * @brief Extract request ID from a parsed command object
     * @param command The parsed command object
     * @return Request ID, or empty string if not found
     */
    static QString getRequestId(const QJsonObject& command);

    /**
     * @brief Extract parameters from a parsed command object
     * @param command The parsed command object
     * @return Parameters object, or empty object if not found
     */
    static QJsonObject getParams(const QJsonObject& command);
};

} // namespace API

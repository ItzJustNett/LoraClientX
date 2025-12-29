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

#include "APIProtocol.h"

#include <QJsonParseError>

namespace API {

QJsonObject Protocol::parseCommand(const QString& line, QString* errorOut)
{
    if (line.isEmpty()) {
        if (errorOut) {
            *errorOut = "Empty command line";
        }
        return QJsonObject();
    }

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(line.toUtf8(), &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        if (errorOut) {
            *errorOut = QString("Invalid JSON: %1").arg(parseError.errorString());
        }
        return QJsonObject();
    }

    if (!doc.isObject()) {
        if (errorOut) {
            *errorOut = "JSON must be an object";
        }
        return QJsonObject();
    }

    return doc.object();
}

QString Protocol::serializeEvent(const QJsonObject& event)
{
    QJsonDocument doc(event);
    return QString::fromUtf8(doc.toJson(QJsonDocument::Compact)) + '\n';
}

QJsonObject Protocol::createErrorEvent(const QString& message, const QString& code, const QString& requestId)
{
    QJsonObject event;
    event["type"] = "error";
    event["message"] = message;

    // For backward compatibility, also include "msg" field
    event["msg"] = message;

    if (!code.isEmpty()) {
        event["code"] = code;
    }

    if (!requestId.isEmpty()) {
        event["requestId"] = requestId;
    }

    return event;
}

QJsonObject Protocol::createSuccessEvent(const QJsonObject& data, const QString& requestId)
{
    QJsonObject event;
    event["type"] = "success";

    if (!data.isEmpty()) {
        event["data"] = data;
    }

    if (!requestId.isEmpty()) {
        event["requestId"] = requestId;
    }

    return event;
}

QJsonObject Protocol::createProgressEvent(const QString& stage, int percent, const QString& requestId)
{
    QJsonObject event;
    event["type"] = "progress";
    event["stage"] = stage;
    event["percent"] = percent;

    if (!requestId.isEmpty()) {
        event["requestId"] = requestId;
    }

    return event;
}

QJsonObject Protocol::createAckEvent(bool accepted, const QString& requestId)
{
    QJsonObject event;
    event["type"] = "ack";
    event["accepted"] = accepted;

    if (!requestId.isEmpty()) {
        event["requestId"] = requestId;
    }

    return event;
}

QString Protocol::getCommandName(const QJsonObject& command)
{
    return command.value("cmd").toString();
}

QString Protocol::getRequestId(const QJsonObject& command)
{
    return command.value("requestId").toString();
}

QJsonObject Protocol::getParams(const QJsonObject& command)
{
    QJsonValue paramsValue = command.value("params");
    if (paramsValue.isObject()) {
        return paramsValue.toObject();
    }
    return QJsonObject();
}

} // namespace API

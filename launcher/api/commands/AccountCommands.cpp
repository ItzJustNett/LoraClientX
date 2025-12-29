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

#include "AccountCommands.h"
#include "../APIController.h"
#include "../APIProtocol.h"
#include "../APITypes.h"

#include "Application.h"
#include "minecraft/auth/AccountList.h"
#include "minecraft/auth/MinecraftAccount.h"
#include "minecraft/auth/AuthFlow.h"

#include <QJsonArray>

namespace API {

AccountCommands::AccountCommands(Controller* controller)
    : m_controller(controller)
{
}

void AccountCommands::handleAccountList(const QJsonObject& command)
{
    Q_UNUSED(command);

    QJsonArray accounts;
    auto accountList = m_controller->application()->accounts();

    if (accountList) {
        for (int i = 0; i < accountList->count(); i++) {
            auto account = accountList->at(i);
            QJsonObject accountJson = Types::accountToJson(account);

            // Mark default account
            auto defaultAccount = accountList->defaultAccount();
            if (defaultAccount && account->internalId() == defaultAccount->internalId()) {
                accountJson["isDefault"] = true;
            } else {
                accountJson["isDefault"] = false;
            }

            accounts.append(accountJson);
        }
    }

    QJsonObject response;
    response["type"] = "accountList";

    QJsonObject data;
    data["accounts"] = accounts;

    if (accountList && accountList->defaultAccount()) {
        data["defaultAccountId"] = accountList->defaultAccount()->internalId();
    }

    response["data"] = data;

    m_controller->writeEvent(response);
}

void AccountCommands::handleAccountAddMSA(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);

    // Create blank MSA account
    auto account = MinecraftAccount::createBlankMSA();
    if (!account) {
        m_controller->writeEvent(Protocol::createErrorEvent("Failed to create MSA account", "CREATION_FAILED", requestId));
        return;
    }

    // Get device code preference (default to browser)
    bool useDeviceCode = params.value("useDeviceCode").toBool(false);

    // Start login flow
    auto authFlow = account->login(useDeviceCode);
    if (!authFlow) {
        m_controller->writeEvent(Protocol::createErrorEvent("Failed to start auth flow", "AUTH_FAILED", requestId));
        return;
    }

    // Send acknowledgment
    m_controller->writeEvent(Protocol::createAckEvent(true, requestId));

    // Connect to auth flow signals to emit authRequired event
    QObject::connect(authFlow.get(), &AuthFlow::authorizeWithBrowserWithExtra,
                     m_controller, [this, requestId, account](QString url, QString code, int expiresIn) {
        QJsonObject authData;
        authData["method"] = "browser";
        authData["url"] = url;
        authData["code"] = code;
        authData["expiresIn"] = expiresIn;

        QJsonObject event;
        event["type"] = "authRequired";
        event["requestId"] = requestId;
        event["data"] = authData;

        m_controller->writeEvent(event);
    });

    // On success, add account to the list
    QObject::connect(authFlow.get(), &AuthFlow::succeeded, m_controller, [this, requestId, account]() {
        auto accountList = m_controller->application()->accounts();
        if (accountList) {
            accountList->addAccount(account);
            accountList->saveList();

            QJsonObject result;
            result["accountId"] = account->internalId();
            result["profileName"] = account->profileName();

            m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
        } else {
            m_controller->writeEvent(Protocol::createErrorEvent("Account list not available", "NOT_AVAILABLE", requestId));
        }
    });

    // On failure, report error
    QObject::connect(authFlow.get(), &AuthFlow::failed, m_controller, [this, requestId](QString reason) {
        m_controller->writeEvent(Protocol::createErrorEvent(reason, "AUTH_FAILED", requestId));
    });

    // Start the auth flow
    authFlow->start();
}

void AccountCommands::handleAccountAddOffline(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString username = params.value("username").toString();

    if (username.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing username parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    // Create offline account
    auto account = MinecraftAccount::createOffline(username);
    if (!account) {
        m_controller->writeEvent(Protocol::createErrorEvent("Failed to create offline account", "CREATION_FAILED", requestId));
        return;
    }

    // Add to account list
    auto accountList = m_controller->application()->accounts();
    if (!accountList) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account list not available", "NOT_AVAILABLE", requestId));
        return;
    }

    accountList->addAccount(account);
    accountList->saveList();

    QJsonObject result;
    result["accountId"] = account->internalId();
    result["profileName"] = account->profileName();

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void AccountCommands::handleAccountRemove(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString accountId = params.value("accountId").toString();

    if (accountId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing accountId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    auto accountList = m_controller->application()->accounts();
    if (!accountList) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account list not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Find account by ID
    int accountIndex = -1;
    for (int i = 0; i < accountList->count(); i++) {
        auto account = accountList->at(i);
        if (account->internalId() == accountId) {
            accountIndex = i;
            break;
        }
    }

    if (accountIndex == -1) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account not found", "ACCOUNT_NOT_FOUND", requestId));
        return;
    }

    // Remove account
    accountList->removeAccount(accountList->index(accountIndex));
    accountList->saveList();

    QJsonObject result;
    result["removed"] = true;
    result["accountId"] = accountId;

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void AccountCommands::handleAccountSetDefault(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString accountId = params.value("accountId").toString();

    if (accountId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing accountId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    auto accountList = m_controller->application()->accounts();
    if (!accountList) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account list not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Find account by ID
    MinecraftAccountPtr targetAccount = nullptr;
    for (int i = 0; i < accountList->count(); i++) {
        auto account = accountList->at(i);
        if (account->internalId() == accountId) {
            targetAccount = account;
            break;
        }
    }

    if (!targetAccount) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account not found", "ACCOUNT_NOT_FOUND", requestId));
        return;
    }

    // Set as default
    accountList->setDefaultAccount(targetAccount);
    accountList->saveList();

    QJsonObject result;
    result["defaultAccountId"] = accountId;

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

void AccountCommands::handleAccountRefresh(const QJsonObject& command)
{
    QJsonObject params = Protocol::getParams(command);
    QString requestId = Protocol::getRequestId(command);
    QString accountId = params.value("accountId").toString();

    if (accountId.isEmpty()) {
        m_controller->writeEvent(Protocol::createErrorEvent("Missing accountId parameter", "MISSING_PARAMETER", requestId));
        return;
    }

    auto accountList = m_controller->application()->accounts();
    if (!accountList) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account list not available", "NOT_AVAILABLE", requestId));
        return;
    }

    // Find account by ID
    MinecraftAccountPtr targetAccount = nullptr;
    for (int i = 0; i < accountList->count(); i++) {
        auto account = accountList->at(i);
        if (account->internalId() == accountId) {
            targetAccount = account;
            break;
        }
    }

    if (!targetAccount) {
        m_controller->writeEvent(Protocol::createErrorEvent("Account not found", "ACCOUNT_NOT_FOUND", requestId));
        return;
    }

    // Request refresh (queues it in the account list)
    accountList->requestRefresh(accountId);

    // Send acknowledgment
    m_controller->writeEvent(Protocol::createAckEvent(true, requestId));

    // The refresh happens asynchronously in the AccountList
    // We'll send success immediately since it's queued
    QJsonObject result;
    result["refreshQueued"] = true;
    result["accountId"] = accountId;

    m_controller->writeEvent(Protocol::createSuccessEvent(result, requestId));
}

} // namespace API

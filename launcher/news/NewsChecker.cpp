// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (C) 2022 Sefa Eyeoglu <contact@scrumplex.net>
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
 *
 * This file incorporates work covered by the following copyright and
 * permission notice:
 *
 *      Copyright 2013-2021 MultiMC Contributors
 *
 *      Licensed under the Apache License, Version 2.0 (the "License");
 *      you may not use this file except in compliance with the License.
 *      You may obtain a copy of the License at
 *
 *          http://www.apache.org/licenses/LICENSE-2.0
 *
 *      Unless required by applicable law or agreed to in writing, software
 *      distributed under the License is distributed on an "AS IS" BASIS,
 *      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *      See the License for the specific language governing permissions and
 *      limitations under the License.
 */

#include "NewsChecker.h"

#include <QByteArray>
#include <QDomDocument>
#include <QRegularExpression>

#include <QDebug>

NewsChecker::NewsChecker(shared_qobject_ptr<QNetworkAccessManager> network, const QString& feedUrl)
{
    m_network = network;
    m_feedUrl = feedUrl;
}

void NewsChecker::reloadNews()
{
    // Start a netjob to download the RSS feed and call rssDownloadFinished() when it's done.
    if (isLoadingNews()) {
        qDebug() << "Ignored request to reload news. Currently reloading already.";
        return;
    }

    qDebug() << "Reloading news.";

    NetJob::Ptr job{ new NetJob("News RSS Feed", m_network) };
    job->addNetAction(Net::Download::makeByteArray(m_feedUrl, newsData));
    job->setAskRetry(false);
    connect(job.get(), &NetJob::succeeded, this, &NewsChecker::rssDownloadFinished);
    connect(job.get(), &NetJob::failed, this, &NewsChecker::rssDownloadFailed);
    m_newsNetJob.reset(job);
    job->start();
}

void NewsChecker::rssDownloadFinished()
{
    // Parse the HTML file and process the news entries.
    qDebug() << "Finished loading news feed.";

    m_newsNetJob.reset();
    QString htmlContent = QString::fromUtf8(*newsData);
    newsData->clear();

    // Try XML/RSS first (for backward compatibility)
    QDomDocument doc;
    if (doc.setContent(htmlContent, false)) {
        QDomNodeList items = doc.elementsByTagName("entry");
        if (items.length() > 0) {
            // Parse as XML/RSS
            m_newsEntries.clear();
            for (int i = 0; i < items.length(); i++) {
                QDomElement element = items.at(i).toElement();
                NewsEntryPtr entry;
                entry.reset(new NewsEntry());
                QString errorMsg = "An unknown error occurred.";
                if (NewsEntry::fromXmlElement(element, entry.get(), &errorMsg)) {
                    qDebug() << "Loaded news entry" << entry->title;
                    m_newsEntries.append(entry);
                } else {
                    qWarning() << "Failed to load news entry at index" << i << ":" << errorMsg;
                }
            }
            succeed();
            return;
        }
    }

    // Parse as HTML
    m_newsEntries.clear();

    // Look for news items with class="news-item"
    QRegularExpression newsItemRegex(
        R"(<div\s+class="news-item"[^>]*>\s*<h2[^>]*>(.*?)</h2>\s*<div\s+class="news-date"[^>]*>(.*?)</div>\s*<div\s+class="news-content"[^>]*>(.*?)</div>\s*</div>)",
        QRegularExpression::DotMatchesEverythingOption
    );

    QRegularExpressionMatchIterator i = newsItemRegex.globalMatch(htmlContent);
    while (i.hasNext()) {
        QRegularExpressionMatch match = i.next();
        QString title = match.captured(1).trimmed();
        QString date = match.captured(2).trimmed();
        QString content = match.captured(3).trimmed();

        // Remove HTML tags from title
        title.remove(QRegularExpression("<[^>]*>"));

        NewsEntryPtr entry;
        entry.reset(new NewsEntry());
        entry->title = title;
        entry->content = content;
        entry->link = "https://xoperr.neocities.org";

        qDebug() << "Loaded news entry" << entry->title;
        m_newsEntries.append(entry);
    }

    if (m_newsEntries.isEmpty()) {
        fail(tr("No news entries found in feed"));
        return;
    }

    succeed();
}

void NewsChecker::rssDownloadFailed(QString reason)
{
    // Set an error message and fail.
    fail(tr("Failed to load news RSS feed:\n%1").arg(reason));
}

QList<NewsEntryPtr> NewsChecker::getNewsEntries() const
{
    return m_newsEntries;
}

bool NewsChecker::isLoadingNews() const
{
    return m_newsNetJob.get() != nullptr;
}

QString NewsChecker::getLastLoadErrorMsg() const
{
    return m_lastLoadError;
}

void NewsChecker::succeed()
{
    m_lastLoadError = "";
    qDebug() << "News loading succeeded.";
    m_newsNetJob.reset();
    emit newsLoaded();
}

void NewsChecker::fail(const QString& errorMsg)
{
    m_lastLoadError = errorMsg;
    qDebug() << "Failed to load news:" << errorMsg;
    m_newsNetJob.reset();
    emit newsLoadingFailed(errorMsg);
}

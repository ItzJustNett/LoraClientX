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

#include "Application.h"
#include <QCoreApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>
#include <QSysInfo>
#include <QVersionNumber>
#include "BuildConfig.h"
#include "InstanceList.h"
#include "LaunchController.h"
#include "BaseInstance.h"
#include "tasks/Task.h"
#include "api/APIController.h"
#include <QDir>
#include <QEventLoop>
#include <QTimer>

static int electron_stdio_mode([[maybe_unused]] Application* app)
{
    // Use the new API controller
    API::Controller controller(app);
    return controller.run();
}

int main(int argc, char* argv[])
{
    // Check for electron-stdio mode and remove it from argv
    bool electronStdioMode = false;
    int newArgc = argc;
    for (int i = 1; i < argc; i++) {
        if (QString(argv[i]) == "--electron-stdio") {
            electronStdioMode = true;
            // Remove this argument by shifting all following args
            for (int j = i; j < argc - 1; j++) {
                argv[j] = argv[j + 1];
            }
            newArgc--;
            break;
        }
    }

    // initialize Qt (full Application even in stdio mode for instance launching)
    Application app(newArgc, argv);

    if (electronStdioMode) {
        return electron_stdio_mode(&app);
    }

    switch (app.status()) {
        case Application::StartingUp:
        case Application::Initialized: {
            Q_INIT_RESOURCE(resources);  // Initialize custom resources (logo, icons, etc.)
            // Q_INIT_RESOURCE(multimc);  // Missing - commented out
            Q_INIT_RESOURCE(backgrounds);
            Q_INIT_RESOURCE(documents);
            // Q_INIT_RESOURCE(xoperr);  // Missing - commented out

            // Icon themes - commented out missing ones
            // Q_INIT_RESOURCE(pe_dark);
            // Q_INIT_RESOURCE(pe_light);
            // Q_INIT_RESOURCE(pe_blue);
            Q_INIT_RESOURCE(pe_colored);
            // Q_INIT_RESOURCE(breeze_dark);
            // Q_INIT_RESOURCE(breeze_light);
            // Q_INIT_RESOURCE(OSX);
            // Q_INIT_RESOURCE(iOS);
            // Q_INIT_RESOURCE(flat);
            // Q_INIT_RESOURCE(flat_white);

            Q_INIT_RESOURCE(shaders);
            return app.exec();
        }
        case Application::Failed:
            return 1;
        case Application::Succeeded:
            return 0;
        default:
            return -1;
    }
}

// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Xoperr Client - Modern Home View Widget
 */

#include "ModernHomeView.h"
#include "ui_ModernHomeView.h"

ModernHomeView::ModernHomeView(QWidget* parent)
    : QWidget(parent), ui(new Ui::ModernHomeView)
{
    ui->setupUi(this);

    // Connect signals
    connect(ui->launchButton, &QPushButton::clicked, this, &ModernHomeView::launchClicked);
    connect(ui->versionButton, &QPushButton::clicked, this, &ModernHomeView::versionClicked);
}

ModernHomeView::~ModernHomeView()
{
    delete ui;
}

void ModernHomeView::setVersionName(const QString& versionName)
{
    ui->versionButton->setText(versionName);
}

void ModernHomeView::setLaunchEnabled(bool enabled)
{
    ui->launchButton->setEnabled(enabled);
}

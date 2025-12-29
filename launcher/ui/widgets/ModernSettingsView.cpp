#include "ModernSettingsView.h"
#include "ui_ModernSettingsView.h"

ModernSettingsView::ModernSettingsView(QWidget* parent)
    : QWidget(parent), ui(new Ui::ModernSettingsView)
{
    ui->setupUi(this);

    // Connect buttons to slots
    connect(ui->globalSettingsButton, &QPushButton::clicked, this, &ModernSettingsView::onOpenGlobalSettings);
    connect(ui->accountsButton, &QPushButton::clicked, this, &ModernSettingsView::onOpenAccountSettings);
    connect(ui->javaButton, &QPushButton::clicked, this, &ModernSettingsView::onOpenJavaSettings);
    connect(ui->instanceButton, &QPushButton::clicked, this, &ModernSettingsView::onOpenInstanceFolder);
}

ModernSettingsView::~ModernSettingsView()
{
    delete ui;
}

void ModernSettingsView::onOpenGlobalSettings()
{
    emit openGlobalSettings();
}

void ModernSettingsView::onOpenAccountSettings()
{
    emit openAccountSettings();
}

void ModernSettingsView::onOpenJavaSettings()
{
    emit openJavaSettings();
}

void ModernSettingsView::onOpenInstanceFolder()
{
    emit openInstanceFolder();
}

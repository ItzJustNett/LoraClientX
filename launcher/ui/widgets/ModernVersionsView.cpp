#include "ModernVersionsView.h"
#include "ui_ModernVersionsView.h"
#include "ui/instanceview/InstanceView.h"

ModernVersionsView::ModernVersionsView(QWidget* parent)
    : QWidget(parent), ui(new Ui::ModernVersionsView)
{
    ui->setupUi(this);
}

ModernVersionsView::~ModernVersionsView()
{
    delete ui;
}

void ModernVersionsView::setInstanceView(InstanceView* view)
{
    if (m_instanceView) {
        ui->instanceViewContainer->removeWidget(m_instanceView);
    }

    m_instanceView = view;

    if (m_instanceView) {
        ui->instanceViewContainer->addWidget(m_instanceView);
        m_instanceView->setVisible(true);
    }
}

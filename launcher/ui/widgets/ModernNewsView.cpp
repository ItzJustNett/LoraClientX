#include "ModernNewsView.h"
#include "ui_ModernNewsView.h"

ModernNewsView::ModernNewsView(QWidget* parent)
    : QWidget(parent), ui(new Ui::ModernNewsView)
{
    ui->setupUi(this);
}

ModernNewsView::~ModernNewsView()
{
    delete ui;
}

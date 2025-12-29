#pragma once

#include <QWidget>

class InstanceView;

namespace Ui {
class ModernVersionsView;
}

class ModernVersionsView : public QWidget {
    Q_OBJECT

public:
    explicit ModernVersionsView(QWidget* parent = nullptr);
    ~ModernVersionsView() override;

    void setInstanceView(InstanceView* view);

signals:
    void versionSelected();

private:
    Ui::ModernVersionsView* ui;
    InstanceView* m_instanceView = nullptr;
};

#pragma once

#include <QWidget>

namespace Ui {
class ModernNewsView;
}

class ModernNewsView : public QWidget {
    Q_OBJECT

public:
    explicit ModernNewsView(QWidget* parent = nullptr);
    ~ModernNewsView() override;

signals:
    void newsArticleClicked();

private:
    Ui::ModernNewsView* ui;
};

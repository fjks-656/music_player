#pragma once
#include <QWidget>

class Ui : public QWidget
{
    Q_OBJECT
public:
    explicit Ui(QWidget *parent = nullptr);
    ~Ui() override;

};

#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_KgLib.h"

class KgLib : public QMainWindow
{
    Q_OBJECT

public:
    KgLib(QWidget *parent = nullptr);
    ~KgLib();

private:
    Ui::KgLibClass ui;
};

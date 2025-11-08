#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_ReVox.h"

class ReVox : public QMainWindow
{
    Q_OBJECT

public:
    ReVox(QWidget *parent = nullptr);
    ~ReVox();

private:
    Ui::ReVoxClass ui;
};


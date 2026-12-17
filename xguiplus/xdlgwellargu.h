#pragma once

#include <QDialog>
#include "ui_xdlgwellargu.h"
#include "xguiplus_global.h"

class XGUIPLUS_EXPORT XDlgWellArgu : public QDialog
{
	Q_OBJECT

public:
	XDlgWellArgu(QWidget *parent = Q_NULLPTR);
	~XDlgWellArgu();

private:
	void initGUI();

	Ui::XDlgWellArgu ui;
};

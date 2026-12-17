#include "xdlgwellargu.h"
#include "xproject.h"
#include "xglobal.h"

XDlgWellArgu::XDlgWellArgu(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

	initGUI();
}

XDlgWellArgu::~XDlgWellArgu()
{
}

void XDlgWellArgu::initGUI()
{
	QList<CXObject *> listWells = ::GetProject()->GetChildren(EXWell, true);

	QStringList sListNames;
	for (CXObject *pObj : listWells)
		sListNames << pObj->GetObjectName();

	ui.comboBoxWell->addItems(sListNames);
}

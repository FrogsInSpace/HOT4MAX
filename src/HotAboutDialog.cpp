#include "HotAboutDialog.h"
#include "HotQtResources.h"
#include "resource.h"

#include "Generated\ui_HotAboutDialog.h"

HotAboutDialog::HotAboutDialog(QWidget* parent) : QDialog(parent), ui(new Ui::HotAboutDialog())
{
	ui->setupUi(this);

	// The banner is embedded in hot.rc (RCDATA, complete .bmp file)
	ui->bannerLabel->setPixmap(HotLoadPixmap(IDR_BANNER));
}

HotAboutDialog::~HotAboutDialog()
{
	delete ui;
}

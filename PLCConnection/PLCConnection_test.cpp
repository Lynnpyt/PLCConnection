#include "PLCConnection.h"
#include "qtabwidget.h"
#include <QPushButton>
#include <qfont.h>
#include <qlineedit.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include <qdebug.h>
#include "QTextCodec.h"
#include <QTimer>	



PLCConnection::PLCConnection(QWidget* parent)
	: QMainWindow(parent)
{
	//--------------mainWindow initialization-------------------------------------
	ui.setupUi(this);
	setFixedSize(1200, 700);											// Set fixed size of the window
	setWindowTitle("MS_PLC");											// Set window title
	ui.tabWidget->setTabText(0, QStringLiteral("自动运行"));			// Set the text of the first tab to "自动运行"
	ui.tabWidget->setTabText(1, QStringLiteral("手动运行"));
	ui.tabWidget->setTabText(2, QStringLiteral("参数设置"));
	ui.tabWidget->setTabText(3, QStringLiteral("分线程计数"));
	ui.tabWidget->setTabText(4, QStringLiteral("高级参数"));
	ui.tabWidget->setTabText(5, QStringLiteral("IO监控"));
	ui.tabWidget->setTabText(6, QStringLiteral("关于MS"));
	ui.tabWidget->setCurrentIndex(0);									// Corrected method name to setCurrentIndex

	statusBar()->showMessage("open MS_PLC success");					// Show message in the status bar
	QLabel* label = new QLabel("MS20250824", this);						// Create a label with text "MS_PLC"
	ui.statusBar->addPermanentWidget(label);							// Add the label to the status bar);

	ui.btnBurstMode->setCheckable(true);								// Set the Burst Mode button to be checkable
	ui.btnLight->setCheckable(true);									// Set the Light button to be checkable
	ui.btnAutoValveEnable->setCheckable(true);							// Set the Auto Valve Enable button to be checkable
	ui.btnSVON->setCheckable(true);										// Set the SVON button to be checkable
	ui.btnFeederEnable->setCheckable(true);								// Set the Feeder Enable button to be checkable	
	ui.btnGlassManu->setCheckable(true);								// Set the Glass Manual button to be checkable
	ui.btnScram->setCheckable(true);									// Set the Emergency Stop b
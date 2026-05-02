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
	ui.tabWidget->setTabText(0, QStringLiteral("�Զ�����"));			// Set the text of the first tab to "�Զ�����"
	ui.tabWidget->setTabText(1, QStringLiteral("�ֶ�����"));
	ui.tabWidget->setTabText(2, QStringLiteral("��������"));
	ui.tabWidget->setTabText(3, QStringLiteral("���̼߳���"));
	ui.tabWidget->setTabText(4, QStringLiteral("�߼�����"));
	ui.tabWidget->setTabText(5, QStringLiteral("IO���"));
	ui.tabWidget->setTabText(6, QStringLiteral("����MS"));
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
	ui.btnScram->setCheckable(true);									// Set the Emergency Stop button to be checkable

	ui.btnSetPositionEnable->setCheckable(true);						// Set the Position Enable button to be checkable
	ui.edtCurStationNum->setReadOnly(true);									// Set the Cut Number edit box to be read-only
	

	overTcp = new KeyenceNanoSerialOverTcp("10.5.5.110", 8501, true, false);			//create PLC object
	m_bIsConnected = false;									// Initial state: not connected
	m_pConnectThread = nullptr;									// Initial thread: null
	statusBar()->showMessage("Connecting to PLC...");						// Show connecting message (non-blocking)
	QTimer::singleShot(100, this, &PLCConnection::connectToPLC);				// Async connect after 100ms delay
	
	//------------------------------read data from PLC and display
	QTimer* retervalTimer = new QTimer(this);				// Create a QTimer object for periodic reading
	retervalTimer->setInterval(200);						// Set the interval to 200 milliseconds
	connect(retervalTimer, &QTimer::timeout, this,[this]()
		{
			int index = ui.tabWidget->currentIndex();		// Get the current index of the tab widget

			if (index == 0)
			{
				//----------------- read data from PLC --------------
				auto DM106_D = overTcp->ReadUInt32("DM106");			//OK
				auto DM108_D = overTcp->ReadUInt32("DM108");			//NG1
				auto DM110_D = overTcp->ReadUInt32("DM110");			//NG2
				auto DM114_D = overTcp->ReadUInt32("DM114");			//Redetect	
				auto DM100_D = overTcp->ReadUInt32("DM100");			//total
				auto DM90_D = overTcp->ReadUInt32("DM90");				//count
				auto DM56_D = overTcp->ReadUInt32("DM56");				//speed
				auto DM46_D = overTcp->ReadUInt32("DM46");				//continous ng
				auto DM156_D = overTcp->ReadUInt32("DM156");			//shortage time
				auto DM190_D = overTcp->ReadUInt32("DM190");			//ok_rate
				auto DM126_D = overTcp->ReadUInt32("DM126");			//ok count setting	

				//----------------- get content and output to debug ----------------
				auto DM106_content = DM106_D.getContent<0>();
				auto DM108_content = DM108_D.getContent<0>();
				auto DM110_content = DM110_D.getContent<0>();
				auto DM114_content = DM114_D.getContent<0>();
				auto DM100_content = DM100_D.getContent<0>();
				auto DM90_content = DM90_D.getContent<0>();
				auto DM56_content = DM56_D.getContent<0>();
				auto DM46_content = DM46_D.getContent<0>();	
				auto DM156_content = DM156_D.getContent<0>();
				auto DM190_content = DM190_D.getContent<0>();
				auto DM126_content = DM126_D.getContent<0>();



				qDebug() << "Read DM106 raw data:" << DM106_content;
				qDebug() << "Read DM108 raw data:" << DM108_content;
				qDebug() << "Read DM110 raw data:" << DM110_content;
				qDebug() << "Read DM114 raw data:" << DM114_content;
				qDebug() << "Read DM100 raw data:" << DM100_content;
				qDebug() << "Read DM90 raw data:" << DM90_content;
				qDebug() << "Read DM56 raw data:" << DM56_content;
				qDebug() << "Read DM46 raw data:" << DM46_content;
				qDebug() << "Read DM156 raw data:" << DM156_content;
				qDebug() << "Read DM190 raw data:" << DM190_content;
				qDebug() << "Read DM126 raw data:" << DM126_content;
					
				//----------------- display data on UI ----------------
				if (DM106_D.IsSuccess)
				{
					ui.edtOkCount->setText(QString::number(DM106_content));				//OK
					ui.edtNG1Count->setText(QString::number(DM108_content));			//NG1
					ui.edtNG2Count->setText(QString::number(DM110_content));			//NG2	
					ui.edtOtherCount->setText(QString::number(DM114_content));			//Redetect
					ui.edtTotalCount->setText(QString::number(DM100_content));			//total
					ui.edtCurrentCount->setText(QString::number(DM90_content));			//count
					ui.edtUPT->setText(QString::number(DM56_content));					//speed			
					ui.edtContinousNG->setText(QString::number(DM46_content));			//continuous ng
					ui.edtIdleERRTime->setText(QString::number(DM156_content));			//shortage time
					ui.edtOKRate->setText(QString::number(DM190_content));				//ok_rate
					ui.edtSetOKCount->setText(QString::number(DM126_content));			//ok count setting
						
				}
				else
				{
					statusBar()->showMessage("PLC read DM106 failed: " + DM106_D.Message);
				}
					
				qDebug() << "current index is:" << index;
			}
			else if (index == 1)
			{
				qDebug() << "current index is:" << index;
			}
			else if (index == 2)
			{
				if (!ui.btnSetPositionEnable->isChecked())
				{ 
					auto DM396_D = overTcp->ReadInt32("DM396");				//read current station number
					//auto DM398_D = overTcp->ReadInt32("DM398");				//read station number setting
					auto DM280_D = overTcp->ReadInt32("DM280");				//volve1 open time setting
					auto DM282_D = overTcp->ReadInt32("DM282");				//volve2 open time setting
					auto DM284_D = overTcp->ReadInt32("DM284");				//volve3 open time setting
					auto DM286_D = overTcp->ReadInt32("DM286");				//volve4 open time setting
					auto DM500_D = overTcp->ReadInt32("DM500");				//target1 position setting
					auto DM502_D = overTcp->ReadInt32("DM502");				//target2 position setting
					auto DM504_D = overTcp->ReadInt32("DM504");				//target1 position to NG1 position setting
					auto DM506_D = overTcp->ReadInt32("DM506");				//target1 position to NG2 position setting
					auto DM508_D = overTcp->ReadInt32("DM508");				//target1 position to  NG2 position setting
					auto DM512_D = overTcp->ReadInt32("DM512");				//target3 position setting
					auto DM514_D = overTcp->ReadInt32("DM514");				//target2 position to NG1 position setting
					auto DM516_D = overTcp->ReadInt32("DM516");				//target2 position to NG2 position setting
					auto DM518_D = overTcp->ReadInt32("DM518");				//target2 position to NG3 position setting
					auto DM522_D = overTcp->ReadInt32("DM522");				//target4 position setting
					auto DM524_D = overTcp->ReadInt32("DM524");				//target3 position to NG1 position setting
					auto DM526_D = overTcp->ReadInt32("DM526");				//target3 position to NG2 position setting
					auto DM528_D = overTcp->ReadInt32("DM528");				//target3 position to NG3 position setting
					auto DM532_D = overTcp->ReadInt32("DM532");				//target5 position setting
					auto DM534_D = overTcp->ReadInt32("DM534");				//target4 position to NG1 position setting
					auto DM536_D = overTcp->ReadInt32("DM536");				//target4 position to NG2 position setting
					auto DM538_D = overTcp->ReadInt32("DM538");				//target4 position to NG3 position setting
					auto DM542_D = overTcp->ReadInt32("DM542");				//target6 position setting
					auto DM544_D = overTcp->ReadInt32("DM544");				//target5 position to NG1 position setting
					auto DM546_D = overTcp->ReadInt32("DM546");				//target5 position to NG2 position setting
					auto DM548_D = overTcp->ReadInt32("DM548");				//target5 position to NG3 position setting
					auto DM552_D = overTcp->ReadInt32("DM552");				//target7 position setting
					auto DM554_D = overTcp->ReadInt32("DM554");				//target6 position to NG1 position setting
					auto DM556_D = overTcp->ReadInt32("DM556");				//target6 position to NG2 position setting
					auto DM558_D = overTcp->ReadInt32("DM558");				//target6 position to NG3 position setting
					auto DM562_D = overTcp->ReadInt32("DM562");				//target8 position setting
					auto DM564_D = overTcp->ReadInt32("DM564");				//target7 position to NG1 position setting
					auto DM566_D = overTcp->ReadInt32("DM566");				//target7 position to NG2 position setting
					auto DM568_D = overTcp->ReadInt32("DM568");				//target7 position to NG3 position setting
					auto DM572_D = overTcp->ReadInt32("DM572");				//target8 position setting
					auto DM574_D = overTcp->ReadInt32("DM574");				//target8 position to NG1 position setting
					auto DM576_D = overTcp->ReadInt32("DM576");				//target8 position to NG2 position setting
					auto DM578_D = overTcp->ReadInt32("DM578");				//target8 position to NG3 position setting
					auto DM70_D = overTcp->ReadInt32("DM70");				//still on volve station number setting
					auto DM498_D = overTcp->ReadInt32("DM498");				//positioning adjustment value

					auto DM396_content = DM396_D.getContent<0>();			//read current station content
					//auto DM398_content = DM398_D.getContent<0>();			//read station number setting content
					auto DM280_content = DM280_D.getContent<0>();			//volve1 open time setting content
					auto DM282_content = DM282_D.getContent<0>();			//volve2 open time setting content
					auto DM284_content = DM284_D.getContent<0>();			//volve3 open time setting content
					auto DM286_content = DM286_D.getContent<0>();			//volve4 open time setting content
					auto DM500_content = DM500_D.getContent<0>();			//target1 position setting content
					auto DM502_content = DM502_D.getContent<0>();			//target2 position setting content
					auto DM504_content = DM504_D.getContent<0>();			//target1 position to NG1 position setting content
					auto DM506_content = DM506_D.getContent<0>();			//target1 position to NG2 position setting content
					auto DM508_content = DM508_D.getContent<0>();			//target1 position to  NG2 position setting content
					auto DM512_content = DM512_D.getContent<0>();			//target3 position setting content
					auto DM514_content = DM514_D.getContent<0>();			//target2 position to NG1 position setting content
					auto DM516_content = DM516_D.getContent<0>();			//target2 position to NG2 position setting content
					auto DM518_content = DM518_D.getContent<0>();			//target2 position to NG3 position setting content
					auto DM522_content = DM522_D.getContent<0>();			//target4 position setting content
					auto DM524_content = DM524_D.getContent<0>();			//target3 position to NG1 position setting content
					auto DM526_content = DM526_D.getContent<0>();			//target3 position to NG2 position setting content
					auto DM528_content = DM528_D.getContent<0>();			//target3 position to NG3 position setting content
					auto DM532_content = DM532_D.getContent<0>();			//target5 position setting content
					auto DM534_content = DM534_D.getContent<0>();			//target4 position to NG1 position setting content
					auto DM536_content = DM536_D.getContent<0>();			//target4 position to NG2 position setting content
					auto DM538_content = DM538_D.getContent<0>();			//target4 position to NG3 position setting content
					auto DM542_content = DM542_D.getContent<0>();			//target6 position setting content
					auto DM544_content = DM544_D.getContent<0>();			//target5 position to NG1 position setting content
					auto DM546_content = DM546_D.getContent<0>();			//target5 position to NG2 position setting content
					auto DM548_content = DM548_D.getContent<0>();			//target5 position to NG3 position setting content
					auto DM552_content = DM552_D.getContent<0>();			//target7 position setting content
					auto DM554_content = DM554_D.getContent<0>();			//target6 position to NG1 position setting content
					auto DM556_content = DM556_D.getContent<0>();			//target6 position to NG2 position setting content
					auto DM558_content = DM558_D.getContent<0>();			//target6 position to NG3 position setting content
					auto DM562_content = DM562_D.getContent<0>();			//target8 position setting content
					auto DM564_content = DM564_D.getContent<0>();			//target7 position to NG1 position setting content
					auto DM566_content = DM566_D.getContent<0>();			//target7 position to NG2 position setting content
					auto DM568_content = DM568_D.getContent<0>();			//target7 position to NG3 position setting content
					auto DM572_content = DM572_D.getContent<0>();			//Valve8 OK position setting content
					auto DM574_content = DM574_D.getContent<0>();			//target8 position to NG1 position setting content
					auto DM576_content = DM576_D.getContent<0>();			//target8 position to NG2 position setting content
					auto DM578_content = DM578_D.getContent<0>();			//target8 position to NG3 position setting content
					auto DM70_content = DM70_D.getContent<0>();				//still on volve station number setting content
					auto DM498_content = DM498_D.getContent<0>();			//positioning adjustment value content

					ui.edtCurStationNum->setText(QString::number(DM396_content));				//display current station number
					//ui.edtSetStationNum->setText(QString::number(DM398_content));				//display station number setting
					ui.edtSetValve1_Time->setText(QString::number(DM280_content));				//display volve1 open time setting
					ui.edtSetValve2_Time->setText(QString::number(DM282_content));				//display volve2 open time setting
					ui.edtSetValve3_Time->setText(QString::number(DM284_content));				//display volve3 open time setting
					ui.edtSetValve4_Time->setText(QString::number(DM286_content));				//display volve4 open time setting
					ui.edtTargetPosition1->setText(QString::number(DM500_content));				//display target1 position setting
					ui.edtTargetPosition2->setText(QString::number(DM502_content));				//display target2 position setting
					ui.edtTraget1_NG1Pos->setText(QString::number(DM504_content));				//display target1 position to NG1 position setting
					ui.edtTraget1_NG2Pos->setText(QString::number(DM506_content));				//display target1 position to NG2 position setting
					ui.edtTraget1_NG3Pos->setText(QString::number(DM508_content));				//display target1 position to NG3 position setting
					ui.edtTargetPosition3->setText(QString::number(DM512_content));				//display target3 position setting
					ui.edtTraget2_NG1Pos->setText(QString::number(DM514_content));				//display target2 position to NG1 position setting
					ui.edtTraget2_NG2Pos->setText(QString::number(DM516_content));				//display target2 position to NG2 position setting
					ui.edtTraget2_NG3Pos->setText(QString::number(DM518_content));				//display target2 position to NG3 position setting
					ui.edtTargetPosition4->setText(QString::number(DM522_content));				//display target4 position setting
					ui.edtTraget3_NG1Pos->setText(QString::number(DM524_content));				//display target3 position to NG1 position setting
					ui.edtTraget3_NG2Pos->setText(QString::number(DM526_content));				//display target3 position to NG2 position setting
					ui.edtTraget3_NG3Pos->setText(QString::number(DM528_content));				//display target3 position to NG3 position setting
					ui.edtTargetPosition5->setText(QString::number(DM532_content));				//display target5 position setting
					ui.edtTraget4_NG1Pos->setText(QString::number(DM534_content));				//display target4 position to NG1 position setting
					ui.edtTraget4_NG2Pos->setText(QString::number(DM536_content));				//display target4 position to NG2 position setting
					ui.edtTraget4_NG3Pos->setText(QString::number(DM538_content));				//display target4 position to NG3 position setting
					ui.edtTargetPosition6->setText(QString::number(DM542_content));				//display target6 position setting
					ui.edtTraget5_NG1Pos->setText(QString::number(DM544_content));				//display target5 position to NG1 position setting
					ui.edtTraget5_NG2Pos->setText(QString::number(DM546_content));				//display target5 position to NG2 position setting
					ui.edtTraget5_NG3Pos->setText(QString::number(DM548_content));				//display target5 position to NG3 position setting
					ui.edtTargetPosition7->setText(QString::number(DM552_content));				//display target7 position setting
					ui.edtTraget6_NG1Pos->setText(QString::number(DM554_content));				//display target6 position to NG1 position setting
					ui.edtTraget6_NG2Pos->setText(QString::number(DM556_content));				//display target6 position to NG2 position setting
					ui.edtTraget6_NG3Pos->setText(QString::number(DM558_content));				//display target6 position to NG3 position setting
					ui.edtTargetPosition8->setText(QString::number(DM562_content));				//display target8 position setting
					ui.edtTraget7_NG1Pos->setText(QString::number(DM564_content));				//display target7 position to NG1 position setting
					ui.edtTraget7_NG2Pos->setText(QString::number(DM566_content));				//display target7 position to NG2 position setting
					ui.edtTraget7_NG3Pos->setText(QString::number(DM568_content));				//display target7 position to NG3 position setting
					ui.edtTraget1_OkPos_2->setText(QString::number(DM572_content));				//Valve8 OK position setting content
					ui.edtTraget8_NG1Pos->setText(QString::number(DM574_content));				//display target8 position to NG1 position setting
					ui.edtTraget8_NG2Pos->setText(QString::number(DM576_content));				//display target8 position to NG2 position setting
					ui.edtTraget8_NG3Pos->setText(QString::number(DM578_content));				//display target8 position to NG3 position setting

				}

				qDebug() << "current index is:" << index;
			}  
			else if (index == 3)
			{
				qDebug() << "current index is:" << index;
			}
			else
			{
				qDebug() << "current index is:" << index;
			}
		});
							
	retervalTimer->start();									// Start the timer to begin periodic reading
	//------------autotab buttons state setting---------------------------
	connect(ui.bntRun, &QPushButton::clicked, this, &PLCConnection::on_bntRun_clicked);
	connect(ui.btnStop, &QPushButton::clicked, this, &PLCConnection::on_btnStop_clicked);
	connect(ui.btnClear, &QPushButton::clicked, this, &PLCConnection::on_btnClear_clicked);
}

PLCConnection::~PLCConnection()
{
	//QMessageBox::information(this, "tips", "clear success");
	delete overTcp;
}

void PLCConnection::plcReadData()								//read PLC data
{
	auto RD_DM100 = overTcp->Read("DM100",1);
}

void PLCConnection::plcWriteData()								//write PLC data
{
	auto WR_DM100 = overTcp->Write("DM100", QByteArray::fromHex("1234"));
}
//----------------------- automation stop buttons -----------------------
void PLCConnection::on_btnStop_clicked()
{
	auto MR01 = overTcp->Write("MR1", true);
	DelayMs(3000);
	MR01 = overTcp->Write("MR1", false);
	if (MR01.IsSuccess)
	{
		qDebug() << "Write MRO01 true success";
	}
	else
	{
		qDebug() << "Write MRO01 true fail";
	}
}

//----------------------- automation clear buttons -----------------------
void PLCConnection::on_btnClear_clicked()
{
	auto MR1305 = overTcp->Write("MR1305", true);
	DelayMs(300);
	MR1305 = overTcp->Write("MR1305", false);
	if (MR1305.IsSuccess)
	{
		qDebug() << "Write MR1305 true success";
	}
	else
	{
		qDebug() << "Write MR1305 true fail";
	}
}
//----------------------- automation emergency stop buttons -----------------------
void PLCConnection::on_btnScram_clicked()
{
}



//----------------------- manu tab buttons setdata-----------------------
void PLCConnection::on_btnBurstMode_clicked()
{
	if (ui.btnBurstMode->isChecked())
	{
		auto MR1515_on = overTcp->Write("MR1515", true);
		
	}
	else
	{
		
		auto MR1515_off = overTcp->Write("MR1515", false);
	}
}

void PLCConnection::on_btnTarget1_clicked()
{
	auto MR1404_on = overTcp->Write("MR1404", true);
	DelayMs(20);
	auto MR1404_off = overTcp->Write("MR1404", false);
}

void PLCConnection::on_btnTarget2_clicked()
{
	auto MR1405_on = overTcp->Write("MR1405", true);
	DelayMs(20);
	auto MR1405_off = overTcp->Write("MR1405", false);
}

void PLCConnection::on_btnTarget3_clicked()
{
	auto MR1406_on = overTcp->Write("MR1406", true);
	DelayMs(20);
	auto MR1406_off = overTcp->Write("MR1406", false);
}

void PLCConnection::on_btnTarget4_clicked()
{
	auto MR1407_on = overTcp->Write("MR1407", true);
	DelayMs(20);
	auto MR1407_off = overTcp->Write("MR1407", false);
}

void PLCConnection::on_btnTarget5_clicked()
{
	auto MR1408_on = overTcp->Write("MR1408", true);
	DelayMs(20);
	auto MR1408_off = overTcp->Write("MR1408", false);
}

void PLCConnection::on_btnTarget6_clicked()
{
	auto MR1409_on = overTcp->Write("MR1409", true);
	DelayMs(20);
	auto MR1409_off = overTcp->Write("MR1409", false);
}

void PLCConnection::on_btnTarget7_clicked()
{
	auto MR1410_on = overTcp->Write("MR1410", true);
	DelayMs(20);
	auto MR1410_off = overTcp->Write("MR1410", false);
}
void PLCConnection::on_btnTarget8_clicked()
{
	auto MR1411_on = overTcp->Write("MR1411", true);
	DelayMs(20);
	auto MR1411_off = overTcp->Write("MR1411", false);
}

void PLCConnection::on_btnValve1_clicked()
{
	auto MR100_on = overTcp->Write("MR100", true);
	DelayMs(20);
	auto MR100_off = overTcp->Write("MR100", false);
}

void PLCConnection::on_btnValve2_clicked()
{
	auto MR101_on = overTcp->Write("MR101", true);
	DelayMs(20);
	auto MR101_off = overTcp->Write("MR101", false);
}

void PLCConnection::on_btnValve3_clicked()
{
	auto MR102_on = overTcp->Write("MR102", true);
	DelayMs(20);
	auto MR102_off = overTcp->Write("MR102", false);
}

void PLCConnection::on_btnValve4_clicked()
{
	auto MR103_on = overTcp->Write("MR103", true);
	DelayMs(20);
	auto MR103_off = overTcp->Write("MR103", false);
}

void PLCConnection::on_btnBelManu_clicgked()
{
	auto MR302_on = overTcp->Write("MR302", true);
	DelayMs(20);
	auto MR302_off = overTcp->Write("MR302", false);
}

void PLCConnection::on_btnFeederEnable_clicked()
{
	auto MR3104_on = overTcp->Write("MR3104", true);
	DelayMs(20);
	auto MR3104_off = overTcp->Write("MR3104", false);
}

void PLCConnection::on_btnGlassManu_clicked()
{
	auto MR10_on = overTcp->Write("MR10", true);
	DelayMs(20);
	auto MR10_off = overTcp->Write("MR10", false);
}

void PLCConnection::on_btnSVON_clicked()
{
	auto MR9_on = overTcp->Write("MR9", true);
	DelayMs(20);
	auto MR9_off = overTcp->Write("MR9", false);
}

void PLCConnection::on_btnAutoValveEnable_clicked()
{
	auto MR13_on = overTcp->Write("MR13", true);
	DelayMs(20);
	auto MR13_off = overTcp->Write("MR13", false);
}

void PLCConnection::on_btnLight_clicked()
{
	auto MR3007_on = overTcp->Write("MR3007", true);
	DelayMs(20);
	auto MR3007_off = overTcp->Write("MR3007", false);
}

void PLCConnection::on_btnSaveData_clicked()										//when the btnSetPositionEnable is checked,pump the messagebox to confirm saving data to PLC
{
	if (ui.btnSetPositionEnable->isChecked())
	{
		auto MR200_on = overTcp->Write("MR200", true);
		QMessageBox::information(this, "tips", "do you want to save the data to PLC?",QMessageBox::Ok,QMessageBox::Cancel);

		int dm398_value = ui.edtSetStationNum->text().toInt();
		int dm280_value = ui.edtSetValve1_Time->text().toInt();				//set valve1 time Conversion
		int dm282_value = ui.edtSetValve2_Time->text().toInt();				//set valve2 time Conversion
		int dm284_value = ui.edtSetValve3_Time->text().toInt();				//set valve3 time Conversion
		int dm286_value = ui.edtSetValve4_Time->text().toInt();				//set valve4 time Conversion

		int dm500_value = ui.edtTargetPosition1->text().toInt();			//set target1 data Conversion
		int dm502_value = ui.edtTargetPosition2->text().toInt();			//set target2 data Conversion
		int dm504_value = ui.edtTraget1_NG1Pos->text().toInt();				//target1 position to NG1 position setting Conversion
		int dm506_value = ui.edtTraget1_NG2Pos->text().toInt();				//target1 position to NG2 position setting Conversion
		int dm508_value = ui.edtTraget1_NG3Pos->text().toInt();				//target1 position to NG3 position setting Conversion

		int dm512_value = ui.edtTargetPosition3->text().toInt();			//set target3 data
		int dm514_value = ui.edtTraget2_NG1Pos->text().toInt();				//target2 position to NG1 position setting
		int dm516_value = ui.edtTraget2_NG2Pos->text().toInt();				//target2 position to NG2 position setting
		int dm518_value = ui.edtTraget2_NG3Pos->text().toInt();				//target2 position to NG3 position setting

		int dm522_value = ui.edtTargetPosition4->text().toInt();			//set target4 data Conversion
		int dm524_value = ui.edtTraget3_NG1Pos->text().toInt();				//target3 position to NG1 position setting Conversion
		int dm526_value = ui.edtTraget3_NG2Pos->text().toInt();				//target3 position to NG2 position setting Conversion
		int dm528_value = ui.edtTraget3_NG3Pos->text().toInt();				//target3 position to NG3 position setting Conversion

		int dm532_value = ui.edtTargetPosition5->text().toInt();			//set target5 data Conversion
		int dm534_value = ui.edtTraget4_NG1Pos->text().toInt();				//target4 position to NG1 position setting Conversion
		int dm536_value = ui.edtTraget4_NG2Pos->text().toInt();				//target4 position to NG2 position setting Conversion
		int dm538_value = ui.edtTraget4_NG3Pos->text().toInt();				//target4 position to NG3 position setting Conversion

		int dm542_value = ui.edtTargetPosition6->text().toInt();			//set target6 data Conversion
		int dm544_value = ui.edtTraget5_NG1Pos->text().toInt();				//target5 position to NG1 position setting Conversion
		int dm546_value = ui.edtTraget5_NG2Pos->text().toInt();				//target5 position to NG2 position setting Conversion
		int dm548_value = ui.edtTraget5_NG3Pos->text().toInt();				//target5 position to NG3 position setting Conversion

		int dm552_value = ui.edtTargetPosition7->text().toInt();			//set target7 data Conversion
		int dm554_value = ui.edtTraget6_NG1Pos->text().toInt();				//target6 position to NG1 position setting Conversion
		int dm556_value = ui.edtTraget6_NG2Pos->text().toInt();				//target6 position to NG2 position setting Conversion
		int dm558_value = ui.edtTraget6_NG3Pos->text().toInt();				//target6 position to NG3 position setting Conversion

		int dm562_value = ui.edtTargetPosition8->text().toInt();			//set target8 data Conversion
		int dm564_value = ui.edtTraget7_NG1Pos->text().toInt();				//target7 position to NG1 position setting Conversion
		int dm566_value = ui.edtTraget7_NG2Pos->text().toInt();				//target7 position to NG2 position setting Conversion
		int dm568_value = ui.edtTraget7_NG3Pos->text().toInt();				//target7 position to NG3 position setting Conversion

		int dm572_value = ui.edtTraget1_OkPos_2->text().toInt();			//Valve8 OK position setting content Conversion
		int dm574_value = ui.edtTraget8_NG1Pos->text().toInt();				//target8 position to NG1 position setting Conversion
		int dm576_value = ui.edtTraget8_NG2Pos->text().toInt();				//target8 position to NG2 position setting Conversion
		int dm578_value = ui.edtTraget8_NG3Pos->text().toInt();				//target8 position to NG3 position setting Conversion


		if (QMessageBox::Ok)
		{ 
			auto WR_DM398 = overTcp->Write("DM398", dm398_value);
			auto WR_DM280 = overTcp->Write("DM280", dm280_value);			//setting valve1 time
			auto WR_DM282 = overTcp->Write("DM282", dm282_value);			//setting valve2 time
			auto WR_DM284 = overTcp->Write("DM284", dm284_value);			//setting valve3 time
			auto WR_DM286 = overTcp->Write("DM286", dm286_value);			//setting valve4 time

			auto WR_DM500 = overTcp->Write("DM500", dm500_value);			//set target1 data
			auto WR_DM502 = overTcp->Write("DM502", dm502_value);			//set target2 data
			auto WR_DM504 = overTcp->Write("DM504", dm504_value);			//target1 position to NG1 position setting
			auto WR_DM506 = overTcp->Write("DM506", dm506_value);			//target1 position to NG2 position setting
			auto WR_DM508 = overTcp->Write("DM508", dm508_value);			//target1 position to NG3 position setting

			auto WR_DM512 = overTcp->Write("DM512", dm512_value);			//set target3 data
			auto WR_DM514 = overTcp->Write("DM514", dm514_value);			//target2 position to NG1 position setting
			auto WR_DM516 = overTcp->Write("DM516", dm516_value);			//target2 position to NG2 position setting
			auto WR_DM518 = overTcp->Write("DM518", dm518_value);			//target2 position to NG3 position setting

			auto WR_DM522 = overTcp->Write("DM522", dm522_value);			//set target4 data
			auto WR_DM524 = overTcp->Write("DM524", dm524_value);			//target3 position to NG1 position setting
			auto WR_DM526 = overTcp->Write("DM526", dm526_value);			//target3 position to NG2 position setting
			auto WR_DM528 = overTcp->Write("DM528", dm528_value);			//target3 position to NG3 position setting

			auto WR_DM532 = overTcp->Write("DM532", dm532_value);			//set target5 data
			auto WR_DM534 = overTcp->Write("DM534", dm534_value);			//target4 position to NG1 position setting
			auto WR_DM536 = overTcp->Write("DM536", dm536_value);			//target4 position to NG2 position setting
			auto WR_DM538 = overTcp->Write("DM538", dm538_value);			//target4 position to NG3 position setting

			auto WR_DM542 = overTcp->Write("DM542", dm542_value);			//set target6 data
			auto WR_DM544 = overTcp->Write("DM544", dm544_value);			//target5 position to NG1 position setting
			auto WR_DM546 = overTcp->Write("DM546", dm546_value);			//target5 position to NG2 position setting
			auto WR_DM548 = overTcp->Write("DM548", dm548_value);			//target5 position to NG3 position setting

			auto WR_DM552 = overTcp->Write("DM552", dm552_value);			//set target7 data
			auto WR_DM554 = overTcp->Write("DM554", dm554_value);			//target6 position to NG1 position setting
			auto WR_DM556 = overTcp->Write("DM556", dm556_value);			//target6 position to NG2 position setting
			auto WR_DM558 = overTcp->Write("DM558", dm558_value);			//target6 position to NG3 position setting

			auto WR_DM562 = overTcp->Write("DM562", dm562_value);			//set target8 data
			auto WR_DM564 = overTcp->Write("DM564", dm564_value);			//target7 position to NG1 position setting
			auto WR_DM566 = overTcp->Write("DM566", dm566_value);			//target7 position to NG2 position setting
			auto WR_DM568 = overTcp->Write("DM568", dm568_value);			//target7 position to NG3 position setting

			auto WR_DM572 = overTcp->Write("DM572", dm572_value);			//Valve8 OK position setting 
			auto WR_DM574 = overTcp->Write("DM574", dm574_value);			//target8 position to NG1 position setting
			auto WR_DM576 = overTcp->Write("DM576", dm576_value);			//target8 position to NG2 position setting
			auto WR_DM578 = overTcp->Write("DM578", dm578_value);			//target8 position to NG3 position setting

			ui.statusBar->showMessage("save successed");
			auto MR200_on = overTcp->Write("MR200", false);
			ui.btnSetPositionEnable->setChecked(false);
		}
	}
	else
	{
		QMessageBox::warning(this, "warning", "please enable the position setting first!", QMessageBox::Ok);
	}
}




  
//----------------------- automation run buttons -----------------------
void PLCConnection::on_bntRun_clicked()
{
	
	auto MR00 = overTcp->Write("MROO", true);
	DelayMs(30);
	MR00 = overTcp->Write("MROO", false);
	if (MR00.IsSuccess)
	{
		qDebug() << "Write MROO true success";
	}
	else    
	{
		qDebug() << "Write MROO true fail";
	}
}

//----------------------- delay function -----------------------
void PLCConnection::DelayMs(int ms)
{
	QEventLoop loop;
	QTimer::singleShot(ms, &loop, &QEventLoop::quit);
	loop.exec();

}

// ==================== �첽������غ���ʵ�� ====================

// �첽����PLC���� - �����߳��д�����̨����
// ����: ������̨�߳���ִ��PLC���ӣ���������UI�߳�
void PLCConnection::connectToPLC()
{

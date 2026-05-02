#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_PLCConnection.h"
#include <QVBoxLayout>
#include <qlabel.h>
#include <KeyenceNanoSerialOverTcp.h>
#include <QTimer>
#include <qeventloop.h>

#include <QThread>		// Qt线程类，用于在后台线程中执行PLC连接
#include <QMutex>		// Qt互斥锁类，用于线程同步

class PLCConnection : public QMainWindow
{
    Q_OBJECT

public:
    PLCConnection(QWidget *parent = nullptr);
    ~PLCConnection();

private:
    Ui::PLCConnectionClass ui;

private:
    KeyenceNanoSerialOverTcp* overTcp;			// PLC通信对象
    
    // === 新增的异步连接相关成员变量 ===
    QThread* m_pConnectThread;					// 后台连接线程指针
    QMutex m_connectMutex;						// 互斥锁，保护连接状态
    bool m_bIsConnected;						// PLC连接状态标志 (true=已连接, false=未连接)
    
    void plcReadData();                             // 读取PLC数据
    void plcWriteData();                            // 写入PLC数据
	
    
    // === 异步连接相关函数 ===
    /// @brief 异步连接PLC - 在主线程中调用，触发后台连接
    void connectToPLC();
    
    /// @brief PLC连接线程函数 - 在后台线程中执行实际的连接操作
    /// @param pThis 指向PLCConnection实例的指针
    static void connectThreadFunc(PLCConnection* pThis);        

private slots:
	//aoutomation run tab buttons
	void on_bntRun_clicked();                       // Start button clicked
	void on_btnStop_clicked();                      // Stop button clicked
	void on_btnClear_clicked();                     // Clear button clicked
	void on_btnScram_clicked();                     // Emergency stop button clicked

	//manual run tab buttons
	void on_btnBurstMode_clicked();               // Burst Mode button clicked
	void on_btnTarget1_clicked();                  // Target 1 button clicked
	void on_btnTarget2_clicked();                  // Target 2 button clicked
	void on_btnTarget3_clicked();                  // Target 3 button clicked
	void on_btnTarget4_clicked();                  // Target 4 button clicked
	void on_btnTarget5_clicked();                  // Target 5 button clicked
	void on_btnTarget6_clicked();                  // Target 6 button clicked
	void on_btnTarget7_clicked();                  // Target 7 button clicked
	void on_btnTarget8_clicked();                  // Target 8 button clicked

	void on_btnValve1_clicked();                   // Valve 1 button clicked
	void on_btnValve2_clicked();                   // Valve 2 button clicked
	void on_btnValve3_clicked();                   // Valve 3 button clicked
	void on_btnValve4_clicked();                   // Valve 4 button clicked

	void on_btnBelManu_clicgked();                 // Belt Manual button clicked
	void on_btnFeederEnable_clicked();             // Feeder Enable button clicked
	void on_btnGlassManu_clicked();                // Glass Manual button clicked
	void on_btnSVON_clicked();                     // SVON button clicked
	void on_btnAutoValveEnable_clicked();		  // Auto Valve Enable button clicked	
	void on_btnLight_clicked();                    // Light button clicked

	void on_btnSaveData_clicked();				   // Save Data button clicked

	void on_bntDataSetIn_clicked();               //adv ui Data Set In button clicked
	void onTabChanged(int index);                 // Tab切换事件处理函数



protected:
	void DelayMs(int ms);		// Delay function in milliseconds
};

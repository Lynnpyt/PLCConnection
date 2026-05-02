#include "KeyenceNanoSerialOverTcp.h"

KeyenceNanoSerialOverTcp::KeyenceNanoSerialOverTcp(QString ipAddress, int port, bool isPersistentConn, 
	bool enableSendRecvLog, int connectTimeOut, int receiveTimeOut, QObject* parent)
	: DeviceBase(ipAddress, port, isPersistentConn, enableSendRecvLog, connectTimeOut, receiveTimeOut, parent)
{
	Converter = new ConverterBase(DataFormat::DCBA, true);
}

KeyenceNanoSerialOverTcp::~KeyenceNanoSerialOverTcp()
{
	CloseConnect();
}

QICResult<QByteArray> KeyenceNanoSerialOverTcp::Read(const QString& address, ushort length)
{
	// Build read data packet
	QICResult<QByteArray> buildResult = BuildReadPacket(address, length);
	if (!buildResult.IsSuccess) return QICResult<QByteArray>::CreateFailedResult(buildResult);
	// Read from core server
	QICResult<QByteArray> readResult = ReadFromCoreServer(buildResult.getContent<0>());
	if (!readResult.IsSuccess) return QICResult<QByteArray>::CreateFailedResult(readResult);
	// Check PLC read response protocol format
	QICResult checkResult = CheckPlcReadResponse(readResult.getContent<0>());
	if (!checkResult.IsSuccess) return QICResult<QByteArray>::CreateFailedResult(checkResult);
	// Parse address
	QICResult<QString, int> analysisResult = AnalysisAddress(address);
	if (!analysisResult.IsSuccess) return QICResult<QByteArray>::CreateFailedResult(analysisResult);
	// Parse data
	return ParsedData(analysisResult.getContent<0>(), readResult.getContent<0>());
}

QICResult<QVector<bool>> KeyenceNanoSerialOverTcp::ReadBool(const QString& address, ushort length)
{
	// Build read data packet
	auto buildResult = BuildReadPacket(address, length);
	if (!buildResult.IsSuccess) return QICResult<QVector<bool>>::CreateFailedResult(buildResult);
	// Read from core server
	auto readResult = ReadFromCoreServer(buildResult.getContent<0>());
	if (!readResult.IsSuccess) return QICResult<QVector<bool>>::CreateFailedResult(readResult);
	// Check PLC read response protocol format
	auto checkResult = CheckPlcReadResponse(readResult.getContent<0>());
	if (!checkResult.IsSuccess) return QICResult<QVector<bool>>::CreateFailedResult(checkResult);
	// Parse address
	auto addressResult = AnalysisAddress(address);
	if (!addressResult.IsSuccess) return QICResult<QVector<bool>>::CreateFailedResult(addressResult);
	// Parse bool data
	return ParsedBoolData(addressResult.getContent<0>(), readResult.getContent<0>());
}

QICResult<> KeyenceNanoSerialOverTcp::Write(const QString& address, const QByteArray& value)
{
	// Build write data packet
	QICResult<QByteArray> buildResult = BuildWritePacket(address, value);
	if (!buildResult.IsSuccess) return QICResult<>::CreateFailedResult(buildResult);
	// Read response from core server
	QICResult<QByteArray> readResult = ReadFromCoreServer(buildResult.getContent<0>());
	if (!readResult.IsSuccess) return QICResult<>::CreateFailedResult(readResult);
	// Check PLC write response protocol format
	QICResult<> checkResult = CheckPlcWriteResponse(readResult.getContent<0>());
	return checkResult;
}

QICResult<> KeyenceNanoSerialOverTcp::Write(const QString& address, bool value)
{
	// Build write data packet
	QICResult<QByteArray> buildResult = BuildWritePacket(address, value);
	if (!buildResult.IsSuccess) return QICResult<>::CreateFailedResult(buildResult);
	// Read response from core server
	QICResult<QByteArray> readResult = ReadFromCoreServer(buildResult.getContent<0>());
	if (!readResult.IsSuccess) return QICResult<>::CreateFailedResult(readResult);
	// Check PLC write response protocol format
	QICResult<> checkResult = CheckPlcWriteResponse(readResult.getContent<0>());
	return checkResult;
}

QICResult<> KeyenceNanoSerialOverTcp::Write(const QString& address, QVector<bool> value)
{
	// Build write data packet
	QICResult<QByteArray> buildResult = BuildWritePacket(address, value);
	if (!buildResult.IsSuccess) return QICResult<>::CreateFailedResult(buildResult);
	// Read response from core server
	QICResult<QByteArray> readResult = ReadFromCoreServer(buildResult.getContent<0>());
	if (!readResult.IsSuccess) return QICResult<>::CreateFailedResult(readResult);
	// Check PLC write response protocol format
	QICResult<> checkResult = CheckPlcWriteResponse(readResult.getContent<0>());
	return checkResult;
}

#include "MyBlueTooth.h"

#define DEBUG_SERIAL 0

#if DEBUG_SERIAL
#define DEBUG_SERIAL_PRINT(message) Serial.print(message)
#define DEBUG_SERIAL_PRINTLN(message) Serial.println(message)
#else
#define DEBUG_SERIAL_PRINT(message) do { } while (false)
#define DEBUG_SERIAL_PRINTLN(message) do { } while (false)
#endif

//MyBlueTooth::MyBlueTooth(uint8_t blueToothKeyPin,
//	uint8_t baseTransistorPin,
//	long baudRateProgramMode,
//	long baudRateReceveMode,
//	uint8_t rx, uint8_t tx)
//{
//	_hardwareSerial = nullptr;
//	_blueToothKeyPin = blueToothKeyPin;
//	_baseTransistorPin = baseTransistorPin;
//	_softwareSerial = new SoftwareSerial(rx, tx);
//
//	_baudRateProgramMode = baudRateProgramMode;
//	_baudRateReceveMode = baudRateReceveMode;
//
//	pinMode(_blueToothKeyPin, OUTPUT);
//
//	pinMode(_baseTransistorPin, OUTPUT);
//}
MyBlueTooth::MyBlueTooth(
	uint8_t blueToothKeyPin,
	uint8_t baseTransistorPin,
	long baudRateProgramMode,
	long baudRateReceveMode) {
	/*_softwareSerial = nullptr;*/
	_blueToothKeyPin = blueToothKeyPin;
	_baseTransistorPin = baseTransistorPin;


	_baudRateProgramMode = baudRateProgramMode;
	_baudRateReceveMode = baudRateReceveMode;

	pinMode(_blueToothKeyPin, OUTPUT);
	pinMode(_baseTransistorPin, OUTPUT);
}

MyBlueTooth::~MyBlueTooth() {
	/*delete(_softwareSerial);*/
	//delete(_hardwareSerial);
}

void MyBlueTooth::println(String message) {
	/*if (_softwareSerial != nullptr)
	{
		_softwareSerial->println(message);
	}
	else*/
	//{
	Serial.println(message);
	//	}
}

void  MyBlueTooth::Clear2() {
	//if (_softwareSerial != NULL)
	//{
	//	//_softwareSerial->clearWriteError();
	//	//_hardwareSerial->flush();
	//	//_softwareSerial->end();
	//}
	//else
	//{
	//	//_hardwareSerial->clearWriteError();
	//	//_hardwareSerial->flush();
	//	//_hardwareSerial->end();
	//}
}

void  MyBlueTooth::Flush() {
	/*if (_softwareSerial != NULL)
	{
		_softwareSerial->flush();
	}
	else
	{*/
	Serial.flush();
	//}

}

bool  MyBlueTooth::IsDeviceDetected(String deviceAddress, String deviceName) {
	//if (_softwareSerial != nullptr)
	//{
	//	return;
	//	_softwareSerial->readString();
	//	_softwareSerial->println(F("AT+INQM=0,5,65"));
	//	_softwareSerial->readString();
	//	//delay(2500);
	//	_softwareSerial->println(F("AT+INQ"));
	//	//delay(2500);
	//	if (available() > 0)
	//	{
	//		_softwareSerial->readString();
	//		/*String command = "AT+RNAME?" + deviceAddress + "\r\n";*/
	//		_softwareSerial->print("AT+RNAME?" + deviceAddress + "\r\n");
	//		//delay(2500);
	//		String phoneName = _softwareSerial->readString();
	//		//delay(1500);
	//		String command = "+RNAME:" + deviceName;
	//		if (phoneName.indexOf(command) > -1)
	//		{
	//			return true;
	//		}
	//		else
	//		{
	//			return false;
	//		}
	//	}
	//}
	//else {
	clearBuffer();

	Serial.print("AT+RNAME?" + deviceAddress + "\r\n");

	delay(5000);

	String phoneName = Serial.readString();

	DEBUG_SERIAL_PRINTLN(phoneName);

	String command = "+RNAME:" + deviceName;

	if (phoneName.indexOf(command) > -1) {
		DEBUG_SERIAL_PRINTLN(F("trovato"));
		return true;
	}
	else {
		return false;
	}
}

void MyBlueTooth::Reset_To_Slave_Mode() {
	ProgramMode();

	Serial.println(F("AT+ROLE=0"));
	consumeResponse();

	delay(1500);

	Serial.print(F("AT+UART="));
	Serial.print(_baudRateReceveMode);
	Serial.println(F(",0,0"));

	consumeResponse();

	delay(1500);

	ReceviMode();
}

void MyBlueTooth::Reset_To_Master_Mode() {
	ProgramMode();

	Serial.println(F("AT+ROLE=1"));
	delay(200);
	clearBuffer();

	Serial.println(F("AT+CMODE=0"));
	delay(200);
	clearBuffer();
}

void  MyBlueTooth::findModeV3() {
	digitalWrite(_baseTransistorPin, LOW);
	delay(2000);
	digitalWrite(_blueToothKeyPin, HIGH);
	delay(4000);
	digitalWrite(_baseTransistorPin, HIGH);
	delay(3000);
	this->begin(_baudRateReceveMode);
	delay(2000);
}

void  MyBlueTooth::ProgramMode() {
	digitalWrite(_blueToothKeyPin, HIGH);
	digitalWrite(_baseTransistorPin, LOW);
	delay(1000);
	digitalWrite(_baseTransistorPin, HIGH);
	delay(3000);
	this->begin(_baudRateProgramMode);
	delay(2000);
}

void MyBlueTooth::ReceviMode() {
	digitalWrite(_blueToothKeyPin, LOW);

	digitalWrite(_baseTransistorPin, LOW);

	delay(1000);

	digitalWrite(_baseTransistorPin, HIGH);

	delay(3000);

	this->begin(_baudRateReceveMode);

	delay(2000);
}

void MyBlueTooth::begin(long baudrate) {
	/*if (_softwareSerial != NULL)
	{
		_softwareSerial->begin(baudrate);
	}
	else
	{*/
	Serial.begin(baudrate);
	//}
}

int MyBlueTooth::available() {
	//if (_softwareSerial != NULL)
	//{
	//	//Serial.println("Leggo");
	//	return _softwareSerial->available();
	//}
	//else
	//{
		//return _hardwareSerial->available();
	return Serial.available();
	//}
}

String MyBlueTooth::readString() {
	/*if (_softwareSerial != NULL)
	{
		return _softwareSerial->readString();
	}
	else
	{*/
	//return _hardwareSerial->readString();
	return Serial.readString();
	//}
}

void MyBlueTooth::consumeResponse() {
	const unsigned long responseTimeout = 1000UL;
	const unsigned long quietTime = 20UL;
	const unsigned long startTime = millis();
	unsigned long lastByteTime = startTime;
	bool receivedData = false;

	while (millis() - startTime < responseTimeout) {
		while (Serial.available() > 0) {
			const int receivedByte = Serial.read();
			receivedData = true;
			lastByteTime = millis();
			(void)receivedByte;
			DEBUG_SERIAL_PRINT(static_cast<char>(receivedByte));
		}

		if (receivedData && millis() - lastByteTime >= quietTime) {
			break;
		}
	}
}

void MyBlueTooth::clearBuffer() {
	while (Serial.available() > 0) {
		Serial.read();
	}
}

void MyBlueTooth::turnOnBlueTooth() {
	digitalWrite(_baseTransistorPin, HIGH);
	blueToothOff = false;
	blueToothOn = true;
}

void MyBlueTooth::turnOffBlueTooth() {
	digitalWrite(_baseTransistorPin, LOW);
	blueToothOff = true;
	blueToothOn = false;
}

bool MyBlueTooth::isBlueToothOff() {
	return blueToothOff;
}

bool MyBlueTooth::isBlueToothOn() {
	return blueToothOn;
}

void MyBlueTooth::SetPassword(String password) {
	ProgramMode();
	//println("AT+PSWD=" + password);
	Serial.print(F("AT+PSWD=")); Serial.println(password);
	delay(1000);
	consumeResponse();
	ReceviMode();
}

void MyBlueTooth::SetBlueToothName(String name) {
	ProgramMode();
	Serial.print(F("AT+NAME=")); Serial.println(name);
	delay(2000);
	consumeResponse();
	ReceviMode();
}

String MyBlueTooth::GetPassword() {
	_oldPassword.trim();

	if (_oldPassword == "") {
		ProgramMode();

		GetOldPassword();

		ReceviMode();
	}
	return _oldPassword;
}

String MyBlueTooth::GetPasswordV3() {
	_oldPassword.trim();

	if (_oldPassword == "") {
		ProgramMode();

		GetOldPasswordV3();

		ReceviMode();
	}
	return _oldPassword;
}

String MyBlueTooth::GetOldPassword() {
	_oldPassword = "";

	clearBuffer();

	Serial.println(F("AT+PSWD?"));

	delay(5000);

	if (available() > 0) {
		String getData = readString();

		if (getData.startsWith(F("+PSWD:"))) {
			_oldPassword = getData.substring(6);
			_oldPassword = SplitStringIndex(_oldPassword, '\r', 0);
		}
		return _oldPassword;
	}
	return _oldPassword;
}

String MyBlueTooth::GetOldPasswordV3() {
	_oldPassword = "";

	clearBuffer();

	Serial.println(F("AT+PSWD?"));

	delay(5000);

	if (available() > 0) {
		String getData = readString();

		if (getData.startsWith(F("+PIN:"))) {
			_oldPassword = getData.substring(5);
			_oldPassword = SplitStringIndex(_oldPassword, '\r', 0);
		}
		return _oldPassword;
	}
	return _oldPassword;
}

String MyBlueTooth::SplitStringIndex(String data, char separator, int index) {
	int found = 0;
	int strIndex[] = { 0, -1 };
	int maxIndex = data.length() - 1;

	for (int i = 0; i <= maxIndex && found <= index; i++) {
		if (data.charAt(i) == separator || i == maxIndex) {
			found++;
			strIndex[0] = strIndex[1] + 1;
			strIndex[1] = (i == maxIndex) ? i + 1 : i;
		}
	}
	return found > index ? data.substring(strIndex[0], strIndex[1]) : "";
}

void MyBlueTooth::reset() {
	ProgramMode();
	Serial.println(F("AT+RESET"));
	delay(3000);
	ReceviMode();
}

String MyBlueTooth::getVersion() {
	ProgramMode();
	clearBuffer();
	Serial.println(F("AT+VERSION?"));
	delay(1000);
	String response = "";
	if (Serial.available() > 0) {
		response = Serial.readString();
	}
	ReceviMode();
	return response;
}







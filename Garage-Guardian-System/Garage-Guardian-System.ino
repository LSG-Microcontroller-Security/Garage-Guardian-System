/* Know Your SRAM

This little sketch prints on the serial monitor
the boundaries of .data and .bss memory areas,
of the Heap and the Stack and the amount of
free memory.

Main code from Leonardo Miliani:
www.leonardomiliani.com

freeRam() agorithm from JeeLabs:
http://jeelabs.org/2011/05/22/atmega-memory-use/

This code is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public
License as published by the Free Software Foundation; either
version 3.0 of the License, or (at your option) any later version.

This code is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

Reviewed on 26/03/2013

*/

// for arduino IDE


// for some MCUs (i.e. the ATmega2560) there's no definition for RAMSTART
#ifndef RAMSTART
extern int __data_start;
#endif

extern int __data_end;
// extern int __bss_start;
// extern int __bss_end;
extern int __heap_start;
extern int __brkval;
#if (defined(__AVR__))
#include <avr/pgmspace.h>
#else
#include <pgmspace.h>
#endif
// #include <MemoryFree.h>
// #include <pgmStrToRAM.h>
// #include <ChipTemp.h>

#include <mf_adapter_HardwareSerialAdapter.h>
#include <mf_repository_AvrMicroRepository.h>
#include <mf_repository_BlueToothRepository.h>
#include <BlueToothCommandsUtil.h>
#include <LSGEEpromRW.h>
#include <EEPROM.h>
#include <ActivityManager.h>
#include <TimeLib.h>
#include <SoftwareSerial.h>
<<<<<<< HEAD
#include <util/atomic.h>
=======
#include "GitVersion.h"
>>>>>>> feature/GGS-3-show-git-versions
char version[15] = "-G02 2.20-alfa";
ActivityManager* _delayForTemperature = new ActivityManager(2 * 60);
ActivityManager* _delayForVoltage = new ActivityManager(5 * 60);
//ActivityManager* _delayForFindPhone = new ActivityManager(30);
// ActivityManager* _delayForSignalStrength = new ActivityManager(30);
// ActivityManager* _delayForGetDataFromExternalDevice = new ActivityManager(30);
String _oldPassword = "";
String _newPassword = "";
const byte _addressStartBufTemperatureIsOn = 14;
const byte _addressStartBufTemperatureMax = 16;

const byte _addressStartBufPirSensorIsON = 19;

const byte _addressStartDeviceAddress = 21;

const byte _addressStartDeviceName = 33;

const byte _addressStartFindOutPhonesON = 48;

const byte _addressStartBTSleepIsON = 50;

const byte _addressStartFindMode = 65;

// GGS-2: the old offset at 92 overlapped the delay at 94.
const byte _addressOffSetTemperature = 140;
const byte BluetoothVersionAddress = 136;
const uint8_t DefaultBluetoothVersion = 2;
uint8_t bluetoothModuleVersion = DefaultBluetoothVersion;
const unsigned int DEFAULT_TEMPERATURE_OFFSET = 324;

const byte _addressDelayFindMe = 94;

const byte _addressExternalInterruptIsOn = 96;

const byte _addressStartDeviceAddress2 = 98;

const byte _addressStartDeviceName2 = 110;

uint8_t _isPIRSensorActivated = 0;

bool _isBlueLedDisable = false;

// GGS-1: ISR captures D3 transitions; alarm delivery stays in loop().
const unsigned long kTiltMinGapMs = 200UL;
const unsigned long kTiltMaxGapMs = 1000UL;
const unsigned long kTiltMinSpanMs = 2000UL;
const unsigned long kTiltWindowMs = 3000UL;
const uint8_t kTiltMinEdges = 5;
const unsigned long kDoorOpenConfirmMs = 2000UL;

volatile bool _isOnMotionDetect = false; // Qualified vibration, not a raw edge.
volatile bool externalMotionCaptureEnabled = false;
volatile bool doorContactLow = false;
volatile bool doorOpenNotified = false;
volatile unsigned long doorLowSince = 0;
volatile uint8_t tiltEdgeCount = 0;
volatile unsigned long tiltFirstEdge = 0;
volatile unsigned long tiltLastEdge = 0;

bool _isAlarmOn = true;

String _whatIsHappened = "";

uint8_t _isBTSleepON = 1;

uint8_t _isExternalInterruptOn = 0;

uint8_t _findOutPhonesMode = 0;

uint8_t _tempMax = 0;

uint8_t _delayFindMe = 1;

unsigned int _offSetTempValue = DEFAULT_TEMPERATURE_OFFSET;

// String _signalStrength;

String _deviceAddress = "";

String _deviceAddress2 = "";

String _deviceName = "";

String _deviceName2 = "";

float _voltageValue = 0;

float _voltageMinValue = 0;

unsigned long _millsStart = 0;

bool _isMasterMode = false;

unsigned long _pirSensorTime = 0;

unsigned long _timeForSetBTConfiguration = 0;

// String _apn = "";

bool _isPhoneDeviceDetected = false;

bool isBuzzerDisable = false;

// const int BUFSIZEPHONENUMBER = 11;
////char _bufPhoneNumber[BUFSIZEPHONENUMBER];
//
// const int BUFSIZEPHONENUMBERALTERANATIVE = 11;
////char _bufPhoneNumberAlternative[BUFSIZEPHONENUMBERALTERANATIVE];

// const int BUFSIZEPRECISION = 2;
// char _bufPrecisionNumber[BUFSIZEPRECISION];
//
const int BUFSIZETEMPERATUREISON = 2;

char _bufTemperatureIsOn[BUFSIZETEMPERATUREISON];

const int BUFSIZEPIRSENSORISON = 2;

char _bufPirSensorIsON[BUFSIZEPIRSENSORISON];

const int BUFSIZEFINDOUTPHONESON = 2;

char _bufFindOutPhonesON[BUFSIZEFINDOUTPHONESON];

const int BUFSIZETEMPERATUREMAX = 3;

char _bufTemperatureMax[BUFSIZETEMPERATUREMAX];

const int BUFSIZEDEVICEADDRESS = 13;

char _bufDeviceAddress[BUFSIZEDEVICEADDRESS];

char _bufDeviceAddress2[BUFSIZEDEVICEADDRESS];

const int BUFSIZEDEVICENAME = 15;

char _bufDeviceName[BUFSIZEDEVICENAME];

char _bufDeviceName2[BUFSIZEDEVICENAME];

const int BUFSIZEOFFSETTEMPERATURE = 5;

char _bufOffSetTemperature[BUFSIZEOFFSETTEMPERATURE];

const int BUFSIZEDELAYFINDME = 2;

char _bufDelayFindMe[BUFSIZEDELAYFINDME];

const int BUFSIZEEXTERNALINTERRUPTISON = 2;

char _bufExternalInterruptIsON[BUFSIZEEXTERNALINTERRUPTISON];

static const uint8_t buzzerPin = 9;

static const uint8_t voltagePin = A1;

static const uint8_t interruptExternalMotionPin = 3;

static const uint8_t relayPin = A4;

static const uint8_t pirSensor2Pin = A5;

static const uint8_t softwareSerialExternalDevicesTxPort = 12;

static const uint8_t softwareSerialExternalDevicesRxPort = 11;

static const uint8_t softwareSerialExternalDevicesPinAlarm = A2;

static const uint8_t bluetoothKeyPin = 10;

static const uint8_t bluetoothTransistorPin = 6;

static const byte _pin_powerLed = 13;

static const byte _pin_rxSIM900 = 7;

static const byte _pin_txSIM900 = 8;

SoftwareSerial softwareSerial(softwareSerialExternalDevicesRxPort, softwareSerialExternalDevicesTxPort);

bool _isTimeInitialize = false;

byte _doorState = 0;

HardwareSerialAdapter bluetoothSerialAdapter(Serial);
AvrMicroRepository bluetoothAvrRepository(
	bluetoothSerialAdapter,
	mf::commons::commonsLayer::AnalogRefMode::DEFAULT_m,
	5.0f);
BlueToothRepository btSerial(
	bluetoothAvrRepository,
	bluetoothKeyPin,
	bluetoothTransistorPin,
	38400,
	9600);

void bluetoothPrintln(const String& message) {
	btSerial.println(message.c_str());
}

void bluetoothPrintln(const char* message) {
	btSerial.println(message);
}


//using in arduino ide enviroment
//#define _DEBUG 
//#define _HARDWARE_CODE

void setup() {
	// Serial is shared with the Bluetooth module: keep it off during startup diagnostics.
	btSerial.turnOffBlueTooth();
	Serial.begin(9600);
	Serial.print(F("Firmware Git: "));
	Serial.println(F(GIT_VERSION));
	Serial.print(F("Libraries Git: "));
	if (GIT_LIBRARIES_VERSION[0] != '\0') {
		Serial.println(F(GIT_LIBRARIES_VERSION));
	} else {
		Serial.println(F("UNBUILT"));
	}
	Serial.flush();

	softwareSerial.begin(9600);

	inizializePins();

	digitalWrite(softwareSerialExternalDevicesPinAlarm, HIGH);

	inizializeInterrupts();

	btSerial.set_to_slave_mode();

#ifdef _DEBUG
	char currentPassword[5] = {};
	btSerial.get_current_password(currentPassword, sizeof(currentPassword));
	_oldPassword = currentPassword;
	Serial.print(F("\r\nPSW: "));
	Serial.println(_oldPassword);
	// get_current_password() enters program mode; restore slave/receive mode.
	btSerial.set_to_slave_mode();
#endif // _DEBUG

	initilizeEEPromData();

	if (_findOutPhonesMode != 0) {
		_isBTSleepON = 0;
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Find activated"), BlueToothCommandsUtil::Message));
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
	}

	btSerial.turnOnBlueTooth();

	_whatIsHappened = F("X");

	//pinMode(pirSensor2Pin, INPUT_PULLUP);

	blinkLed();

}

void loop() {
	//if (_findOutPhonesMode == 1 && _isMasterMode == false)
	//{
	//	//Serial.println(F("endBT"));
	//    btSerial.set_to_master_mode_v2();
	//	//btSerial.set_to_master_mode_v3();
	//	_isMasterMode = true;
	//	buzzerFunction(buzzerPin, 1000, 50);
	//	/*buzzerFunction(buzzerPin, 1200, 500);
	//	buzzerFunction(buzzerPin, 1400, 500);*/
	//}
	//isMyPhoneDetected();
	//return;
	while (!_isTimeInitialize) {
		String receivedMessage = "";
		digitalWrite(softwareSerialExternalDevicesPinAlarm, LOW);
		receivedMessage = getSerialMessageFromExternalDevice();
		// receivedMessage = "H1700";  using for test
		if (receivedMessage.startsWith("H")) {
			String hour = receivedMessage.substring(1, 3);
			String minute = (receivedMessage.substring(3, 5));

			setTime(hour.toInt(), minute.toInt(), 1, 1, 1, 2019);

#ifdef _DEBUG
			Serial.print(F("got dateTime: "));
			Serial.print(hour);
			Serial.print(":");
			Serial.println(minute);
#endif // _DEBUG

			_isTimeInitialize = true;

			digitalWrite(softwareSerialExternalDevicesPinAlarm, HIGH);

			//todo: rimettere 3UL * 60UL * 1000UL);
			_timeForSetBTConfiguration = millis() + (/*0.1F*/ 3UL * 60UL * 1000UL);

			buzzerFunction(buzzerPin, 1000, 500);

			buzzerFunction(buzzerPin, 1200, 500);

			buzzerFunction(buzzerPin, 1400, 500);

			// Serial.println(F("startBT"));
		}
	}

	if (!(_isOnMotionDetect)) {
		voltageActivity();
	}

	// disable data require.
	// On start to configure bluetooth parameters      ----- STOP CODE FOR BLUETOOTH CONFIGURATION
	if (millis() < _timeForSetBTConfiguration) {
		setExternalMotionCapture(false);
		blueToothConfigurationSystem();
		return;
	}

	////When hour was sent and bluetooth time is finished always turn on alarm
	_isAlarmOn = true;
	if (_findOutPhonesMode == 1 && _isMasterMode == false) {
		//Serial.println(F("endBT"));
		if (bluetoothModuleVersion == 3) {
			btSerial.set_to_master_mode_v3();
		} else {
			btSerial.set_to_master_mode_v2();
		}
		_isMasterMode = true;
		buzzerFunction(buzzerPin, 1000, 500);
		buzzerFunction(buzzerPin, 1200, 500);
		buzzerFunction(buzzerPin, 1400, 500);
	}
	// resetTimeAlarm();

	setExternalMotionCapture(_isAlarmOn && _isExternalInterruptOn);
	isMyPhoneDetected();

	isExternalInterruptMotionDetect();

	if (!(_isOnMotionDetect)) {
		internalTemperatureActivity();
	}

	if (!(_isOnMotionDetect)) {
		openGarageDoorWithPhone();
	}
}

String getSerialMessageFromExternalDevice() {
	String recevedMessage = "";
	if (softwareSerial.available() > 0) {
		recevedMessage = softwareSerial.readString();
		recevedMessage.trim();
	}
	return recevedMessage;
}

// The value is an ADC offset, stored as a zero-terminated decimal string.
bool parseTemperatureOffset(const char* text, unsigned int& result) {
	if (*text == '\0') return false;
	unsigned int value = 0;
	for (; *text != '\0'; ++text) {
		if (*text < '0' || *text > '9') return false;
		value = value * 10U + (*text - '0');
		if (value > 1023U) return false;
	}
	if (value == 0) return false;
	result = value;
	return true;
}

// Check the whole slot before writing any byte, including the terminator.
bool updateConfigurationText(int address, size_t capacity, const String& value) {
	const size_t length = value.length();
	if (address < 0 || length >= capacity ||
		static_cast<size_t>(address) + capacity > static_cast<size_t>(EEPROM.length())) {
		return false;
	}
	for (size_t j = 0; j < length; ++j) {
		EEPROM.update(address + j, static_cast<uint8_t>(value[j]));
	}
	EEPROM.update(address + length, 0);
	return true;
}

void initilizeEEPromData() {
	LSG_EEpromRW* eepromRW = new LSG_EEpromRW();

#ifdef _HARDWARE_CODE  
	char hardware_code[4] = {};
	eepromRW->eeprom_read_string(500, hardware_code, 4);
	Serial.print(F("\r\nhardware_code: ")); Serial.println(hardware_code);
#endif 

	eepromRW->eeprom_read_string(_addressStartFindOutPhonesON, _bufFindOutPhonesON, BUFSIZEFINDOUTPHONESON);
	_findOutPhonesMode = atoi(&_bufFindOutPhonesON[0]);

	eepromRW->eeprom_read_string(_addressStartBufPirSensorIsON, _bufPirSensorIsON, BUFSIZEPIRSENSORISON);
	_isPIRSensorActivated = atoi(&_bufPirSensorIsON[0]);

	eepromRW->eeprom_read_string(_addressStartBufTemperatureMax, _bufTemperatureMax, BUFSIZETEMPERATUREMAX);
	_tempMax = atoi(_bufTemperatureMax);

	eepromRW->eeprom_read_string(_addressStartDeviceAddress, _bufDeviceAddress, BUFSIZEDEVICEADDRESS);
	_deviceAddress = "1887,40,d33d50";//"DC" + String(_bufDeviceAddress);

	eepromRW->eeprom_read_string(_addressStartDeviceName, _bufDeviceName, BUFSIZEDEVICENAME);
	_deviceName = "Redmi9A";//String(_bufDeviceName);

	eepromRW->eeprom_read_string(_addressStartDeviceAddress2, _bufDeviceAddress2, BUFSIZEDEVICEADDRESS);
	_deviceAddress2 = String(_bufDeviceAddress2);

	eepromRW->eeprom_read_string(_addressStartDeviceName2, _bufDeviceName2, BUFSIZEDEVICENAME);
	_deviceName2 = String(_bufDeviceName2);

	// Reject an erased or unterminated slot; don't import the overlapping legacy field.
	bool offsetTerminated = false;
	for (size_t j = 0; j < sizeof(_bufOffSetTemperature); ++j) {
		_bufOffSetTemperature[j] = static_cast<char>(EEPROM.read(_addressOffSetTemperature + j));
		if (_bufOffSetTemperature[j] == '\0') {
			offsetTerminated = true;
			break;
		}
	}
	_offSetTempValue = DEFAULT_TEMPERATURE_OFFSET;
	if (offsetTerminated) {
		parseTemperatureOffset(_bufOffSetTemperature, _offSetTempValue);
	}

	eepromRW->eeprom_read_string(_addressDelayFindMe, _bufDelayFindMe, BUFSIZEDELAYFINDME);
	_delayFindMe = atoi(_bufDelayFindMe);

	eepromRW->eeprom_read_string(_addressExternalInterruptIsOn, _bufExternalInterruptIsON, BUFSIZEEXTERNALINTERRUPTISON);
	_isExternalInterruptOn = atoi(&_bufExternalInterruptIsON[0]);

	// V2 matches the original Garage behavior and is the fallback on erased EEPROM.
	bluetoothModuleVersion = EEPROM.read(BluetoothVersionAddress) == 3 ? 3 : DefaultBluetoothVersion;

	delete (eepromRW);
}

void inizializePins() {
	pinMode(relayPin, OUTPUT);
	digitalWrite(relayPin, LOW);
	pinMode(_pin_powerLed, OUTPUT);
	pinMode(buzzerPin, OUTPUT);
	pinMode(softwareSerialExternalDevicesPinAlarm, OUTPUT);
}

void inizializeInterrupts() {
	// Track both edges for uninterrupted LOW, but count only RISING for tilt.
	attachInterrupt(digitalPinToInterrupt(interruptExternalMotionPin), motionTiltExternalInterrupt, CHANGE);
}

void setExternalMotionCapture(bool enabled) {
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		if (enabled != externalMotionCaptureEnabled) {
			_isOnMotionDetect = false;
			tiltEdgeCount = 0;
			doorOpenNotified = false;
			doorContactLow = enabled && digitalRead(interruptExternalMotionPin) == LOW;
			doorLowSince = millis();
			externalMotionCaptureEnabled = enabled;
		}
	}
}

void motionTiltExternalInterrupt() {
	if (!externalMotionCaptureEnabled) {
		return;
	}

	const unsigned long now = millis();
	const bool low = digitalRead(interruptExternalMotionPin) == LOW;
	if (low == doorContactLow) {
		return;
	}
	doorContactLow = low;
	if (low) {
		doorLowSince = now;
		return;
	}

	// HIGH is a closure. Rearm the sustained-opening alarm and evaluate tilt.
	doorOpenNotified = false;
	const unsigned long gap = now - tiltLastEdge;
	const unsigned long span = now - tiltFirstEdge;
	if (tiltEdgeCount == 0 || gap > kTiltMaxGapMs || span > kTiltWindowMs) {
		tiltFirstEdge = now;
		tiltLastEdge = now;
		tiltEdgeCount = 1;
		return;
	}
	if (gap < kTiltMinGapMs) {
		return;
	}
	tiltLastEdge = now;
	++tiltEdgeCount;
	if (tiltEdgeCount >= kTiltMinEdges && span >= kTiltMinSpanMs) {
		_isOnMotionDetect = true;
		tiltEdgeCount = 0;
	}
}
unsigned long delayTimeForPhoneDeviceDetected = 0;
bool isMyPhoneDetected() {


	_isPhoneDeviceDetected = false;

	if (millis() > _timeForSetBTConfiguration) {
		for (uint8_t i = 0; i < _delayFindMe; i++) {
			_isPhoneDeviceDetected = btSerial.is_device_detected(_deviceAddress.c_str(), _deviceName.c_str());

			/*if (_isPhoneDeviceDetected) { break; }*/

			if (_isPhoneDeviceDetected) {
				blinkLed();
				delayTimeForPhoneDeviceDetected = millis() + (60000 * 5);
				return true;
			}
			/*if (_findOutPhonesMode == 1)
			{
				_deviceAddress2.trim();
				_deviceName2.trim();
				if (_deviceAddress2.length() > 1 && _deviceName2.length() > 1) {
					_isPhoneDeviceDetected = btSerial.is_device_detected(_deviceAddress2.c_str(), _deviceName2.c_str());
					if (_isPhoneDeviceDetected) { break; };
				}
			}*/
		}

		/*	if (_isPhoneDeviceDetected)
			{
				blinkLed();
			}
			return _isPhoneDeviceDetected;*/
	}
	return false;
}


void isExternalInterruptMotionDetect() {
	if (!_isAlarmOn || !_isExternalInterruptOn) {
		setExternalMotionCapture(false);
		return;
	}

	bool vibration;
	bool doorOpen;
	bool notify;
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
		const unsigned long now = millis();
		vibration = _isOnMotionDetect;
		_isOnMotionDetect = false;
		// Check the pin too: a pending closure interrupt must not trigger an alarm.
		const bool stillLow = doorContactLow && digitalRead(interruptExternalMotionPin) == LOW;
		doorOpen = stillLow && !doorOpenNotified && now - doorLowSince >= kDoorOpenConfirmMs;
		notify = (vibration || doorOpen) && !_isPhoneDeviceDetected &&
			now >= delayTimeForPhoneDeviceDetected;
		if (notify && stillLow) {
			// A vibration alert during an open contact also counts as its one alert.
			doorOpenNotified = true;
		}
	}
	if (!vibration && !doorOpen) {
		return;
	}

#ifdef _DEBUG
	Serial.println(F("motion detect"));
#endif
	_whatIsHappened = F("M");
	if (notify) {
		blinkLed();
		sendMessageToComunicatorDevice(F("M01N"));
	}
}

// void turnOnBlueToothAndSetTurnOffTimer(bool isFromSMS)
//{

//	//Essenziale tutta la trafila di istruzioni altrimenti non si riattiva bluetooth
//	Serial.flush();
//	btSerial.set_to_slave_mode();
//	//// Receive mode is entered by set_to_slave_mode().
//	//btSerial.turnOnBlueTooth();
//	if (_findOutPhonesMode == 0 || isFromSMS)
//	{
//		// Receive mode is entered by set_to_slave_mode().
//		btSerial.turnOnBlueTooth();
//		//_timeToTurnOfBTAfterPowerOn = millis() + 300000;
//		_timeForSetBTConfiguration = millis() + 120000;
//	}
//	_isMasterMode = false;
// }

void blinkLed() {
	if (_isBlueLedDisable) {
		return;
	}
	pinMode(_pin_powerLed, OUTPUT);
	for (uint8_t i = 0; i < 3; i++) {
		digitalWrite(_pin_powerLed, HIGH);
		delay(50);
		digitalWrite(_pin_powerLed, LOW);
		delay(50);
	}
}

String splitStringIndex(String data, char separator, int index) {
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

String calculateBatteryLevel(float batteryLevel)

{
	if (batteryLevel <= 3.25)
		return F("[    ]+");
	if (batteryLevel <= 3.30)
		return F("[|   ]+");
	if (batteryLevel <= 3.40)
		return F("[||  ]+");
	if (batteryLevel <= 3.60)
		return F("[||| ]+");
	if (batteryLevel <= 5.50)
		return F("[||||]+");
}

void loadMainMenu() {
	char* alarmStatus = new char[15];

	if (_isAlarmOn) {
		String(F("Alarm ON")).toCharArray(alarmStatus, 15);
	}
	else {
		String(F("Alarm OFF")).toCharArray(alarmStatus, 15);
	}

	char result[30]; // array to hold the result.

	strcpy(result, alarmStatus); // copy string one into the result.
	strcat(result, version);	 // append string two to the result.

	// ChipTemp* chipTemp = new ChipTemp();
	int internalTemperature = getTemp(); // chipTemp->celsius();
	/*delete (chipTemp);*/
	delete (alarmStatus);

	String battery = calculateBatteryLevel(_voltageValue);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(result, BlueToothCommandsUtil::Title));

	// char* commandString = new char[15];

	// String(F("Configuration")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Configuration"), BlueToothCommandsUtil::Menu, F("001")));

	// String(F("Security")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Security"), BlueToothCommandsUtil::Menu, F("004")));

	if (!_isAlarmOn) {
		// String(F("Alarm On")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm On"), BlueToothCommandsUtil::Command, F("002")));
	}
	else {
		// String(F("Alarm OFF")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm OFF"), BlueToothCommandsUtil::Command, F("003")));
	}

	// String(F("Temp.:")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Temp.:" + String(internalTemperature), BlueToothCommandsUtil::Info));

	/*bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Batt.value:" + String(_voltageValue), BlueToothCommandsUtil::Info));*/

	// String(F("Batt.level:")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Batt.level:" + battery, BlueToothCommandsUtil::Info));

	// String(F("WhatzUp:")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("WhatzUp:" + _whatIsHappened, BlueToothCommandsUtil::Info));

	String hours = String(hour());

	String minutes = String(minute());

	if (hour() < 10) {
		hours = "0" + String(hour());
	}

	if (minute() < 10) {
		minutes = "0" + String(minute());
	}

	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Time:" + hours + ":" + String(minutes), BlueToothCommandsUtil::Info));

	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
	btSerial.flush();
	// delete(commandString);
}

void loadConfigurationMenu() {
	// char* commandString = new char[15];
	// String(F("Configuration")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Configuration"), BlueToothCommandsUtil::Title));
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("TempMax:" + String(_tempMax), BlueToothCommandsUtil::Data, F("004")));
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("OffSetTemp:" + String(_offSetTempValue), BlueToothCommandsUtil::Data, F("095")));

	if (_findOutPhonesMode != 2) {
		// String(F("PIR status:")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("PIR status:" + String(_isPIRSensorActivated), BlueToothCommandsUtil::Data, F("005")));
	}

	if (_findOutPhonesMode != 0) {
		// String(F("Addr:")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Addr:" + _deviceAddress, BlueToothCommandsUtil::Data, F("010")));

		// String(F("Name:")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Name:" + _deviceName, BlueToothCommandsUtil::Data, F("011")));

		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Addr2:" + _deviceAddress2, BlueToothCommandsUtil::Data, F("015")));

		// String(F("Name:")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Name2:" + _deviceName2, BlueToothCommandsUtil::Data, F("016")));

		// String(F("FindTime.:")).toCharArray(commandString, 15);
		bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("FindLoop:" + String(_delayFindMe), BlueToothCommandsUtil::Data, F("094")));
	}

	// String(F("Find phone:")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("FindMode:" + String(_findOutPhonesMode), BlueToothCommandsUtil::Data, F("012")));

	// String(F("Ext.Int:")).toCharArray(commandString, 15);
	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor("Ext.Int:" + String(_isExternalInterruptOn), BlueToothCommandsUtil::Data, F("013")));

	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
	// delete(commandString);
}

void blueToothConfigurationSystem() {
	String _bluetoothData = "";
	if (btSerial.available()) {
		char bluetoothBuffer[64] = {};
		if (btSerial.readString(bluetoothBuffer, sizeof(bluetoothBuffer)) == 0) {
			return;
		}
		_bluetoothData = bluetoothBuffer;
		// BluetoothData.trim();

		// ROOT: Main
#pragma region Main Menu-#0
		if (_bluetoothData.indexOf(F("#0")) > -1) {
			loadMainMenu();
		}

#pragma region Commands

		if (_bluetoothData.indexOf(F("C002")) > -1) {
			// do something
			// digitalWrite(_pin_powerLed, HIGH);
			_isAlarmOn = true;
			_isOnMotionDetect = false;
			_timeForSetBTConfiguration = 0;
			// bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Portable Alarm ON"), BlueToothCommandsUtil::Title));
			/*	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm ON"), BlueToothCommandsUtil::Message));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));*/
			loadMainMenu();
		}

		if (_bluetoothData.indexOf(F("C003")) > -1) {
			// do something
			_isAlarmOn = false;

			// digitalWrite(_pin_powerLed, LOW);
			// bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Portable Alarm OFF"), BlueToothCommandsUtil::Title));
			/*	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm OFF"), BlueToothCommandsUtil::Message));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));*/
			loadMainMenu();
		}
#pragma endregion

#pragma region Data

#pragma endregion

#pragma endregion

		// ROOT Main/Configuration
#pragma region Configuration Menu-#M001
		if (_bluetoothData.indexOf(F("M001")) > -1) {
			loadConfigurationMenu();
		}
#pragma region Commands

#pragma endregion

#pragma region Data

		// if (_bluetoothData.indexOf(F("D097")) > -1)
		//{
		//	String splitString = splitStringIndex(_bluetoothData, ';', 1);
		//	if (isValidNumber(splitString))
		//	{
		//		/*const int BUFSIZEFINDMODE = 2;
		//		char _bufFindMode[BUFSIZEFINDMODE];*/

		//		splitString.toCharArray(_bufFindMode, BUFSIZEFINDMODE);
		//		eepromRW->eeprom_write_string(_addressStartFindMode, _bufFindMode);
		//		_findMode = atoi(&_bufFindMode[0]);
		//	}
		//	updateCommand();
		//	/*bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("FindMode updated"), BlueToothCommandsUtil::Message));
		//	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));*/
		//}

		if (_bluetoothData.indexOf(F("D094")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (splitString.length() == 1 && isDigit(splitString[0]) &&
				updateConfigurationText(_addressDelayFindMe, sizeof(_bufDelayFindMe), splitString)) {
				_delayFindMe = splitString[0] - '0';
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D095")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			unsigned int offset;
			if (splitString.length() < sizeof(_bufOffSetTemperature) &&
				parseTemperatureOffset(splitString.c_str(), offset) &&
				updateConfigurationText(_addressOffSetTemperature, sizeof(_bufOffSetTemperature), splitString)) {
				_offSetTempValue = offset;
			}
			loadConfigurationMenu();
		}

		// if (_bluetoothData.indexOf(F("D096")) > -1)
		//{
		//	String splitString = splitStringIndex(_bluetoothData, ';', 1);
		//	/*if (isValidNumber(splitString))
		//	{*/
		//	/*const int BUFSIZEPHONENUMBERALTERNATIVE = 11;
		//	char _bufPhoneNumberAlternative[BUFSIZEPHONENUMBERALTERNATIVE];*/

		//	splitString.toCharArray(_bufApn, BUFSIZEAPN);
		//	eepromRW->eeprom_write_string(_addressApn, _bufApn);
		//	_apn = splitString;
		//	//}
		//	loadConfigurationMenu();
		//}

		// if (_bluetoothData.indexOf(F("D002")) > -1)
		//{
		//	String splitString = splitStringIndex(_bluetoothData, ';', 1);
		//	if (isValidNumber(splitString))
		//	{
		//		/*char _bufPrecisionNumber[2];*/
		//		splitString.toCharArray(_bufPrecisionNumber, 2);
		//		eepromRW->eeprom_write_string(12, _bufPrecisionNumber);
		//		_precision = atoi(&_bufPrecisionNumber[0]);
		//		_sensitivityAlarm = 2000 + ((_precision) * 500);
		//	}
		//	loadConfigurationMenu();
		// }

		// if (_bluetoothData.indexOf(F("D003")) > -1)
		//{
		//	String splitString = splitStringIndex(_bluetoothData, ';', 1);
		//	if (isValidNumber(splitString))
		//	{
		//		/*const int BUFSIZETEMPERATUREISON = 2;
		//		char _bufTemperatureIsOn[BUFSIZETEMPERATUREISON];*/

		//		splitString.toCharArray(_bufTemperatureIsOn, BUFSIZETEMPERATUREISON);
		//		eepromRW->eeprom_write_string(14, _bufTemperatureIsOn);
		//		_isTemperatureCheckOn = atoi(&_bufTemperatureIsOn[0]);
		//	}
		//	updateCommand();
		//}

		// if (_bluetoothData.indexOf(F("D033")) > -1)
		//{
		//	String splitString = splitStringIndex(_bluetoothData, ';', 1);
		//	if (isValidNumber(splitString))
		//	{
		//		/*const int BUFSIZEBTSLEEPISON = 2;
		//		char _bufBTSleepIsON[BUFSIZEBTSLEEPISON];*/

		//		splitString.toCharArray(_bufBTSleepIsON, BUFSIZEBTSLEEPISON);
		//		eepromRW->eeprom_write_string(_addressStartBTSleepIsON, _bufBTSleepIsON);
		//		_isBTSleepON = atoi(&_bufBTSleepIsON[0]);
		//	}
		//	updateCommand();
		//	/*bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("BTSleep updated"), BlueToothCommandsUtil::Message));
		//	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));*/
		//}

		if (_bluetoothData.indexOf(F("D004")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (isValidNumber(splitString) &&
				updateConfigurationText(_addressStartBufTemperatureMax, sizeof(_bufTemperatureMax), splitString)) {
				_tempMax = atoi(splitString.c_str());
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D005")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if ((splitString == "0" || splitString == "1") &&
				updateConfigurationText(_addressStartBufPirSensorIsON, sizeof(_bufPirSensorIsON), splitString)) {
				_isPIRSensorActivated = atoi(splitString.c_str());
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D010")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (isValidNumber(splitString) &&
				updateConfigurationText(_addressStartDeviceAddress, _addressStartDeviceName - _addressStartDeviceAddress, splitString)) {
				_deviceAddress = splitString;
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D011")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (isValidNumber(splitString) &&
				updateConfigurationText(_addressStartDeviceName, sizeof(_bufDeviceName), splitString)) {
				_deviceName = splitString;
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D015")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (isValidNumber(splitString) &&
				updateConfigurationText(_addressStartDeviceAddress2, _addressStartDeviceName2 - _addressStartDeviceAddress2, splitString)) {
				_deviceAddress2 = splitString;
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D016")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if (isValidNumber(splitString) &&
				updateConfigurationText(_addressStartDeviceName2, sizeof(_bufDeviceName2), splitString)) {
				_deviceName2 = splitString;
			}
			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D012")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if ((splitString == "0" || splitString == "1" || splitString == "2") &&
				updateConfigurationText(_addressStartFindOutPhonesON, sizeof(_bufFindOutPhonesON), splitString)) {
				_findOutPhonesMode = atoi(splitString.c_str());
				if (_findOutPhonesMode != 0) {
					_isBTSleepON = 0;
					if (_findOutPhonesMode == 2) {
						_isPIRSensorActivated = 0;
					}
				}
				else {
					/*const int BUFSIZEBTSLEEPISON = 2;
					char _bufBTSleepIsON[BUFSIZEBTSLEEPISON];*/
					/*eepromRW->eeprom_read_string(_addressStartBTSleepIsON, _bufBTSleepIsON, BUFSIZEBTSLEEPISON);
					_isBTSleepON = atoi(&_bufBTSleepIsON[0]);*/

					_isBTSleepON = 1;
				}
			}

			loadConfigurationMenu();
		}

		if (_bluetoothData.indexOf(F("D013")) > -1) {
			String splitString = splitStringIndex(_bluetoothData, ';', 1);
			if ((splitString == "0" || splitString == "1") &&
				updateConfigurationText(_addressExternalInterruptIsOn, sizeof(_bufExternalInterruptIsON), splitString)) {
				_isExternalInterruptOn = atoi(splitString.c_str());
			}
			loadConfigurationMenu();
		}

#pragma endregion

#pragma Configuration Menu endregion

#pragma region Security-M004
		if (_bluetoothData.indexOf(F("M004")) > -1) {
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Security"), BlueToothCommandsUtil::Title));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw.:"), BlueToothCommandsUtil::Menu, F("005")));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change name:"), BlueToothCommandsUtil::Menu, F("006")));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
		}
#pragma region Menu
		if (_bluetoothData.indexOf(F("M005")) > -1) {
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Insert old passw.:"), BlueToothCommandsUtil::Data, F("006")));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
		}

		if (_bluetoothData.indexOf(F("M006")) > -1) {
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Insert name:"), BlueToothCommandsUtil::Data, F("007")));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
		}
#pragma endregion

#pragma region Commands

#pragma endregion

#pragma region Data
		if (_bluetoothData.indexOf(F("D006")) > -1) {
			String confirmedOldPassword = splitStringIndex(_bluetoothData, ';', 1);

			if (_oldPassword == confirmedOldPassword) {
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Insert new passw:"), BlueToothCommandsUtil::Data, F("008")));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
			}
			else {
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Wrong passw:"), BlueToothCommandsUtil::Message));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
			}
		}

		if (_bluetoothData.indexOf(F("D008")) > -1) {
			_newPassword = splitStringIndex(_bluetoothData, ';', 1);
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Confirm pass:"), BlueToothCommandsUtil::Data, F("009")));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
		}

		if (_bluetoothData.indexOf(F("D009")) > -1) {
			if (_newPassword == splitStringIndex(_bluetoothData, ';', 1)) {
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("changed:"), BlueToothCommandsUtil::Message));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
				delay(2000);
				btSerial.set_password(_newPassword.c_str());
				btSerial.set_to_slave_mode();
				_oldPassword = _newPassword;
			}

			else {
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("passw. doesn't match"), BlueToothCommandsUtil::Message));
				bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
				bluetoothPrintln("D006");
			}
		}

		if (_bluetoothData.indexOf(F("D007")) > -1) {
			String btName = splitStringIndex(_bluetoothData, ';', 1);

			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Change passw."), BlueToothCommandsUtil::Title));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("changed:"), BlueToothCommandsUtil::Message));
			bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(BlueToothCommandsUtil::EndTrasmission));
			delay(2000);
			btSerial.set_name(btName.c_str());
			btSerial.set_to_slave_mode();
		}

#pragma endregion

#pragma endregion

		delay(100);
	}
}

boolean isValidNumber(String str) {
	for (byte i = 0; i < str.length(); i++) {
		if (isDigit(str.charAt(i)))
			return true;
	}
	return false;
}

unsigned long deltaTimeForOpenTheDoor = 0;

void openGarageDoorWithPhone() {
	if (isGarageDoorClosed() && _doorState == 1) {
		if (deltaTimeForOpenTheDoor == 0) {
			deltaTimeForOpenTheDoor = millis();
			// Serial.println("Attesa per riapertura garage");
		}
		if ((millis() - deltaTimeForOpenTheDoor) > 45000) {
			// Serial.println("Garage pronto per riapertura");
			_doorState = 0;
			deltaTimeForOpenTheDoor = 0;
		}
	}
	if (/*_isPIRSensorActivated &&*/ _isAlarmOn) {
		/*	if (isThereSomeOneInFrontOfGarage())
			{*/
			/*Serial.println("isThereSomeOneInFrontOfGarage");*/

			// isMyPhoneDetected();

		_whatIsHappened = F("P");

		if (_findOutPhonesMode == 1 && _isPhoneDeviceDetected && isGarageDoorClosed() && _doorState == 0) {
			blinkLed();
			buzzerFunction(buzzerPin, 100, 1000);
			//Serial.println(F("Apertura garage"));
			_doorState = 1;
			// Aggiungere codice che gestisce interrupt pin aperto.
			reedRelaySensorActivity(relayPin);
			delay(60000);
		}
		/*else if ((isAM() && hour() < 6) && !_isPhoneDeviceDetected)
		{
			blinkLed();
			String message = "P01N";
			sendMessageToComunicatorDevice(message);
		}*/

		//}
	}
}

bool isThereSomeOneInFrontOfGarage() {
	return digitalRead(pirSensor2Pin);
}

bool isGarageDoorClosed() {
	return digitalRead(interruptExternalMotionPin);
}

void reedRelaySensorActivity(uint8_t pin) {
	digitalWrite(pin, HIGH);
	delay(1000);
	digitalWrite(pin, LOW);
}

void internalTemperatureActivity() {
	if (_delayForTemperature->IsDelayTimeFinished(true)) {
		/*if (_isTemperatureCheckOn == 0) return;*/

		/*ChipTemp* chipTemp = new ChipTemp();*/

		if ((uint8_t)getTemp() > _tempMax) {
			_whatIsHappened = F("T");
			String message = "TINN" + String((uint8_t)getTemp());
			sendMessageToComunicatorDevice(message);
		}
		/*delete chipTemp;*/
	}
}

void voltageActivity() {
	if (_delayForVoltage->IsDelayTimeFinished(true)) {
		// Serial.println(analogRead(voltagePin));
		_voltageValue = (5.1 / 1024.00) * analogRead(voltagePin);
		// Serial.println(_voltageValue);
		_voltageMinValue = 3.25;
		if (_voltageValue < _voltageMinValue) {
			_whatIsHappened = F("V");

			String message = "V01N" + String(_voltageValue);
			sendMessageToComunicatorDevice(message);
		}
	}
}

void activateFunctionAlarm() {
	//_timeToTurnOfBTAfterPowerOn = 0;
	_timeForSetBTConfiguration = 0;
	//_isDisableCall = false;
	_isAlarmOn = true;
	// callSim900();
}

double getTemp(void) {
	unsigned int wADC;
	double t;

	// The internal temperature has to be used
	// with the internal reference of 1.1V.
	// Channel 8 can not be selected with
	// the analogRead function yet.

	// Set the internal reference and mux.
	ADMUX = (_BV(REFS1) | _BV(REFS0) | _BV(MUX3));
	ADCSRA |= _BV(ADEN); // enable the ADC

	delay(20); // wait for voltages to become stable.

	ADCSRA |= _BV(ADSC); // Start the ADC

	// Detect end-of-conversion
	while (bit_is_set(ADCSRA, ADSC))
		;

	// Reading register "ADCW" takes care of how to read ADCL and ADCH.
	wADC = ADCW;

	// The offset of 324.31 could be wrong. It is just an indication.
	t = (wADC - _offSetTempValue) / 1.22;

	// The returned temperature is in degrees Celsius.
	return (t);
}

// unsigned int offSetTempValue(double externalTemperature)
//{
//	unsigned int wADC;
//	double t;
//	// The internal temperature has to be used
//	// with the internal reference of 1.1V.
//	// Channel 8 can not be selected with
//	// the analogRead function yet.
//
//	// Set the internal reference and mux.
//	ADMUX = (_BV(REFS1) | _BV(REFS0) | _BV(MUX3));
//	ADCSRA |= _BV(ADEN);  // enable the ADC
//
//	delay(20);            // wait for voltages to become stable.
//
//	ADCSRA |= _BV(ADSC);  // Start the ADC
//
//						  // Detect end-of-conversion
//	while (bit_is_set(ADCSRA, ADSC));
//
//	// Reading register "ADCW" takes care of how to read ADCL and ADCH.
//	wADC = ADCW;
//
//	// The offset of 324.31 could be wrong. It is just an indication.
//	//t = (wADC - _offSetTempValue) / 1.22;
//
//	// The returned temperature is in degrees Celsius.
//	return (-(externalTemperature * 1.22) + wADC);
// }

// print function
// void serialPrint(String tempString, int tempData) {
//	Serial.print(tempString);
//	Serial.print(tempData, DEC);
//	Serial.print(" $");
//	Serial.println(tempData, HEX);
// }

// computes the free memory (from JeeLabs)
int freeRam() {
	int v;
	return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

void sendMessageToComunicatorDevice(String message) {
	if ((millis() < delayTimeForPhoneDeviceDetected)) {
		return;
	}
	delayTimeForPhoneDeviceDetected = 0;

	digitalWrite(softwareSerialExternalDevicesPinAlarm, LOW);
	bool isMessageReceived = false;
	delay(1000);
	while (!isMessageReceived) {
		if (softwareSerial.available() > 0) {
			String messageReceived = softwareSerial.readString();

			if (messageReceived.startsWith("H")) {
				// Serial.print(F("Trasm: ")); Serial.println(message);
				softwareSerial.print(message);
				softwareSerial.print("*");
				isMessageReceived = true;
			}
		}
	}
	digitalWrite(softwareSerialExternalDevicesPinAlarm, HIGH);
}

void buzzerFunction(byte buzzerPin, int frequency, int time) {
	if (isBuzzerDisable)
		return;
	tone(buzzerPin, frequency, time);
	delay(time * 2);
}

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

#include <mf_adapter_HardwareSerialAdapter.h>
#include <mf_repository_AvrMicroRepository.h>
#include <mf_repository_BlueToothRepository.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <LSGEEpromRW.h>
#include <EEPROM.h>
#include <ActivityManager.h>
#include <TimeLib.h>
#include <SoftwareSerial.h>
#include <util/atomic.h>
#include "GitVersion.h"
ActivityManager _delayForVoltage(5 * 60);
//ActivityManager* _delayForFindPhone = new ActivityManager(30);
// ActivityManager* _delayForSignalStrength = new ActivityManager(30);
// ActivityManager* _delayForGetDataFromExternalDevice = new ActivityManager(30);
// Keep the Bluetooth payload limit used by the existing firmware.
constexpr size_t kBluetoothFrameSize = 64;
constexpr size_t kCommunicatorFrameSize = 64;
char _oldPassword[kBluetoothFrameSize] = {};
char _newPassword[kBluetoothFrameSize] = {};
const byte _addressStartBufPirSensorIsON = 19;

const byte _addressStartDeviceAddress = 21;

const byte _addressStartDeviceName = 33;

const byte _addressStartFindOutPhonesON = 48;

const byte _addressStartBTSleepIsON = 50;

const byte _addressStartFindMode = 65;

const byte BluetoothVersionAddress = 136;
const uint8_t DefaultBluetoothVersion = 2;
uint8_t bluetoothModuleVersion = DefaultBluetoothVersion;

const byte _addressDelayFindMe = 94;

const byte _addressExternalInterruptIsOn = 96;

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
char _whatIsHappened = '\0';
uint8_t _isBTSleepON = 1;
uint8_t _isExternalInterruptOn = 0;
uint8_t _findOutPhonesMode = 0;
uint8_t _delayFindMe = 1;
// String _signalStrength;
char _deviceAddress[16] = {};

char _deviceName[15] = {};

float _voltageValue = 0;

float _voltageMinValue = 0;

unsigned long _millsStart = 0;

bool _isMasterMode = false;

unsigned long _pirSensorTime = 0;

unsigned long _timeForSetBTConfiguration = 0;

// String _apn = "";

bool _isPhoneDeviceDetected = false;

bool isBuzzerDisable = false;

const int BUFSIZEPIRSENSORISON = 2;

char _bufPirSensorIsON[BUFSIZEPIRSENSORISON];

const int BUFSIZEFINDOUTPHONESON = 2;

char _bufFindOutPhonesON[BUFSIZEFINDOUTPHONESON];

const int BUFSIZEDEVICEADDRESS = 13;

char _bufDeviceAddress[BUFSIZEDEVICEADDRESS];

const int BUFSIZEDEVICENAME = 15;

char _bufDeviceName[BUFSIZEDEVICENAME];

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

// The Bluetooth repository uses this same HardwareSerial port.
// Emit the existing payload and suffix without allocating a joined string.
void bluetoothFrame(const __FlashStringHelper* text, const __FlashStringHelper* suffix) {
	Serial.print(text);
	Serial.println(suffix);
}

void bluetoothTextField(const __FlashStringHelper* prefix, const char* text,
	const __FlashStringHelper* suffix) {
	Serial.print(prefix);
	Serial.print(text);
	Serial.println(suffix);
}

void bluetoothNumberField(const __FlashStringHelper* prefix, uint8_t value,
	const __FlashStringHelper* suffix) {
	Serial.print(prefix);
	Serial.print(value);
	Serial.println(suffix);
}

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
	strcpy(_oldPassword, currentPassword);
	Serial.print(F("\r\nPSW: "));
	Serial.println(_oldPassword);
	// get_current_password() enters program mode; restore slave/receive mode.
	btSerial.set_to_slave_mode();
#endif // _DEBUG

	initilizeEEPromData();

	if (_findOutPhonesMode != 0) {
		_isBTSleepON = 0;
		bluetoothFrame(F("Find activated"), F(";MES"));
		Serial.println(F(";E"));
	}

	btSerial.turnOnBlueTooth();

	_whatIsHappened = 'X';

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
		char receivedMessage[kCommunicatorFrameSize];
		digitalWrite(softwareSerialExternalDevicesPinAlarm, LOW);
		if (readCommunicatorFrame(receivedMessage, sizeof(receivedMessage), true) &&
			receivedMessage[0] == 'H') {
			const size_t length = strlen(receivedMessage);
			const char hour[3] = { length > 1 ? receivedMessage[1] : '\0',
				length > 2 ? receivedMessage[2] : '\0', '\0' };
			const char minute[3] = { length > 3 ? receivedMessage[3] : '\0',
				length > 4 ? receivedMessage[4] : '\0', '\0' };
			setTime(atoi(hour), atoi(minute), 1, 1, 1, 2019);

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
		openGarageDoorWithPhone();
	}
}

// Match Stream's inter-byte timeout; drain overlong input without
// passing its truncated prefix to the command or handshake logic.
bool readCommunicatorFrame(char* frame, size_t capacity, bool trim) {
	if (softwareSerial.available() <= 0) return false;
	size_t length = 0;
	bool valid = true;
	const unsigned long timeout = softwareSerial.getTimeout();
	unsigned long lastByte = millis();

	do {
		const int c = softwareSerial.read();
		if (c < 0) continue;
		lastByte = millis();
		if (c == 0 || length == capacity - 1) {
			valid = false;
		} else {
			frame[length++] = static_cast<char>(c);
		}
	} while (millis() - lastByte < timeout);

	if (!valid || length == 0) return false;
	frame[length] = '\0';
	if (trim) {
		size_t start = 0;
		while (start < length && isspace(static_cast<unsigned char>(frame[start]))) ++start;
		while (length > start && isspace(static_cast<unsigned char>(frame[length - 1]))) --length;
		memmove(frame, frame + start, length - start);
		frame[length - start] = '\0';
	}
	return true;
}

// Check the whole slot before writing any byte, including the terminator.
bool updateConfigurationText(int address, size_t capacity, const char* value) {
	const size_t length = strlen(value);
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

	eepromRW->eeprom_read_string(_addressStartDeviceAddress, _bufDeviceAddress, BUFSIZEDEVICEADDRESS);
	strcpy_P(_deviceAddress, PSTR("1887,40,d33d50"));

	eepromRW->eeprom_read_string(_addressStartDeviceName, _bufDeviceName, BUFSIZEDEVICENAME);
	strcpy_P(_deviceName, PSTR("Redmi9A"));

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
			_isPhoneDeviceDetected = btSerial.is_device_detected(_deviceAddress, _deviceName);

			/*if (_isPhoneDeviceDetected) { break; }*/

			if (_isPhoneDeviceDetected) {
				blinkLed();
				delayTimeForPhoneDeviceDetected = millis() + (60000 * 5);
				return true;
			}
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
	_whatIsHappened = 'M';
	if (notify) {
		blinkLed();
		sendMessageToComunicatorDevice("M01N");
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

// Match the old second-field parser, including a trailing ';' when that
// delimiter is the last byte in the input.
void readBluetoothField(const char* frame, char* result, size_t capacity) {
	const char* start = strchr(frame, ';');
	result[0] = '\0';
	if (!start || !*++start) return;
	const char* end = strchr(start, ';');
	if (!end || !end[1]) end = start + strlen(start);
	const size_t length = static_cast<size_t>(end - start);
	if (length >= capacity) return;
	memcpy(result, start, length);
	result[length] = '\0';
}

const __FlashStringHelper* calculateBatteryLevel(float batteryLevel) {
	if (batteryLevel <= 3.25) return F("[    ]+");
	if (batteryLevel <= 3.30) return F("[|   ]+");
	if (batteryLevel <= 3.40) return F("[||  ]+");
	if (batteryLevel <= 3.60) return F("[||| ]+");
	return F("[||||]+");
}

void loadMainMenu() {
	const __FlashStringHelper* battery = calculateBatteryLevel(_voltageValue);

	const __FlashStringHelper* alarmStatus = _isAlarmOn ? F("Alarm ON") : F("Alarm OFF");
	bluetoothFrame(alarmStatus, F(";TIT"));

	// char* commandString = new char[15];

	// String(F("Configuration")).toCharArray(commandString, 15);
	bluetoothFrame(F("Configuration"), F(";M001"));

	// String(F("Security")).toCharArray(commandString, 15);
	bluetoothFrame(F("Security"), F(";M004"));

	if (!_isAlarmOn) {
		// String(F("Alarm On")).toCharArray(commandString, 15);
		bluetoothFrame(F("Alarm On"), F(";C002"));
	}
	else {
		// String(F("Alarm OFF")).toCharArray(commandString, 15);
		bluetoothFrame(F("Alarm OFF"), F(";C003"));
	}

	Serial.print(F("Batt.level:"));
	bluetoothFrame(battery, F(";INF"));

	Serial.print(F("WhatzUp:"));
	if (_whatIsHappened != '\0') Serial.write(_whatIsHappened);
	Serial.println(F(";INF"));

	const time_t readingTime = now();
	const uint8_t hours = hour(readingTime);
	const uint8_t minutes = minute(readingTime);
	Serial.print(F("Time:"));
	if (hours < 10) Serial.write('0');
	Serial.print(hours);
	Serial.write(':');
	if (minutes < 10) Serial.write('0');
	Serial.print(minutes);
	Serial.println(F(";INF"));

	Serial.println(F(";E"));
	btSerial.flush();
	// delete(commandString);
}

void loadConfigurationMenu() {
	// char* commandString = new char[15];
	// String(F("Configuration")).toCharArray(commandString, 15);
	bluetoothFrame(F("Configuration"), F(";TIT"));

	if (_findOutPhonesMode != 2) {
		// String(F("PIR status:")).toCharArray(commandString, 15);
		bluetoothNumberField(F("PIR status:"), _isPIRSensorActivated, F(";D005"));
	}

	if (_findOutPhonesMode != 0) {
		// String(F("Addr:")).toCharArray(commandString, 15);
		bluetoothTextField(F("Addr:"), _deviceAddress, F(";D010"));

		// String(F("Name:")).toCharArray(commandString, 15);
		bluetoothTextField(F("Name:"), _deviceName, F(";D011"));

		// String(F("FindTime.:")).toCharArray(commandString, 15);
		bluetoothNumberField(F("FindLoop:"), _delayFindMe, F(";D094"));
	}

	// String(F("Find phone:")).toCharArray(commandString, 15);
	bluetoothNumberField(F("FindMode:"), _findOutPhonesMode, F(";D012"));

	// String(F("Ext.Int:")).toCharArray(commandString, 15);
	bluetoothNumberField(F("Ext.Int:"), _isExternalInterruptOn, F(";D013"));

	Serial.println(F(";E"));
	// delete(commandString);
}

void blueToothConfigurationSystem() {
	if (btSerial.available()) {
		// One extra byte detects truncation by the library, which drains the frame.
		char bluetoothBuffer[kBluetoothFrameSize + 1];
		const size_t length = btSerial.readString(bluetoothBuffer, sizeof(bluetoothBuffer));
		if (length == 0 || length >= kBluetoothFrameSize || strlen(bluetoothBuffer) != length) {
			return;
		}
		char field[kBluetoothFrameSize];
		readBluetoothField(bluetoothBuffer, field, sizeof(field));

		// ROOT: Main
#pragma region Main Menu-#0
		if (strstr_P(bluetoothBuffer, PSTR("#0")) != nullptr) {
			loadMainMenu();
		}

#pragma region Commands

		if (strstr_P(bluetoothBuffer, PSTR("C002")) != nullptr) {
			// do something
			// digitalWrite(_pin_powerLed, HIGH);
			_isAlarmOn = true;
			_isOnMotionDetect = false;
			_timeForSetBTConfiguration = 0;
			// bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Portable Alarm ON"), BlueToothCommandsUtil::Title));
			/*	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm ON"), BlueToothCommandsUtil::Message));
				Serial.println(F(";E"));*/
			loadMainMenu();
		}

		if (strstr_P(bluetoothBuffer, PSTR("C003")) != nullptr) {
			// do something
			_isAlarmOn = false;

			// digitalWrite(_pin_powerLed, LOW);
			// bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Portable Alarm OFF"), BlueToothCommandsUtil::Title));
			/*	bluetoothPrintln(BlueToothCommandsUtil::CommandConstructor(F("Alarm OFF"), BlueToothCommandsUtil::Message));
				Serial.println(F(";E"));*/
			loadMainMenu();
		}
#pragma endregion

#pragma region Data

#pragma endregion

#pragma endregion

		// ROOT Main/Configuration
#pragma region Configuration Menu-#M001
		if (strstr_P(bluetoothBuffer, PSTR("M001")) != nullptr) {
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

		if (strstr_P(bluetoothBuffer, PSTR("D094")) != nullptr) {
			if (strlen(field) == 1 && isDigit(field[0]) &&
				updateConfigurationText(_addressDelayFindMe, sizeof(_bufDelayFindMe), field)) {
				_delayFindMe = field[0] - '0';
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

		if (strstr_P(bluetoothBuffer, PSTR("D005")) != nullptr) {
			if (((field[0] == '0' && field[1] == '\0') || (field[0] == '1' && field[1] == '\0')) &&
				updateConfigurationText(_addressStartBufPirSensorIsON, sizeof(_bufPirSensorIsON), field)) {
				_isPIRSensorActivated = atoi(field);
			}
			loadConfigurationMenu();
		}

		if (strstr_P(bluetoothBuffer, PSTR("D010")) != nullptr) {
			if (isValidNumber(field) &&
				updateConfigurationText(_addressStartDeviceAddress, _addressStartDeviceName - _addressStartDeviceAddress, field)) {
				strcpy(_deviceAddress, field);
			}
			loadConfigurationMenu();
		}

		if (strstr_P(bluetoothBuffer, PSTR("D011")) != nullptr) {
			if (isValidNumber(field) &&
				updateConfigurationText(_addressStartDeviceName, sizeof(_bufDeviceName), field)) {
				strcpy(_deviceName, field);
			}
			loadConfigurationMenu();
		}

		if (strstr_P(bluetoothBuffer, PSTR("D012")) != nullptr) {
			if (((field[0] == '0' && field[1] == '\0') || (field[0] == '1' && field[1] == '\0') || (field[0] == '2' && field[1] == '\0')) &&
				updateConfigurationText(_addressStartFindOutPhonesON, sizeof(_bufFindOutPhonesON), field)) {
				_findOutPhonesMode = atoi(field);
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

		if (strstr_P(bluetoothBuffer, PSTR("D013")) != nullptr) {
			if (((field[0] == '0' && field[1] == '\0') || (field[0] == '1' && field[1] == '\0')) &&
				updateConfigurationText(_addressExternalInterruptIsOn, sizeof(_bufExternalInterruptIsON), field)) {
				_isExternalInterruptOn = atoi(field);
			}
			loadConfigurationMenu();
		}

#pragma endregion

#pragma Configuration Menu endregion

#pragma region Security-M004
		if (strstr_P(bluetoothBuffer, PSTR("M004")) != nullptr) {
			bluetoothFrame(F("Security"), F(";TIT"));
			bluetoothFrame(F("Change passw.:"), F(";M005"));
			bluetoothFrame(F("Change name:"), F(";M006"));
			Serial.println(F(";E"));
		}
#pragma region Menu
		if (strstr_P(bluetoothBuffer, PSTR("M005")) != nullptr) {
			bluetoothFrame(F("Change passw."), F(";TIT"));
			bluetoothFrame(F("Insert old passw.:"), F(";D006"));
			Serial.println(F(";E"));
		}

		if (strstr_P(bluetoothBuffer, PSTR("M006")) != nullptr) {
			bluetoothFrame(F("Change passw."), F(";TIT"));
			bluetoothFrame(F("Insert name:"), F(";D007"));
			Serial.println(F(";E"));
		}
#pragma endregion

#pragma region Commands

#pragma endregion

#pragma region Data
		if (strstr_P(bluetoothBuffer, PSTR("D006")) != nullptr) {

			if (strcmp(_oldPassword, field) == 0) {
				bluetoothFrame(F("Change passw."), F(";TIT"));
				bluetoothFrame(F("Insert new passw:"), F(";D008"));
				Serial.println(F(";E"));
			}
			else {
				bluetoothFrame(F("Change passw."), F(";TIT"));
				bluetoothFrame(F("Wrong passw:"), F(";MES"));
				Serial.println(F(";E"));
			}
		}

		if (strstr_P(bluetoothBuffer, PSTR("D008")) != nullptr) {
			strcpy(_newPassword, field);
			bluetoothFrame(F("Change passw."), F(";TIT"));
			bluetoothFrame(F("Confirm pass:"), F(";D009"));
			Serial.println(F(";E"));
		}

		if (strstr_P(bluetoothBuffer, PSTR("D009")) != nullptr) {
			if (strcmp(_newPassword, field) == 0) {
				bluetoothFrame(F("Change passw."), F(";TIT"));
				bluetoothFrame(F("changed:"), F(";MES"));
				Serial.println(F(";E"));
				delay(2000);
				btSerial.set_password(_newPassword);
				btSerial.set_to_slave_mode();
				strcpy(_oldPassword, _newPassword);
			}

			else {
				bluetoothFrame(F("Change passw."), F(";TIT"));
				bluetoothFrame(F("passw. doesn't match"), F(";MES"));
				Serial.println(F(";E"));
				Serial.println(F("D006"));
			}
		}

		if (strstr_P(bluetoothBuffer, PSTR("D007")) != nullptr) {

			bluetoothFrame(F("Change passw."), F(";TIT"));
			bluetoothFrame(F("changed:"), F(";MES"));
			Serial.println(F(";E"));
			delay(2000);
			btSerial.set_name(field);
			btSerial.set_to_slave_mode();
		}

#pragma endregion

#pragma endregion

		delay(100);
	}
}

boolean isValidNumber(const char* text) {
	for (; *text; ++text) {
		if (isDigit(*text))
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

		_whatIsHappened = 'P';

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

void voltageActivity() {
	if (_delayForVoltage.IsDelayTimeFinished(true)) {
		// Serial.println(analogRead(voltagePin));
		_voltageValue = (5.1 / 1024.00) * analogRead(voltagePin);
		// Serial.println(_voltageValue);
		_voltageMinValue = 3.25;
		if (_voltageValue < _voltageMinValue) {
			_whatIsHappened = 'V';

			char message[16] = "V01N";
			dtostrf(_voltageValue, 4, 2, message + 4);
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

void sendMessageToComunicatorDevice(const char* message) {
	if ((millis() < delayTimeForPhoneDeviceDetected)) {
		return;
	}
	delayTimeForPhoneDeviceDetected = 0;

	digitalWrite(softwareSerialExternalDevicesPinAlarm, LOW);
	bool isMessageReceived = false;
	delay(1000);
	while (!isMessageReceived) {
		char reply[kCommunicatorFrameSize];
		if (readCommunicatorFrame(reply, sizeof(reply), false) && reply[0] == 'H') {
			softwareSerial.print(message);
			softwareSerial.print("*");
			isMessageReceived = true;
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

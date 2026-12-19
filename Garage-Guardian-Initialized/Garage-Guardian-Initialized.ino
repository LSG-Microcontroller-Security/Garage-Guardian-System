#include <EEPROM.h>
#include <string.h>
#include <mf_commons_commonsLayer.h>
#include <mf_adapter_HardwareSerialAdapter.h>
#include <mf_repository_AvrMicroRepository.h>
#include <mf_repository_BlueToothRepository.h>

// Review the values below and set this to true before uploading the initializer.
// Keep false for an inspection-only upload. There is no full EEPROM reset.
constexpr bool INITIALIZE_EEPROM = false;
constexpr int BLUETOOTH_VERSION_ADDRESS = 136;
constexpr uint8_t BLUETOOTH_MODULE_VERSION = 2;  // 2 = V2; 3 = V3.
static_assert(BLUETOOTH_MODULE_VERSION == 2 || BLUETOOTH_MODULE_VERSION == 3,
              "Bluetooth module version must be 2 or 3");

// Same addresses and text format as Garage-Guardian-System.ino on develop.
constexpr char TEMPERATURE_MAX[] = "60";
constexpr int TEMPERATURE_OFFSET_ADDRESS = 140; // GGS-2: 140..144, same as the firmware.
constexpr char TEMPERATURE_OFFSET[] = "324";
constexpr char PIR_ENABLED[] = "0";
constexpr char FIND_PHONE_MODE[] = "0";   // 0 leaves automatic phone opening disabled.
constexpr char FIND_PHONE_ATTEMPTS[] = "1";
constexpr char EXTERNAL_INTERRUPT_ENABLED[] = "1";

// nullptr leaves the existing value unchanged. Set these only if needed.
// The address slot accepts at most 11 characters, plus the terminating zero.
const char* const SECOND_DEVICE_ADDRESS = nullptr;
const char* const SECOND_DEVICE_NAME = nullptr;

void updateText(int address, size_t capacity, const char* value) {
  if (value == nullptr) {
    return;
  }
  const size_t bytes = strlen(value) + 1; // Include the terminator.
  if (bytes > capacity || address + capacity > static_cast<size_t>(EEPROM.length())) {
    Serial.print(F("Skipped EEPROM address (value does not fit): "));
    Serial.println(address);
    return;
  }
  for (size_t i = 0; i < bytes; ++i) {
    EEPROM.update(address + i, static_cast<uint8_t>(value[i]));
  }
  Serial.print(F("Checked EEPROM address: "));
  Serial.println(address);
}

void initializeConfiguration() {
  updateText(16, 3, TEMPERATURE_MAX);
  updateText(19, 2, PIR_ENABLED);
  updateText(48, 2, FIND_PHONE_MODE);
  updateText(94, 2, FIND_PHONE_ATTEMPTS);
  updateText(96, 2, EXTERNAL_INTERRUPT_ENABLED);
  updateText(98, 12, SECOND_DEVICE_ADDRESS); // The next field starts at 110.
  updateText(110, 15, SECOND_DEVICE_NAME);
  unsigned int offset = 0;
  bool validOffset = true;
  for (const char* digit = TEMPERATURE_OFFSET; *digit; ++digit) {
    if (*digit < '0' || *digit > '9') {
      validOffset = false;
      break;
    }
    offset = offset * 10U + (*digit - '0');
    if (offset > 1023U) {
      validOffset = false;
      break;
    }
  }
  if (validOffset && offset > 0) {
    updateText(TEMPERATURE_OFFSET_ADDRESS, 5, TEMPERATURE_OFFSET);
  } else {
    Serial.println(F("Skipped invalid temperature offset (expected 1..1023)."));
  }

  // The primary Bluetooth identity is hard-coded by the current firmware.
  // Leave it and all other EEPROM cells untouched.
  EEPROM.update(BLUETOOTH_VERSION_ADDRESS, BLUETOOTH_MODULE_VERSION);
  Serial.println(F("EEPROM parameter update complete."));
}

// Same AT query sequence and pin/baud settings as Portable-Alarm-Initialized.
void printBluetoothVersion() {
  static HardwareSerialAdapter serialAdapter(Serial);
  static AvrMicroRepository avrRepository(
      serialAdapter, mf::commons::commonsLayer::AnalogRefMode::DEFAULT_m, 5.0f);
  static BlueToothRepository bluetooth(avrRepository, 10, 6, 38400UL, 9600UL);

  char response[64] = {};
  Serial.flush();
  bluetooth.set_to_program_mode();
  delay(100);
  avrRepository.clearBuffer();
  bluetooth.println("AT+VERSION?");
  const size_t received = bluetooth.readString(response, sizeof(response));
  response[sizeof(response) - 1] = '\0';
  const char* version = response;
  while (*version == ' ' || *version == '\r' || *version == '\n' || *version == '\t') {
    ++version;
  }

  Serial.print(F("Bluetooth AT+VERSION?: "));
  if (received == 0 || *version == '\0') {
    Serial.println(F("nessuna risposta"));
  } else {
    Serial.println(version);
  }
}

void setup() {
  Serial.begin(38400);
  Serial.println(F("Garage Guardian EEPROM initializer"));
  if (INITIALIZE_EEPROM) {
    initializeConfiguration();
  } else {
    Serial.println(F("Writes disabled: set INITIALIZE_EEPROM to true to apply."));
  }
  Serial.print(F("Profilo Bluetooth da EEPROM (default V2): V"));
  Serial.println(EEPROM.read(BLUETOOTH_VERSION_ADDRESS) == 3 ? 3 : 2);
  printBluetoothVersion();
}

void loop() {
}

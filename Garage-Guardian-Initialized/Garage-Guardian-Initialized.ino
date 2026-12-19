#include <EEPROM.h>
#include <string.h>

// Review the values below and set this to true before uploading the initializer.
// Keep false for an inspection-only upload. There is no full EEPROM reset.
constexpr bool INITIALIZE_EEPROM = false;

// Same addresses and text format as Garage-Guardian-System.ino on develop.
constexpr char TEMPERATURE_MAX[] = "60";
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

void setup() {
  Serial.begin(9600);
  Serial.println(F("Garage Guardian EEPROM initializer"));

  if (!INITIALIZE_EEPROM) {
    Serial.println(F("Writes disabled: set INITIALIZE_EEPROM to true to apply."));
    return;
  }

  updateText(16, 3, TEMPERATURE_MAX);
  updateText(19, 2, PIR_ENABLED);
  updateText(48, 2, FIND_PHONE_MODE);
  updateText(94, 2, FIND_PHONE_ATTEMPTS);
  updateText(96, 2, EXTERNAL_INTERRUPT_ENABLED);
  updateText(98, 12, SECOND_DEVICE_ADDRESS); // The next field starts at 110.
  updateText(110, 15, SECOND_DEVICE_NAME);

  // Offset starts at 92, but the next field starts at 94. A normal
  // three-digit calibration plus terminator cannot fit there.
  // The primary Bluetooth identity is hard-coded by the current firmware.
  // Leave both these settings and all other EEPROM cells untouched.
  Serial.println(F("Temperature offset unchanged; this is not a full factory setup."));
}

void loop() {
}

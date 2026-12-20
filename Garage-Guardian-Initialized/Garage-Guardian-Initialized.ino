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
constexpr char FIND_PHONE_MODE[] = "0";   // 0 leaves automatic phone opening disabled.
constexpr char FIND_PHONE_ATTEMPTS[] = "1";
constexpr char EXTERNAL_INTERRUPT_ENABLED[] = "1";

// Keep these in sync with the dedicated slots in Garage-Guardian-System.ino.
constexpr uint16_t kPrimaryPhoneAddressSlot = 152;
constexpr uint16_t kPrimaryPhoneNameSlot = 168;
constexpr size_t kPrimaryPhoneAddressCapacity = kPrimaryPhoneNameSlot - kPrimaryPhoneAddressSlot;
constexpr size_t kPrimaryPhoneNameCapacity = 15;
constexpr char PRIMARY_PHONE_ADDRESS[] = "1887,40,d33d50";
constexpr char PRIMARY_PHONE_NAME[] = "Redmi9A";
static_assert(sizeof(PRIMARY_PHONE_ADDRESS) <= kPrimaryPhoneAddressCapacity, "Phone address does not fit");
static_assert(sizeof(PRIMARY_PHONE_NAME) <= kPrimaryPhoneNameCapacity, "Phone name does not fit");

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
  updateText(48, 2, FIND_PHONE_MODE);
  updateText(94, 2, FIND_PHONE_ATTEMPTS);
  updateText(96, 2, EXTERNAL_INTERRUPT_ENABLED);
  updateText(kPrimaryPhoneAddressSlot, kPrimaryPhoneAddressCapacity, PRIMARY_PHONE_ADDRESS);
  updateText(kPrimaryPhoneNameSlot, kPrimaryPhoneNameCapacity, PRIMARY_PHONE_NAME);
  // No full reset: legacy slots and the communicating module are untouched.
  EEPROM.update(BLUETOOTH_VERSION_ADDRESS, BLUETOOTH_MODULE_VERSION);
  Serial.println(F("EEPROM parameter update complete."));
}

// Read-only AT diagnostics, following the Portable Alarm initializer.
void printBluetoothSetting(BlueToothRepository& bluetooth, AvrMicroRepository& repository,
    const __FlashStringHelper* label, const char* command) {
  char response[64] = {};
  Serial.flush();
  repository.clearBuffer();
  bluetooth.println(command);
  const size_t received = bluetooth.readString(response, sizeof(response));
  const char* value = response;
  while (*value == ' ' || *value == '\r' || *value == '\n' || *value == '\t') ++value;

  Serial.print(label);
  Serial.print(F(": "));
  if (received == 0 || *value == '\0') Serial.println(F("nessuna risposta"));
  else Serial.println(value);
}

void printBluetoothCharacteristics() {
  static HardwareSerialAdapter serialAdapter(Serial);
  static AvrMicroRepository avrRepository(
      serialAdapter, mf::commons::commonsLayer::AnalogRefMode::DEFAULT_m, 5.0f);
  static BlueToothRepository bluetooth(avrRepository, 10, 6, 38400UL, 9600UL);

  Serial.flush();
  bluetooth.set_to_program_mode();
  delay(100);
  printBluetoothSetting(bluetooth, avrRepository, F("Stato Bluetooth"), "AT");
  printBluetoothSetting(bluetooth, avrRepository, F("Versione modulo"), "AT+VERSION?");
  printBluetoothSetting(bluetooth, avrRepository, F("Nome modulo"), "AT+NAME?");
  printBluetoothSetting(bluetooth, avrRepository, F("Indirizzo modulo"), "AT+ADDR?");
  printBluetoothSetting(bluetooth, avrRepository, F("Ruolo modulo"), "AT+ROLE?");
  printBluetoothSetting(bluetooth, avrRepository, F("UART modulo"), "AT+UART?");
  Serial.println(F("PIN del modulo: non letto"));
}

void printStoredPhoneSetting(const __FlashStringHelper* label, int address, size_t capacity) {
  char value[kPrimaryPhoneAddressCapacity];
  bool valid = false;
  for (size_t i = 0; i < capacity; ++i) {
    const uint8_t c = EEPROM.read(address + i);
    if (c == 0) {
      value[i] = '\0';
      valid = i != 0;
      break;
    }
    if (c < 32 || c == 127 || c == 255) break;
    value[i] = static_cast<char>(c);
  }
  Serial.print(label);
  Serial.print(F(": "));
  if (valid) Serial.println(value);
  else Serial.println(F("non impostato in EEPROM"));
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
  printStoredPhoneSetting(F("Indirizzo telefono primario (EEPROM)"),
      kPrimaryPhoneAddressSlot, kPrimaryPhoneAddressCapacity);
  printStoredPhoneSetting(F("Nome telefono primario (EEPROM)"),
      kPrimaryPhoneNameSlot, kPrimaryPhoneNameCapacity);
  printBluetoothCharacteristics();
}

void loop() {
}

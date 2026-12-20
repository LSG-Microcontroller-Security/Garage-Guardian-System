// Portable-Alarm-Initialized.ino

#include <EEPROM.h>
#include <mf_commons_commonsLayer.h>
#include <mf_adapter_HardwareSerialAdapter.h>
#include <mf_repository_AvrMicroRepository.h>
#include <mf_repository_BlueToothRepository.h>

// Same write switch as Portable-Alarm-Initialized: 0 = inspect, 1 = update.
#ifndef EEPROM_INITIALIZATION_ENABLED
#define EEPROM_INITIALIZATION_ENABLED 0U
#endif
static_assert(EEPROM_INITIALIZATION_ENABLED == 0U || EEPROM_INITIALIZATION_ENABLED == 1U,
	"EEPROM_INITIALIZATION_ENABLED must be 0 or 1");

// Garage Guardian's map. Do not copy Portable Alarm's address numbers.
const uint16_t address_find_mode = 48U;
const uint16_t address_find_delay = 94U;
const uint16_t address_external_interrupt_enabled = 96U;
const uint16_t address_bluetooth_version = 136U;
const uint16_t address_device_1 = 152U;
const uint16_t address_device_name_1 = 168U;
const size_t device_address_capacity = address_device_name_1 - address_device_1;
const size_t device_name_capacity = 15U;
const size_t option_capacity = 2U;

const char find_mode[] = "0"; // 0 leaves phone opening disabled.
const char find_delay[] = "1";
const char external_interrupt_enabled[] = "1";
const uint8_t bluetooth_module_version = 2U; // 2 = V2; 3 = V3.
const char device_1[] = "8846,04,03B960";
const char device_name_1[] = "Redmi12";

static_assert(sizeof(device_1) <= device_address_capacity, "Phone address does not fit");
static_assert(sizeof(device_name_1) <= device_name_capacity, "Phone name does not fit");
static_assert(sizeof(find_mode) <= option_capacity && sizeof(find_delay) <= option_capacity &&
	sizeof(external_interrupt_enabled) <= option_capacity, "Garage option does not fit");
static_assert(bluetooth_module_version == 2U || bluetooth_module_version == 3U, "Choose V2 or V3");

const uint8_t bluetooth_key_pin = 10U;
const uint8_t bluetooth_power_pin = 6U;
const unsigned long bluetooth_program_baud_rate = 38400UL;
const unsigned long bluetooth_receive_baud_rate = 9600UL;
const unsigned long serial_monitor_baud_rate = 38400UL;
const size_t bluetooth_response_buffer_size = 64U;
const unsigned long bluetooth_response_end_delay_ms = 100UL;

#if EEPROM_INITIALIZATION_ENABLED

void write_eeprom_text(uint16_t address, const char* value, size_t capacity) {
	const size_t size = strlen(value) + 1U;
	if (size > capacity || address + capacity > static_cast<size_t>(EEPROM.length())) {
		Serial.print(F("Campo EEPROM non aggiornato, indirizzo: "));
		Serial.println(address);
		return;
	}
	for (size_t i = 0; i < size; ++i) {
		EEPROM.update(address + i, static_cast<uint8_t>(value[i]));
	}
}

void initialize_configuration() {
	write_eeprom_text(address_find_mode, find_mode, option_capacity);
	write_eeprom_text(address_find_delay, find_delay, option_capacity);
	write_eeprom_text(address_external_interrupt_enabled, external_interrupt_enabled, option_capacity);
	EEPROM.update(address_bluetooth_version, bluetooth_module_version);
	write_eeprom_text(address_device_1, device_1, device_address_capacity);
	write_eeprom_text(address_device_name_1, device_name_1, device_name_capacity);
}

#endif

void log_eeprom_text(const __FlashStringHelper* label, uint16_t address, size_t capacity) {
	char value[device_address_capacity];
	bool valid = false;
	for (size_t i = 0; i < capacity; ++i) {
		const uint8_t c = EEPROM.read(address + i);
		if (c == 0U) {
			value[i] = '\0';
			valid = i != 0U;
			break;
		}
		if (c < 32U || c == 127U || c == 255U) break;
		value[i] = static_cast<char>(c);
	}
	Serial.print(label);
	Serial.print(F(": "));
	if (valid) Serial.println(value);
	else Serial.println(F("non impostato"));
}

void log_configuration() {
	Serial.println(F("CONFIGURAZIONE GARAGE GUARDIAN (EEPROM)"));
	log_eeprom_text(F("Ricerca telefono"), address_find_mode, option_capacity);
	log_eeprom_text(F("Tentativi ricerca telefono"), address_find_delay, option_capacity);
	log_eeprom_text(F("Ingresso D3 abilitato"), address_external_interrupt_enabled, option_capacity);
	Serial.print(F("Profilo Bluetooth effettivo: V"));
	Serial.println(EEPROM.read(address_bluetooth_version) == 3U ? 3U : 2U);
	log_eeprom_text(F("Indirizzo telefono primario"), address_device_1, device_address_capacity);
	log_eeprom_text(F("Nome telefono primario"), address_device_name_1, device_name_capacity);
}

bool is_bluetooth_response_space(char value) {
	return value == ' ' || value == '\r' || value == '\n' || value == '\t';
}

void trim_bluetooth_response(char* response) {
	char* first = response;

	while (*first != '\0' && is_bluetooth_response_space(*first)) {
		first++;
	}

	char* last = first;

	while (*last != '\0') {
		last++;
	}

	while (last > first && is_bluetooth_response_space(*(last - 1))) {
		last--;
	}

	char* destination = response;

	while (first < last) {
		*destination = *first;
		destination++;
		first++;
	}

	*destination = '\0';
}

bool read_bluetooth_characteristic(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository, const char* command, char* response, size_t response_size) {
	if (response == nullptr || response_size == 0U) {
		return false;
	}

	response[0] = '\0';

	bluetooth.set_to_program_mode();

	delay(bluetooth_response_end_delay_ms);

	avr_repository.clearBuffer();

	bluetooth.println(command);

	const size_t received = bluetooth.readString(response, response_size);

	trim_bluetooth_response(response);

	return received > 0U && response[0] != '\0';
}

void log_bluetooth_characteristic(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository, const __FlashStringHelper* label, const char* command) {
	char response[bluetooth_response_buffer_size];

	Serial.print(F("INTERROGAZIONE BLUETOOTH - "));
	Serial.println(label);
	Serial.flush();

	const bool has_response = read_bluetooth_characteristic(bluetooth, avr_repository, command, response, sizeof(response));

	Serial.print(label);
	Serial.print(F(": "));

	if (!has_response) {
		Serial.println(F("nessuna risposta"));
		return;
	}

	Serial.println(response);
}

void log_bluetooth_connection(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("Connessione"), "AT");
}

void log_bluetooth_version(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("Versione"), "AT+VERSION?");
}

void log_bluetooth_name(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("Nome"), "AT+NAME?");
}

void log_bluetooth_address(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("Indirizzo"), "AT+ADDR?");
}

void log_bluetooth_role(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("Ruolo"), "AT+ROLE?");
}

void log_bluetooth_uart(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	log_bluetooth_characteristic(bluetooth, avr_repository, F("UART"), "AT+UART?");
}

void log_bluetooth_characteristics(BlueToothRepository& bluetooth, AvrMicroRepository& avr_repository) {
	Serial.println(F("DIAGNOSTICA MODULO BLUETOOTH"));
	log_bluetooth_connection(bluetooth, avr_repository);
	log_bluetooth_version(bluetooth, avr_repository);
	log_bluetooth_name(bluetooth, avr_repository);
	log_bluetooth_address(bluetooth, avr_repository);
	log_bluetooth_role(bluetooth, avr_repository);
	log_bluetooth_uart(bluetooth, avr_repository);
	Serial.println(F("PIN del modulo: non letto"));
}

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	digitalWrite(LED_BUILTIN, LOW);

	Serial.begin(serial_monitor_baud_rate);
	static HardwareSerialAdapter bluetooth_serial_adapter(Serial);
	static AvrMicroRepository bluetooth_avr_repository(
		bluetooth_serial_adapter,
		mf::commons::commonsLayer::AnalogRefMode::DEFAULT_m,
		5.0f);
	static BlueToothRepository bluetooth_repository(
		bluetooth_avr_repository,
		bluetooth_key_pin,
		bluetooth_power_pin,
		bluetooth_program_baud_rate,
		bluetooth_receive_baud_rate);

#if EEPROM_INITIALIZATION_ENABLED
	Serial.println(F("SCRITTURA EEPROM ABILITATA"));
	initialize_configuration(); // Only the Garage fields above; never a full reset.
	Serial.println(F("Aggiornamento configurazione Garage terminato"));
#else
	Serial.println(F("SCRITTURA EEPROM DISABILITATA"));
#endif

	log_configuration();
	log_bluetooth_characteristics(bluetooth_repository, bluetooth_avr_repository);
	digitalWrite(LED_BUILTIN, HIGH);
}

void loop() {
}

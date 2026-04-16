#include "Arduino.h"
#include "SPI.h"
#include "AD5764.h"

AD5764::AD5764() { }
AD5764::~AD5764() { }

void AD5764::SetupAD5764(int sclk, int miso, int mosi, int cs) {
	_sclk = sclk;
	_miso = miso;
	_mosi = mosi;
	_cs = cs;

	SPI.begin(_sclk, _miso, _mosi, _cs);
	pinMode(_miso, INPUT);
	pinMode(_cs, OUTPUT);
	digitalWrite(_cs, HIGH);
	digitalWrite(_mosi, LOW);
}

void AD5764::SetDataRegister(uint16_t vout, int dac_channel) {
	uint32_t command = 0;
	uint8_t byte_array[3];
	command |= (0b010 << 19 );
	command |= ((uint32_t)dac_channel << 16);
	command |= vout;
	byte_array[0] = (command >> 16) & 0xFF;
	byte_array[1] = (command >> 8) & 0xFF;
	byte_array[2] = command & 0xFF;

	SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE1));
	digitalWrite(_cs, LOW);
	SPI.transfer(byte_array, 3);
	digitalWrite(_cs, HIGH); 
	SPI.endTransaction();
}

void AD5764::Load() {
	uint32_t command = 0;
	uint8_t byte_array[3];
	command |= (0b000 << 19 );
	command |= (0b101 << 16);
	byte_array[0] = (command >> 16) & 0xFF;
	byte_array[1] = (command >> 8) & 0xFF;
	byte_array[2] = command & 0xFF;
	SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE1));
	digitalWrite(_cs, LOW);
	SPI.transfer(byte_array, 3);
	digitalWrite(_cs, HIGH);
	SPI.endTransaction();
}

void AD5764::Clear() {
	uint32_t command = 0;
	uint8_t byte_array[3];
	command |= (0b000 << 19 );
	command |= (0b100 << 16);
	byte_array[0] = (command >> 16) & 0xFF;
	byte_array[1] = (command >> 8) & 0xFF;
	byte_array[2] = command & 0xFF;
	SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE1));
	digitalWrite(_cs, LOW);
	SPI.transfer(byte_array, 3);
	digitalWrite(_cs, HIGH);
	SPI.endTransaction();
}

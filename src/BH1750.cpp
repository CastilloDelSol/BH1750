#include "BH1750.h"

BH1750::BH1750(uint8_t address, TwoWire* i2c)
    : _address(address), _i2c(i2c),
      _config(CONTINUOUS_HIGH_RES_MODE),
      _lux(-1.0f), _raw(0), _mtreg(MTREG_DEFAULT),
      _conversionTimeMs(0) {}

bool BH1750::begin() {
    sendCommand(POWER_ON);
    setMTreg(MTREG_DEFAULT);
    sendCommand(_config);
    updateConversionTime();
    return isConnected();
}

bool BH1750::isConnected() {
    _i2c->beginTransmission(_address);
    return (_i2c->endTransmission() == 0);
}


void BH1750::setOpcode(Opcode opcode) {
    _config = opcode;
    sendCommand(_config);
    updateConversionTime();
}

BH1750::Opcode BH1750::getOpcode() const {
    return _config;
}

void BH1750::setMTreg(uint8_t value) {
    _mtreg = (value < MTREG_MIN) ? MTREG_MIN : (value > MTREG_MAX) ? MTREG_MAX : value;
    applyMTreg();
    updateConversionTime();
}

uint8_t BH1750::getMtreg() const {
    return _mtreg;
}

void BH1750::requestMeasurement() {
    if (isOneShotModeActive(_config)) {
        applyMTreg();
        sendCommand(_config);
    }
}

uint16_t BH1750::getRaw() {
    uint8_t buffer[2];
    if (readRawBytes(buffer, 2) == 2) {
        _raw = (buffer[0] << 8) | buffer[1];
    } else {
        _raw = 0xFFFF;
    }
    return _raw;
}

float BH1750::getLux() {
    _lux = computeLux(_raw);
    return _lux;
}

uint32_t BH1750::getConversionTimeMs() const {
    return _conversionTimeMs;
}

float BH1750::getFactor() const {
    float factor = (1.0f / 1.2f) * (float)MTREG_DEFAULT / _mtreg;
    if (_config == CONTINUOUS_HIGH_RES_MODE2 || _config == ONE_SHOT_HIGH_RES_MODE2) {
        factor /= 2.0f;
    }
    return factor;
}

bool BH1750::isOneShotModeActive(uint8_t op) const {
    return (op >= 0x20);
}

uint8_t BH1750::readRawBytes(uint8_t* buffer, uint8_t length) {
    _i2c->requestFrom(_address, length);
    uint8_t i = 0;
    while (_i2c->available() && i < length) {
        buffer[i++] = _i2c->read();
    }
    return i;
}

void BH1750::sendCommand(uint8_t raw) {
    _i2c->beginTransmission(_address);
    _i2c->write(raw);
    _i2c->endTransmission();
}

void BH1750::applyMTreg() {
    sendCommand(0x40 | (_mtreg >> 5));      // High bits
    sendCommand(0x60 | (_mtreg & 0x1F));    // Low bits
}

void BH1750::updateConversionTime() {
    switch (_config) {
        case CONTINUOUS_LOW_RES_MODE:
        case ONE_SHOT_LOW_RES_MODE:
            _conversionTimeMs = (uint32_t)(16.0f * _mtreg / MTREG_DEFAULT);
            break;
        default:
            _conversionTimeMs = (uint32_t)(120.0f * _mtreg / MTREG_DEFAULT);
            break;
    }
}

float BH1750::computeLux(uint16_t raw) const {
    if (raw == 0xFFFF) return -1.0f;
    return raw * getFactor();
}

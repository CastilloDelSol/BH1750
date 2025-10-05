#ifndef BH1750_H
#define BH1750_H

#include <Wire.h>

/**
 * @brief Driver class for the BH1750 digital light sensor (I2C).
 */
class BH1750 {
public:
    /**
     * @brief Command opcodes as defined by the BH1750 datasheet.
     */
    enum Opcode : uint8_t {
        POWER_DOWN                 = 0x00,
        POWER_ON                   = 0x01,
        RESET                      = 0x07,
        CONTINUOUS_HIGH_RES_MODE   = 0x10,
        CONTINUOUS_HIGH_RES_MODE2  = 0x11,
        CONTINUOUS_LOW_RES_MODE    = 0x13,
        ONE_SHOT_HIGH_RES_MODE     = 0x20,
        ONE_SHOT_HIGH_RES_MODE2    = 0x21,
        ONE_SHOT_LOW_RES_MODE      = 0x23
    };

    /**
     * @brief Construct a new BH1750 object.
     * @param address I2C address of the BH1750 sensor.
     * @param i2c Pointer to a TwoWire instance (default: &Wire).
     */
    BH1750(uint8_t address, TwoWire* i2c = &Wire);

    /**
     * @brief Initializes the sensor with default settings.
     * @return true on success.
     */
    bool begin();

    /**
     * @brief Check for connection
     * @return true on success.
     */
    bool isConnected();

    /**
     * @brief Set the measurement mode using a valid Opcode.
     * @param opcode BH1750 measurement mode opcode.
     */
    void setOpcode(Opcode opcode);

    /**
     * @brief Get the current measurement mode.
     * @return Currently active Opcode.
     */
    Opcode getOpcode() const;

    /**
     * @brief Set the Measurement Time Register (MTreg).
     * @param value MTreg value (range: 31–254).
     */
    void setMTreg(uint8_t value);

    /**
     * @brief Get the current MTreg value.
     * @return MTreg setting.
     */
    uint8_t getMtreg() const;

    /**
     * @brief Triggers a one-shot measurement if in one-shot mode.
     */
    void requestMeasurement();

    /**
     * @brief Reads the raw 16-bit light level from the sensor.
     * @return Raw measurement value.
     */
    uint16_t getRaw();

    /**
     * @brief Calculates lux from the last raw reading.
     * @return Light intensity in lux.
     */
    float getLux();

    /**
     * @brief Returns the computed integration time in milliseconds.
     * @return Estimated conversion time in ms.
     */
    uint32_t getConversionTimeMs() const;

    /**
     * @brief Returns the internal lux conversion factor.
     * @return Scale factor for raw to lux conversion.
     */
    float getFactor() const;

private:
    uint8_t _address;               ///< I2C address of the sensor
    TwoWire* _i2c;                  ///< Pointer to I2C interface
    Opcode _config;                 ///< Current measurement mode opcode
    uint8_t _mtreg;                 ///< MTreg value (integration time control)
    uint16_t _raw;                  ///< Last raw measurement result
    float _lux;                     ///< Last calculated lux value
    uint32_t _conversionTimeMs;     ///< Integration time in milliseconds

    static constexpr uint8_t MTREG_DEFAULT = 69;
    static constexpr uint8_t MTREG_MIN = 31;
    static constexpr uint8_t MTREG_MAX = 254;

    bool isOneShotModeActive(uint8_t op) const;
    uint8_t readRawBytes(uint8_t* buffer, uint8_t length);
    void sendCommand(uint8_t raw);
    void applyMTreg();
    void updateConversionTime();
    float computeLux(uint16_t raw) const;
};

#endif // BH1750_H

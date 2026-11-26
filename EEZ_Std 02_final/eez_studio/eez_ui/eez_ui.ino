#include "PanelLan.h"
#include "src/ui.h"
#include "src/vars.h"
#include <Wire.h>

// BOARD_SC01_PLUS, BOARD_SC02, BOARD_SC05, BOARD_KC01, BOARD_BC02, BOARD_SC07
PanelLan tft(BOARD_BC02);
// #define STH_ON

// --- SHT20 (I2C sensor) ---
#define SHT20_ADDR 0x40
#define TRIGGER_TEMP_MEASURE 0xF3
#define TRIGGER_HUMI_MEASURE 0xF5

TwoWire SHTWire = TwoWire(1);  // Second I2C bus for SHT20 

float shtTemperature = 0.0;
float shtHumidity = 0.0;

// --- LM35 (Analog sensor) ---
#define LM35_PIN 9               // ADC pin (IO34 = ADC1_CH6)
#define ADC_RESOLUTION 4095.0     // 12-bit ADC
#define ADC_REF_VOLTAGE 3.3       // ESP32 default reference

float lm35Temperature = 0.0;

// Variables for control/UI
bool switchState, prv_switchState;
int setTemp, prv_setTemp;
int actTemp, prv_actTemp;
int mode, prv_mode;
int fanMode, prv_fanMode;

// Timing for periodic sensor updates
unsigned long lastSensorUpdate = 0;
const unsigned long sensorUpdateInterval = 5000; // 2 seconds

/* Display resolution */
static const uint16_t screenWidth  = 480;
static const uint16_t screenHeight = 480;

/* LVGL draw buffer */
static lv_disp_draw_buf_t draw_buf;
static lv_color_t buf[2][screenWidth * 10];

/* Display flush callback */
void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
    if (tft.getStartCount() == 0)
    {
        tft.startWrite();
        tft.pushImageDMA(area->x1,
                         area->y1,
                         area->x2 - area->x1 + 1,
                         area->y2 - area->y1 + 1,
                         (lgfx::swap565_t *)&color_p->full);
        tft.endWrite();
    }
    lv_disp_flush_ready(disp);
}

/* Touchpad read callback */
void my_touchpad_read(lv_indev_drv_t *indev_driver, lv_indev_data_t *data)
{
    uint16_t touchX, touchY;
    data->state = LV_INDEV_STATE_REL;

    if (tft.getTouch(&touchX, &touchY))
    {
        data->state = LV_INDEV_STATE_PR;
        data->point.x = touchX;
        data->point.y = touchY;
    }
}

// // --- SHT20 read functions ---
// float readSHT20Temperature()
// {
//     SHTWire.beginTransmission(SHT20_ADDR);
//     SHTWire.write(TRIGGER_TEMP_MEASURE);
//     if (SHTWire.endTransmission() != 0) return shtTemperature;

//     delay(85); // Wait for conversion

//     SHTWire.requestFrom(SHT20_ADDR, 2, true);
//     if (SHTWire.available() == 2)
//     {
//         uint16_t raw = (SHTWire.read() << 8) | SHTWire.read();
//         raw &= ~0x0003;
//         return -46.85 + 175.72 * (raw / 65536.0);
//     }
//     return shtTemperature;
// }

// float readSHT20Humidity()
// {
//     SHTWire.beginTransmission(SHT20_ADDR);
//     SHTWire.write(TRIGGER_HUMI_MEASURE);
//     if (SHTWire.endTransmission() != 0) return shtHumidity;

//     delay(29); // Wait for conversion

//     SHTWire.requestFrom(SHT20_ADDR, 2, true);
//     if (SHTWire.available() == 2)
//     {
//         uint16_t raw = (SHTWire.read() << 8) | SHTWire.read();
//         raw &= ~0x0003;
//         return -6 + 125.0 * (raw / 65536.0);
//     }
//     return shtHumidity;
// }

// --- LM35 read function ---
float readLM35Temperature()
{
    int adcValue = analogRead(LM35_PIN);
    float voltage = (adcValue / ADC_RESOLUTION) * ADC_REF_VOLTAGE; // Volts
    return voltage * 100.0; // 10 mV per °C
}

void setup()
{
    tft.begin();
    lv_init();

    // Initialize LVGL draw buffer
    lv_disp_draw_buf_init(&draw_buf, buf[0], buf[1], screenWidth * 10);

    // Display driver
    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res = screenWidth;
    disp_drv.ver_res = screenHeight;
    disp_drv.flush_cb = my_disp_flush;
    disp_drv.draw_buf = &draw_buf;
    lv_disp_drv_register(&disp_drv);

    // Input driver
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_POINTER;
    indev_drv.read_cb = my_touchpad_read;
    lv_indev_drv_register(&indev_drv);

    ui_init();

    Serial.begin(115200);

    // --- Initialize separate I2C bus for SHT20 ---
    // SHTWire.begin(19, 20, 100000); // SDA = IO19, SCL = IO20, 100kHz

    // --- Initialize LM35 ADC ---
    analogReadResolution(12);  // ESP32 default = 12 bits
}

void loop()
{
    // Periodically update sensor values
    if (millis() - lastSensorUpdate >= sensorUpdateInterval)
    {
        lastSensorUpdate = millis();

        // --- Read from SHT20 ---
        // shtTemperature = readSHT20Temperature();
        // shtHumidity = readSHT20Humidity();

        // --- Read from LM35 ---
        lm35Temperature = readLM35Temperature();

        // Update LVGL variable (you can choose SHT20 or LM35 here)
        eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_ACT_TEMP, eez::Value((int)lm35Temperature));
        // eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_ACT_TEMP, eez::Value((int)shtTemperature)); // alternative

        writeSerial(0x05, (uint8_t)lm35Temperature);
        // Serial.write(0x05);
        // Serial.write((uint8_t)lm35Temperature);
        // Serial.printf("SHT20 Temp: %.2f C, Hum: %.2f %% | LM35 Temp: %.2f C\n",
        //               shtTemperature, shtHumidity, lm35Temperature);
    }

    sendVariableValue();
    receiveVariableValue();

    ui_tick();
    lv_timer_handler();
    delay(1);
}

/* Receive variable values from UART */
void receiveVariableValue()
{
    if (Serial.available() > 1)
    {
        uint8_t data0 = Serial.read();
        uint8_t data1 = Serial.read();
        uint8_t data2 = Serial.read();
        uint8_t data3 = Serial.read();
        if((data0  == 0xAA) && (data3 == 0x55))
        {
        switch (data1)
        {
            case 1: // On/Off
                switchState = data2 & 0x01;
                eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SWITCH_STATE, eez::Value(switchState));
                break;
            case 2: // Mode
                mode = (data2 > 4) ? 4 : data2;
                eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_MODE, eez::Value(mode));
                break;
            case 3: // Fan speed
                fanMode = (data2 > 3) ? 3 : data2;
                eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_FAN_MODE, eez::Value(fanMode));
                break;
            case 4: // Set Temperature
                setTemp = data2;
                eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_SET_TEMP, eez::Value(setTemp));
                break;
            case 5: // Actual Temperature
                actTemp = data2;
                eez::flow::setGlobalVariable(FLOW_GLOBAL_VARIABLE_ACT_TEMP, eez::Value(actTemp));
                break;
        }
        }
    }
}

/* Send variable values over UART */
void sendVariableValue()
{
    eez::Value switchStateValue = eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_SWITCH_STATE);
    switchState = switchStateValue.toBool();
    if (switchState != prv_switchState)
    {
        writeSerial(0x01, switchState);
        // Serial.write(0x01);
        // Serial.write(switchState);
        prv_switchState = switchState;
    }

    eez::Value switchModeValue = eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_MODE);
    mode = switchModeValue.toInt32();
    if (mode != prv_mode)
    {
        writeSerial(0x02, mode);
        // Serial.write(0x02);
        // Serial.write(mode);
        prv_mode = mode;
    }

    eez::Value switchfanModeValue = eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_FAN_MODE);
    fanMode = switchfanModeValue.toInt32();
    if (fanMode != prv_fanMode)
    {
        writeSerial(0x03, fanMode);
        // Serial.write(0x03);
        // Serial.write(fanMode);
        prv_fanMode = fanMode;
    }

    eez::Value switchsetValue = eez::flow::getGlobalVariable(FLOW_GLOBAL_VARIABLE_SET_TEMP);
    setTemp = switchsetValue.toInt32();
    if (setTemp != prv_setTemp)
    {
        writeSerial(0x04, setTemp);
        // Serial.write(0x04);
        // Serial.write(setTemp);
        prv_setTemp = setTemp;
    }
}
void writeSerial(uint8_t parameter, uint8_t value)
{
    Serial.write(0xAA);
    Serial.write(parameter);
    Serial.write(value);
    Serial.write(0x55);
}
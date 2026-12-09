// Cell voltage alarm
// Reads a 12-bit ADC value (0-4095, 3.3 V reference) measured through
// a 100 kOhm / 47 kOhm voltage divider, converts it to cell voltage in mV,
// and prints "UV" (undervoltage), "OV" (overvoltage) or "OK".
// If the ADC reading is above 4095, prints an out-of-range error.
// Thresholds are inclusive: 2500 mV and 3650 mV are considered OK.

#include <stdio.h>
#include <stdint.h>

#define VREF_MV     3300u   // ADC reference voltage
#define ADC_MAX     4095u   // 12-bit ADC full scale
#define R1_KOHM     100u    // Divider top resistor
#define R2_KOHM     47u     // Divider bottom resistor
#define CELL_UV_MV  2500u   // LFP undervoltage limit
#define CELL_OV_MV  3650u   // LFP overvoltage limit

int main(void) {
    uint16_t adc_raw;

    printf("ADC reading (0 to 4095): ");
    scanf("%hu", &adc_raw);

    if (adc_raw > ADC_MAX) {
        printf("Error: reading out of range\n");
        return 1;
    }

    uint32_t numerator = (uint32_t)adc_raw * VREF_MV * (R1_KOHM + R2_KOHM);
    uint16_t cell_voltage_mv = numerator / (ADC_MAX * R2_KOHM);

    printf("Cell voltage: %u mV\n", cell_voltage_mv);

    if (cell_voltage_mv < CELL_UV_MV) {
        printf("UV\n");
    } else if (cell_voltage_mv > CELL_OV_MV) {
        printf("OV\n");
    } else {
        printf("OK\n");
    }

    return 0;
}

/**
 * @file    pack.c
 * @brief   Reads the cell voltages of a 16S LFP pack and computes the pack voltage.
 *
 * Each cell is sampled by a 12-bit ADC through a resistive divider
 * (R1 = 100 kOhm, R2 = 47 kOhm). Raw readings are converted to millivolts
 * with integer math, and the pack voltage is the sum of all cells.
 * If any reading is invalid, the program reports the faulty cell and stops.
 *
 */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stddef.h>

#define VREF_MV     3300u
#define ADC_MAX     4095u
#define R1_KOHM     100u
#define R2_KOHM     47u
#define NUM_CELLS   16u

int read_cell(uint16_t adc_raw, uint16_t *voltage_mv)
{
    if (voltage_mv == NULL || adc_raw > ADC_MAX) {
        return 1;
    }
    *voltage_mv = (uint16_t)(
        ((uint32_t)adc_raw * VREF_MV * (R1_KOHM + R2_KOHM))
        / (ADC_MAX * R2_KOHM));
    return 0;
}

int main(void)
{
    uint16_t adc_raw[NUM_CELLS] = {1310, 1305, 1318, 1300,1308, 1312, 1307, 1315, 1309, 1311, 1306, 1313, 1304, 1314, 1302, 1316};
    uint16_t cells_mv[NUM_CELLS] = {0};
    uint32_t pack_mv = 0;

    for (uint8_t i = 0; i < NUM_CELLS; i++) {
        if (read_cell(adc_raw[i], &cells_mv[i]) != 0) {
            printf("Error: reading out of range for cell %u\n", (unsigned)(i + 1));
            return 1;
        }
        printf("Cell %u: %u mV\n", (unsigned)(i + 1), (unsigned)cells_mv[i]);
        pack_mv += cells_mv[i];
    }
    printf("Pack voltage: %" PRIu32 " mV\n", pack_mv);
    return 0;
}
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
#include <stddef.h>
#include <inttypes.h>

/* ADC and voltage divider parameters */
#define VREF_MV     3300u   /* ADC reference voltage [mV]           */
#define ADC_MAX     4095u   /* Full-scale count of a 12-bit ADC     */
#define R1_KOHM     100u    /* Divider top resistor [kOhm]          */
#define R2_KOHM     47u     /* Divider bottom resistor [kOhm]       */

/* Pack configuration */
#define NUM_CELLS   16u      /* Cells in series (16S)                 */

/**
 * @brief   Converts a raw ADC reading into a cell voltage.
 *
 * @param   adc_raw     Raw ADC count (valid range 0 to ADC_MAX).
 * @param   voltage_mv  Output: cell voltage [mV]. Not modified on error.
 *
 * @return  0 on success, 1 on sensor fault or NULL pointer.
 */
int read_cell(uint16_t adc_raw, uint16_t *voltage_mv)
{
    if (voltage_mv == NULL || adc_raw > ADC_MAX) {
        return 1;
    }

    /* Multiply before dividing, in 32 bits, to avoid overflow and truncation. */
    *voltage_mv = (uint16_t)(
        ((uint32_t)adc_raw * VREF_MV * (R1_KOHM + R2_KOHM))
        / (ADC_MAX * R2_KOHM));
    return 0;
}

int main(void)
{
    /* Simulated ADC readings; on the STM32 these will come from ADC + DMA. */
    uint16_t adc_raw[NUM_CELLS]  = {1310, 1305, 1318, 1300, 1315, 1308, 1312, 1303, 1317, 1306, 1314, 1309, 1316, 1307, 1313, 1304};
    uint16_t cells_mv[NUM_CELLS] = {0};
    uint32_t pack_mv = 0;   /* 32 bits: a long series string would overflow 16 bits */

    for (uint8_t i = 0; i < NUM_CELLS; i++) {
        if (read_cell(adc_raw[i], &cells_mv[i]) != 0) {
            /* An invalid cell makes the whole pack untrustworthy: stop here. */
            printf("Error: reading out of range for cell %u\n", i + 1);
            return 1;
        }
        printf("Cell %u: %u mV\n", i + 1, cells_mv[i]);   /* Cells numbered from 1 */
        pack_mv += cells_mv[i];
    }

    printf("Pack voltage: %" PRIu32 " mV\n", pack_mv);
    return 0;
}
/**
 * @file    balancing.c
 * @brief   Computes pack statistics and the passive-balancing mask for a 16S LFP pack.
 *
 * Reads sixteen cell voltages from a simulated 12-bit ADC through a resistive
 * divider, then finds the minimum and maximum cell voltages and the spread
 * between them (delta = max - min). A delta above IMBALANCE_LIMIT_MV flags
 * the pack as imbalanced. Every cell more than BALANCE_THRESH_MV above the
 * minimum gets its bleed resistor switched on, encoded as one bit per cell in
 * a 16-bit mask, the same layout as an AFE balancing register.
 *
 * Why it matters: in a series pack the highest cell limits charging and the
 * lowest cell limits discharging, so the pack's usable capacity depends on
 * keeping cells close together. A 16S LFP pack (51.2 V nominal) is the
 * typical 48 V battery used in residential BESS and telecom systems.
 *
 * Build:   gcc -Wall -Wextra balancing.c -o balancing
 * Run:     ./balancing
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>

/* ADC and voltage divider parameters */
#define VREF_MV             3300u   /* ADC reference voltage [mV]         */
#define ADC_MAX             4095u   /* Full-scale count of a 12-bit ADC   */
#define R1_KOHM             100u    /* Divider top resistor [kOhm]        */
#define R2_KOHM             47u     /* Divider bottom resistor [kOhm]     */

/* Pack configuration */
#define NUM_CELLS           16u     /* Cells in series (16S)              */
#define IMBALANCE_LIMIT_MV  30u     /* Max allowed cell spread [mV]       */
#define BALANCE_THRESH_MV   20u     /* Bleed cells this far above min [mV] */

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

/**
 * @brief   Finds the minimum and maximum cell voltages of a pack.
 *
 * @param   cells_mv  Array of cell voltages [mV] (read only).
 * @param   count     Number of cells in the array (must be >= 1).
 * @param   min_mv    Output: lowest cell voltage [mV].
 * @param   max_mv    Output: highest cell voltage [mV].
 */
void pack_stats(const uint16_t *cells_mv, uint8_t count,
                uint16_t *min_mv, uint16_t *max_mv)
{
    /* Start from the first cell, never from 0. */
    uint16_t min = cells_mv[0];
    uint16_t max = cells_mv[0];

    for (uint8_t i = 1; i < count; i++) {
        if (cells_mv[i] < min) {
            min = cells_mv[i];
        }
        if (cells_mv[i] > max) {
            max = cells_mv[i];
        }
    }

    *min_mv = min;
    *max_mv = max;
}

/**
 * @brief   Decides which cells to bleed (passive balancing).
 *
 * @param   cells_mv  Array of cell voltages [mV] (read only).
 * @param   count     Number of cells (max 16, one bit per cell).
 * @param   min_mv    Lowest cell voltage of the pack [mV].
 *
 * @return  Bitmask: bit i = 1 turns on the bleed resistor of cell i+1.
 */
uint16_t compute_balance_mask(const uint16_t *cells_mv, uint8_t count,
                              uint16_t min_mv)
{
    uint16_t mask = 0;   /* Start with every bleed resistor OFF */

    for (uint8_t i = 0; i < count; i++) {
        if (cells_mv[i] > min_mv + BALANCE_THRESH_MV) {
            mask |= (uint16_t)(1u << i);
        }
    }

    return mask;
}

/**
 * @brief   Prints a 16-bit mask in binary, bit 15 (cell 16) first.
 *
 * @param   mask  Balancing mask to print.
 */
void print_mask_binary(uint16_t mask)
{
    for (int8_t bit = 15; bit >= 0; bit--) {
        printf("%u", (mask >> bit) & 1u);   
    }
    printf("\n");
}

int main(void)
{
    /* Simulated ADC readings; on a real BMS an AFE measures each cell. */
    uint16_t adc_raw[NUM_CELLS] = {
        1310, 1305, 1318, 1300,     /* cells  1 to  4 */
        1308, 1311, 1306, 1309,     /* cells  5 to  8 */
        1304, 1312, 1307, 1310,     /* cells  9 to 12 */
        1303, 1309, 1306, 1308      /* cells 13 to 16 */
    };
    uint16_t cells_mv[NUM_CELLS] = {0};
    uint32_t pack_mv  = 0;   /* 32 bits: a 16S pack is ~53 V, close to the 16-bit limit */
    uint16_t min_mv   = 0;
    uint16_t max_mv   = 0;
    uint16_t delta_mv = 0;

    /* Read every cell; an invalid reading makes the pack untrustworthy. */
    for (uint8_t i = 0; i < NUM_CELLS; i++) {
        if (read_cell(adc_raw[i], &cells_mv[i]) != 0) {
            printf("Error: reading out of range for cell %u\n", i + 1);
            return 1;
        }
        printf("Cell %2u: %u mV\n", i + 1, cells_mv[i]);
        pack_mv += cells_mv[i];
    }
    printf("Pack voltage: %" PRIu32 " mV\n", pack_mv);

    /* Pack statistics. No & before cells_mv: an array name is already an address. */
    pack_stats(cells_mv, NUM_CELLS, &min_mv, &max_mv);
    delta_mv = max_mv - min_mv;   /* Never negative, since max >= min */

    printf("Min: %u mV   Max: %u mV   Delta: %u mV\n", min_mv, max_mv, delta_mv);

    if (delta_mv > IMBALANCE_LIMIT_MV) {
        printf("IMBALANCE\n");
    } else {
        printf("BALANCED\n");
    }

    /* Passive balancing decision */
    uint16_t balance_mask = compute_balance_mask(cells_mv, NUM_CELLS, min_mv);
    printf("Balance mask: 0x%04X\n", balance_mask);
    printf("Binary: ");
    print_mask_binary(balance_mask);
    for (uint8_t i = 0; i < NUM_CELLS; i++) {
        if (balance_mask & (1u << i)) {
            printf("Bleeding cell %u\n", i + 1);
        }
    }
    return 0;
}
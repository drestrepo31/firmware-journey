// read a cell voltage through a pointer.
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

#define VREF_MV     3300u
#define ADC_MAX     4095u
#define R1_KOHM     100u
#define R2_KOHM     47u
#define CELL_UV_MV  2500u
#define CELL_OV_MV  3650u

/* Converts a raw ADC reading to cell voltage in mV.
   Returns 0 if OK, 1 if sensor fault (voltage_mv is not modified). */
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
    uint16_t adc_raw;
    uint16_t cell_mv = 0;
    int status;

    printf("Enter ADC raw value (0-4095): ");
    if (scanf("%" SCNu16, &adc_raw) != 1) {
        printf("Error: invalid input\n");
        return 1;
    }

    status = read_cell(adc_raw, &cell_mv);
    if (status == 1) {
        printf("Error: reading out of range\n");
    } else {
        printf("Cell voltage: %u mV\n", cell_mv);
        if (cell_mv < CELL_UV_MV) {
            printf("UV\n");
        } else if (cell_mv > CELL_OV_MV) {
            printf("OV\n");
        } else {
            printf("OK\n");
        }
    }

    return 0;
}
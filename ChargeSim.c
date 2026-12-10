//Charge simulation using a for loop,
//  its purpose is to simulate the charge of a 100 Ah cell at 50 A,
// printing the SOC minute by minute and stopping when reaching 100%

#include <stdio.h>
#include <stdint.h>

#define CAPACITY_AS       360000u   // 100 Ah in ampere-seconds
#define CHARGE_CURRENT_A  50u       // constant charge current
#define STEP_S            60u       // simulation step: 1 minute
#define INITIAL_SOC_PCT   20u

int main(void) {
    uint32_t charge_as = (INITIAL_SOC_PCT * CAPACITY_AS) / 100u;  // initial charge from INITIAL_SOC_PCT
    uint32_t soc_pct   = INITIAL_SOC_PCT;
    uint16_t minute;
   

    for (minute = 0; soc_pct < 100u; minute++) {
        printf("Minute %3u: SoC %3u %%\n", minute, soc_pct);
         charge_as += CHARGE_CURRENT_A * STEP_S;
    if (charge_as > CAPACITY_AS) {
        charge_as = CAPACITY_AS;          // a cell can't hold more than its capacity
    }
    soc_pct = (charge_as * 100u) / CAPACITY_AS;
    }

    printf("Minute %3u: SoC %3u %% - Fully charged!\n", minute, soc_pct);
    printf("Final charge: %u As\n", charge_as);
    return 0;
}
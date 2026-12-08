//un programa que convierta una lectura de un ADC de 12 bits
//  (0 a 4095, referencia 3,3 V) al voltaje real de una celda
//  medida a través de un divisor resistivo de 100 kΩ y 47 kΩ
#include <stdio.h>
#include<stdint.h>
int main(void){
    uint16_t lectura_adc;
    printf("Lectura del ADC (0 a 4095): ");
    scanf("%hu", &lectura_adc);
    uint16_t voltaje_pin = (lectura_adc*3300)/4095;
    uint16_t voltaje_celda = (voltaje_pin *(100 + 47)) / 47;
    printf("El voltaje real de la celda es: %u mV\n", voltaje_celda);
    return 0;

}
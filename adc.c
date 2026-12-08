//un programa que convierta una lectura de un ADC de 12 bits
//  (0 a 4095, referencia 3,3 V) al voltaje real de una celda
//  medida a través de un divisor resistivo de 100 kΩ y 47 kΩ
#include <stdio.h>
int main(void){
    int lectura_adc;
    printf("Lectura del ADC (0 a 4095): ");
    scanf("%d", &lectura_adc);
    float voltaje_pin = (lectura_adc / 4095.0) * 3.3;
    float voltaje_celda = voltaje_pin * ((100.0 + 47.0) / 47.0);
    printf("El voltaje real de la celda es: %.2f V\n", voltaje_celda);
    return 0;

}
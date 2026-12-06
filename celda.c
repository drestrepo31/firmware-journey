//un programa que pida el voltaje nominal y la capacidad en Ah de una celda e imprima su energía en Wh y la corriente a 0,5C y a 1C
#include <stdio.h>
int main(void){
    float voltaje;
    float capacidad;
    printf("Voltaje nominal de la celda (V): ");
    scanf("%f", &voltaje);
    
    printf("Capacidad de la celda (Ah): ");
    scanf("%f", &capacidad);
    
    float energia = voltaje * capacidad;
    printf("La energia de la celda es: %.2f Wh\n", energia);
    float corriente_05C = capacidad * 0.5;
    float corriente_1C = capacidad * 1.0;
    printf("La corriente a 0,5C es: %.2f A\n", corriente_05C);
    printf("La corriente a 1C es: %.2f A\n", corriente_1C);
    return 0;

}
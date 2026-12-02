#include <stdio.h>
#include "boletos.h"

int main (int argc, char *argv[]) {

    int estado[41] = {0};
    int destino[41] = {0};
    int tipo[41] = {0};
    float pagado[41] = {0};
    float totalCobrado = 0;
    float totalDevuelto = 0;
    int opc;

    do{
        printf("\n--- RUTA DEL SOL - SALIDA 08:00 ---\n");
        printf("1.Vender boleto\n");
        printf("2.Mostrar asientos\n");
        printf("3.Consultar asiento\n");
        printf("4.Devolver boleto\n");
        printf("5.Cierre de salida\n");
        printf("6.Salir\n");
        printf(">> ");
        opc = validarFloatRango(1,6);

        switch (opc)
        {
        case 1:
            venderBoleto(estado, destino, tipo, pagado, &totalCobrado);
            break;
        case 2:
            mostrarAsientos(estado);
            break;
        case 3:
            consultarAsiento(estado, destino, tipo, pagado);
            break;
        case 4:
            devolverBoleto(estado, destino, tipo, pagado, &totalDevuelto);
            break;
        case 5:
            cierreSalida(estado, destino, totalCobrado, totalDevuelto);
            break;
        default:
            break;
        }
    }while(opc != 6);

    return 0;
}
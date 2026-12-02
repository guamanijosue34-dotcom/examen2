#include <stdio.h>
#include "boletos.h"

float validarFloatRango(float a, float b){
    float num;
    int val;
    do{
        val = scanf("%f",&num);
        while ((getchar()!='\n'));
        if (num < a || num > b || val != 1)
        {
            printf("Error: el valor ingresado es incorrecto\n");
        }
    }while(num < a || num > b || val != 1);
    return num;
}

float precioDestino(int destino){
    if (destino == 1) return PRECIO_AMBATO;
    if (destino == 2) return PRECIO_RIOBAMBA;
    return PRECIO_CUENCA;
}

void venderBoleto(int *estado, int *destino, int *tipo, float *pagado, float *totalCobrado){
    printf("Ingrese el numero de asiento (1-40): ");
    int asiento = validarFloatRango(1,40);
    if (asiento == 1 || asiento == 2){
        printf("El asiento %d esta reservado, no se vende\n", asiento);
        return;
    }
    if (estado[asiento] == 1){
        printf("El asiento %d ya esta vendido\n", asiento);
        return;
    }
    printf("Destino 1.Ambato 2.Riobamba 3.Cuenca: ");
    int d = validarFloatRango(1,3);
    printf("Tipo 1.Completo 2.Tercera edad 3.Estudiante: ");
    int t = validarFloatRango(1,3);

    float precio = precioDestino(d);
    float descuento = 0;
    if (t == 2) descuento = precio * 0.50;
    if (t == 3) descuento = precio * 0.30;
    float pago = precio - descuento;

    estado[asiento] = 1;
    destino[asiento] = d;
    tipo[asiento] = t;
    pagado[asiento] = pago;
    *totalCobrado = *totalCobrado + pago;

    printf("Precio del pasaje: %.2f\n", precio);
    printf("Descuento: %.2f\n", descuento);
    printf("Pago final: %.2f\n", pago);
    printf("Asiento %d vendido\n", asiento);
}

void mostrarAsientos(int *estado){
    int libres = 0;
    for (int i = 1; i <= TOTAL_ASIENTOS; i++){
        if (i == 1 || i == 2){
            printf("Asiento %d: Reservado\n", i);
        } else if (estado[i] == 1){
            printf("Asiento %d: Vendido\n", i);
        } else {
            printf("Asiento %d: Libre\n", i);
            libres++;
        }
    }
    printf("Quedan libres: %d\n", libres);
}

void consultarAsiento(int *estado, int *destino, int *tipo, float *pagado){
    printf("Ingrese el numero de asiento (1-40): ");
    int asiento = validarFloatRango(1,40);
    if (estado[asiento] == 0){
        printf("El asiento %d esta libre\n", asiento);
        return;
    }
    printf("Asiento %d: ", asiento);
    if (destino[asiento] == 1) printf("Ambato ");
    if (destino[asiento] == 2) printf("Riobamba ");
    if (destino[asiento] == 3) printf("Cuenca ");
    if (tipo[asiento] == 1) printf("Completo ");
    if (tipo[asiento] == 2) printf("Tercera edad ");
    if (tipo[asiento] == 3) printf("Estudiante ");
    printf("Pago: %.2f\n", pagado[asiento]);
}

void devolverBoleto(int *estado, int *destino, int *tipo, float *pagado, float *totalDevuelto){
    printf("Ingrese el numero de asiento (1-40): ");
    int asiento = validarFloatRango(1,40);
    if (estado[asiento] == 0){
        printf("El asiento %d no esta vendido, no se puede devolver\n", asiento);
        return;
    }
    float devolucion = pagado[asiento] * 0.90;
    *totalDevuelto = *totalDevuelto + devolucion;
    printf("Se devuelve: %.2f\n", devolucion);
    printf("La cooperativa se queda: %.2f\n", pagado[asiento] * 0.10);
    estado[asiento] = 0;
    destino[asiento] = 0;
    tipo[asiento] = 0;
    pagado[asiento] = 0;
    printf("Asiento %d libre de nuevo\n", asiento);
}

void cierreSalida(int *estado, int *destino, float totalCobrado, float totalDevuelto){
    int vendidos = 0;
    int ambato = 0, riobamba = 0, cuenca = 0;
    for (int i = 3; i <= TOTAL_ASIENTOS; i++){
        if (estado[i] == 1){
            vendidos++;
            if (destino[i] == 1) ambato++;
            if (destino[i] == 2) riobamba++;
            if (destino[i] == 3) cuenca++;
        }
    }
    printf("Total cobrado: %.2f\n", totalCobrado);
    printf("Total devuelto: %.2f\n", totalDevuelto);
    printf("Caja: %.2f\n", totalCobrado - totalDevuelto);
    printf("Boletos vendidos: %d\n", vendidos);
    printf("Pasajeros a Ambato: %d\n", ambato);
    printf("Pasajeros a Riobamba: %d\n", riobamba);
    printf("Pasajeros a Cuenca: %d\n", cuenca);
    printf("Porcentaje de ocupacion: %.2f%%\n", (vendidos * 100.0) / VENDIBLES);
}
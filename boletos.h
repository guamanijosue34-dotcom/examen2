#define TOTAL_ASIENTOS 40
#define VENDIBLES 38
#define PRECIO_AMBATO 4.50
#define PRECIO_RIOBAMBA 6.00
#define PRECIO_CUENCA 12.00

float validarFloatRango(float a, float b);
float precioDestino(int destino);
void venderBoleto(int *estado, int *destino, int *tipo, float *pagado, float *totalCobrado);
void mostrarAsientos(int *estado);
void consultarAsiento(int *estado, int *destino, int *tipo, float *pagado);
void devolverBoleto(int *estado, int *destino, int *tipo, float *pagado, float *totalDevuelto);
void cierreSalida(int *estado, int *destino, float totalCobrado, float totalDevuelto);
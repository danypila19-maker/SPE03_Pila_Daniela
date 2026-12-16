
#include <stdio.h>

int main() {
    int n;
    int llegada[10], rafaga[10], restante[10];
    int final[10], retorno[10], espera[10], respuesta[10];
    int ejecutado[10] = {0};
    int gantt[1000];

    int tiempo = 0;
    int completados = 0;
    int elegido;
    int cantidad = 0;
    int ultimo = -1;
    int cambios = 0;

    float sumaE = 0, sumaT = 0, sumaR = 0;

    printf("PLANIFICACION SRTF\n");
    printf("Ingrese el numero de procesos: ");
    scanf("%d", &n);

    if (n < 1 || n > 10) {
        printf("Cantidad no valida.\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nProceso P%d\n", i + 1);

        printf("Tiempo de llegada: ");
        scanf("%d", &llegada[i]);

        printf("Tiempo de rafaga: ");
        scanf("%d", &rafaga[i]);

        restante[i] = rafaga[i];
    }

    while (completados < n) {

        elegido = -1;

        for (int i = 0; i < n; i++) {

            if (llegada[i] <= tiempo && restante[i] > 0) {

                if (elegido == -1 ||
                    restante[i] < restante[elegido]) {
                    elegido = i;
                }
                else if (restante[i] == restante[elegido]) {
                    if (llegada[i] < llegada[elegido]) {
                        elegido = i;
                    }
                }
            }
        }

        if (elegido == -1) {
            gantt[cantidad] = -1;
            cantidad++;
            tiempo++;
            ultimo = -1;
        }
        else {

            if (ultimo != elegido && ultimo != -1) {
                cambios++;
            }

            ultimo = elegido;

            if (ejecutado[elegido] == 0) {
                respuesta[elegido] =
                    tiempo - llegada[elegido];
                ejecutado[elegido] = 1;
            }

            gantt[cantidad] = elegido;
            cantidad++;

            restante[elegido]--;
            tiempo++;

            if (restante[elegido] == 0) {
                final[elegido] = tiempo;

                retorno[elegido] =
                    final[elegido] - llegada[elegido];

                espera[elegido] =
                    retorno[elegido] - rafaga[elegido];

                completados++;
            }
        }
    }

    printf("\nDIAGRAMA DE GANTT\n");
    printf("0");

    for (int i = 0; i < cantidad; i++) {
        if (i == 0 || gantt[i] != gantt[i - 1]) {
            if (gantt[i] == -1) {
                printf(" | LIBRE | %d", i + 1);
            } else {
                printf(" | P%d | %d", gantt[i] + 1, i + 1);
            }
        } else if (i == cantidad - 1) {
            printf(" | %d", i + 1);
        }
    }

    printf("\n\nRESULTADOS\n");
    printf("Proceso\tLlegada\tRafaga\tFinal\tRetorno\tEspera\tRespuesta\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, llegada[i], rafaga[i], final[i],
               retorno[i], espera[i], respuesta[i]);

        sumaE += espera[i];
        sumaT += retorno[i];
        sumaR += respuesta[i];
    }

    printf("\nPROMEDIOS\n");
    printf("Espera promedio: %.2f\n", sumaE / n);
    printf("Retorno promedio: %.2f\n", sumaT / n);
    printf("Respuesta promedio: %.2f\n", sumaR / n);

    printf("Utilizacion CPU: 100%%\n");
    printf("Rendimiento: %.3f\n", (float)n / tiempo);
    printf("Cambios de proceso: %d\n", cambios);

    return 0;
}

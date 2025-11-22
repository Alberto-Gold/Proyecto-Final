#include <stdio.h>

#define MAX_OYENTES 100
#define NUM_CANCIONES 10

// Prototipos
int leerVotos(int votos[][3]);
void calcularPuntajes(int votos[][3], int numOyentes, int puntajes[]);
void encontrarPrimerYSegundo(int puntajes[], int *primero, int *segundo);
void asignarPuntosOyentes(int votos[][3], int numOyentes, int primero, int segundo, int puntosOyente[]);
int encontrarGanador(int puntosOyente[], int numOyentes);

int main() {
    int votos[MAX_OYENTES][3];
    int puntajes[NUM_CANCIONES] = {0};
    int puntosOyente[MAX_OYENTES] = {0};
    int numOyentes, primero, segundo, ganador;

    numOyentes = leerVotos(votos);
    calcularPuntajes(votos, numOyentes, puntajes);
    encontrarPrimerYSegundo(puntajes, &primero, &segundo);
    asignarPuntosOyentes(votos, numOyentes, primero, segundo, puntosOyente);
    ganador = encontrarGanador(puntosOyente, numOyentes);

    printf("\nLa canción más votada es: %d\n", primero);
    printf("La segunda canción más votada es: %d\n", segundo);
    printf("El ganador del concurso es el oyente número: %d\n", ganador + 1);

    return 0;
}

// 1) Leer votos hasta -1
int leerVotos(int votos[][3]) {
    int i = 0;
    printf("Introduce los votos de los oyentes en grupos de 3 (-1 para terminar):\n");

    while (i < MAX_OYENTES) {
        printf("Oyente %d: ", i + 1);
        scanf("%d", &votos[i][0]);

        if (votos[i][0] == -1)
            break;

        scanf("%d %d", &votos[i][1], &votos[i][2]);
        i++;
    }

    return i;
}

// 2) Calcular puntajes por canción
void calcularPuntajes(int votos[][3], int numOyentes, int puntajes[]) {
    for (int i = 0; i < numOyentes; i++) {
        puntajes[votos[i][0]] += 3;
        puntajes[votos[i][1]] += 2;
        puntajes[votos[i][2]] += 1;
    }
}

// 2) Encontrar primera y segunda canción más votada
void encontrarPrimerYSegundo(int puntajes[], int *primero, int *segundo) {
    int max1 = -1, max2 = -1;

    for (int i = 0; i < NUM_CANCIONES; i++) {
        if (puntajes[i] > max1) {
            max2 = max1;
            *segundo = *primero;
            max1 = puntajes[i];
            *primero = i;
        } else if (puntajes[i] > max2) {
            max2 = puntajes[i];
            *segundo = i;
        }
    }
}

// 3) Asignar puntos a los oyentes
void asignarPuntosOyentes(int votos[][3], int numOyentes, int primero, int segundo, int puntosOyente[]) {
    for (int i = 0; i < numOyentes; i++) {
        int tienePrimero = 0, tieneSegundo = 0;

        for (int j = 0; j < 3; j++) {
            if (votos[i][j] == primero)
                tienePrimero = 1;
            if (votos[i][j] == segundo)
                tieneSegundo = 1;
        }

        if (tienePrimero)
            puntosOyente[i] += 30;
        if (tieneSegundo)
            puntosOyente[i] += 20;
        if (tienePrimero && tieneSegundo)
            puntosOyente[i] += 10;
    }
}

// 3) Encontrar oyente ganador
int encontrarGanador(int puntosOyente[], int numOyentes) {
    int max = -1, ganador = 0;

    for (int i = 0; i < numOyentes; i++) {
        if (puntosOyente[i] > max) {
            max = puntosOyente[i];
            ganador = i;
        }
    }
    return ganador;
}

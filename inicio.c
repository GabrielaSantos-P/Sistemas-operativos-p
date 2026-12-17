
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

typedef struct {
    int id;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
} Process;

// ==========================================
// FUNCION PARA CAPTURAR PROCESOS
// ==========================================

void capturarProcesos(Process p[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nProceso P%d\n", i + 1);

        printf("Tiempo de llegada: ");
        scanf("%d", &p[i].arrivalTime);

        printf("Tiempo de ejecucion: ");
        scanf("%d", &p[i].burstTime);

        if (p[i].arrivalTime < 0 || p[i].burstTime <= 0) {
            printf("Datos invalidos.\n");
            exit(1);
        }

        p[i].id = i + 1;
        p[i].remainingTime = p[i].burstTime;
        p[i].completionTime = 0;
        p[i].waitingTime = 0;
        p[i].turnaroundTime = 0;
    }
}

// ==========================================
// FUNCION PARA MOSTRAR RESULTADOS
// ==========================================

void resultados(Process p[], int n) {
    double totalWT = 0, totalTAT = 0;

    printf("\n============================================\n");
    printf(" PROCESO\tCT\tWT\tTAT\n");
    printf("============================================\n");

    for (int i = 0; i < n; i++) {
        printf(" P%d\t\t%d\t%d\t%d\n",
            p[i].id,
            p[i].completionTime,
            p[i].waitingTime,
            p[i].turnaroundTime);

        totalWT += p[i].waitingTime;
        totalTAT += p[i].turnaroundTime;
    }

    printf("\nPromedio WT: %.2f\n", totalWT / n);
    printf("Promedio TAT: %.2f\n", totalTAT / n);
}

// ==========================================
// FCFS
// ==========================================

void FCFS(Process p[], int n) {
    printf("\n========== ALGORITMO FCFS ==========\n");

    int tiempo = 0;

    for (int i = 0; i < n; i++) {
        if (tiempo < p[i].arrivalTime)
            tiempo = p[i].arrivalTime;

        tiempo += p[i].burstTime;

        p[i].completionTime = tiempo;
        p[i].turnaroundTime = tiempo - p[i].arrivalTime;
        p[i].waitingTime = p[i].turnaroundTime - p[i].burstTime;
    }

    resultados(p, n);
}

// ==========================================
// SJF NO EXPROPIATIVO
// ==========================================

void SJF(Process p[], int n) {
    printf("\n========== ALGORITMO SJF ==========\n");

    int tiempo = 0;
    int completados = 0;
    int terminado[n];

    for (int i = 0; i < n; i++)
        terminado[i] = 0;

    while (completados < n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (!terminado[i] &&
                p[i].arrivalTime <= tiempo) {

                if (idx == -1 ||
                    p[i].burstTime < p[idx].burstTime) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            tiempo++;
            continue;
        }

        tiempo += p[idx].burstTime;

        p[idx].completionTime = tiempo;
        p[idx].turnaroundTime =
            tiempo - p[idx].arrivalTime;

        p[idx].waitingTime =
            p[idx].turnaroundTime - p[idx].burstTime;

        terminado[idx] = 1;
        completados++;
    }

    resultados(p, n);
}

// ==========================================
// ROUND ROBIN
// ==========================================

void RoundRobin(Process p[], int n) {
    printf("\n========== ALGORITMO ROUND ROBIN ==========\n");

    int quantum;

    printf("Ingrese el quantum: ");
    scanf("%d", &quantum);

    if (quantum <= 0) {
        printf("Quantum invalido.\n");
        return;
    }

    int tiempo = 0;
    int completados = 0;

    while (completados < n) {
        int ejecuto = 0;

        for (int i = 0; i < n; i++) {
            if (p[i].remainingTime > 0 &&
                p[i].arrivalTime <= tiempo) {

                ejecuto = 1;

                if (p[i].remainingTime > quantum) {
                    tiempo += quantum;
                    p[i].remainingTime -= quantum;
                } else {
                    tiempo += p[i].remainingTime;
                    p[i].remainingTime = 0;

                    p[i].completionTime = tiempo;

                    p[i].turnaroundTime =
                        tiempo - p[i].arrivalTime;

                    p[i].waitingTime =
                        p[i].turnaroundTime - p[i].burstTime;

                    completados++;
                }
            }
        }

        if (!ejecuto)
            tiempo++;
    }

    resultados(p, n);
}

// ==========================================
// SEMAFOROS
// ==========================================

sem_t semaforo;

void* proceso(void* arg) {
    int id = *(int*)arg;

    printf("\nProceso P%d esperando semaforo...\n", id);

    sem_wait(&semaforo);

    printf("Proceso P%d entrando a seccion critica.\n", id);

    sleep(2);

    printf("Proceso P%d saliendo de seccion critica.\n", id);

    sem_post(&semaforo);

    return NULL;
}

void Semaforos() {
    printf("\n========== SEMAFOROS ==========\n");

    int n;

    printf("Ingrese el numero de procesos: ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Numero de procesos invalido.\n");
        return;
    }

    pthread_t hilos[n];
    int ids[n];

    sem_init(&semaforo, 0, 1);

    for (int i = 0; i < n; i++) {
        ids[i] = i + 1;
        pthread_create(&hilos[i], NULL, proceso, &ids[i]);
    }

    for (int i = 0; i < n; i++) {
        pthread_join(hilos[i], NULL);
    }

    sem_destroy(&semaforo);

    printf("\nTodos los procesos terminaron.\n");
}

// ==========================================
// PROGRAMA PRINCIPAL CON SWITCH
// ==========================================

int main() {
    int opcion;
    int n;

    do {
        printf("\n====================================\n");
        printf("       MENU DE ALGORITMOS\n");
        printf("====================================\n");
        printf("1. FCFS\n");
        printf("2. SJF\n");
        printf("3. SEMAFOROS\n");
        printf("4. ROUND ROBIN\n");
        printf("5. SALIR\n");
        printf("====================================\n");

        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        switch (opcion) {

            case 1: {
                printf("\n========== FCFS ==========\n");

                printf("Numero de procesos: ");
                scanf("%d", &n);

                if (n <= 0 || n > 100) {
                    printf("Numero invalido.\n");
                    break;
                }

                Process p[n];
                capturarProcesos(p, n);
                FCFS(p, n);
                break;
            }

            case 2: {
                printf("\n========== SJF ==========\n");

                printf("Numero de procesos: ");
                scanf("%d", &n);

                if (n <= 0 || n > 100) {
                    printf("Numero invalido.\n");
                    break;
                }

                Process p[n];
                capturarProcesos(p, n);
                SJF(p, n);
                break;
            }

            case 3:
                Semaforos();
                break;

            case 4: {
                printf("\n========== ROUND ROBIN ==========\n");

                printf("Numero de procesos: ");
                scanf("%d", &n);

                if (n <= 0 || n > 100) {
                    printf("Numero invalido.\n");
                    break;
                }

                Process p[n];
                capturarProcesos(p, n);
                RoundRobin(p, n);
                break;
            }

            case 5:
                printf("\nSaliendo del programa...\n");
                break;

            default:
                printf("\nOpcion no valida.\n");
        }

    } while (opcion != 5);

    return 0;
}

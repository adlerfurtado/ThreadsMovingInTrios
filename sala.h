#ifndef SALA_H
#define SALA_H

#include <pthread.h>

#define MAX_SALAS 11 // Para comportar salas de 1 a 10
#define MAX_TRAJETO 20

typedef struct {
    int ocupada;         // 1 se o trio está usando a sala, 0 se livre
    int esperando;       // Threads na fila
    int faltam_entrar;   // Controle do trio (3 -> 0)
    int faltam_sair;     // Controle da liberação (3 -> 0)
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} Sala;

typedef struct {
    int id;
    int tempo_inicial;
    int n_salas;
    int trajeto[MAX_TRAJETO];
    int tempos[MAX_TRAJETO];
} ThreadData;

// Funções globais
void entra(int s);
void sai(int s);
void passa_tempo(int tid, int sala, int decimos);

#endif
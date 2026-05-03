#include <stdio.h>
#include <stdlib.h>
#include "sala.h"

Sala salas[MAX_SALAS];

void* thread_func(void* arg) {
    ThreadData* t = (ThreadData*)arg;
    passa_tempo(t->id, 0, t->tempo_inicial);

    int sala_anterior = -1;
    for (int i = 0; i < t->n_salas; i++) {
        int s = t->trajeto[i];
        
        entra(s);
        if (sala_anterior != -1) {
            sai(sala_anterior);
        }
        
        passa_tempo(t->id, s, t->tempos[i]);
        sala_anterior = s;
    }

    if (sala_anterior != -1) {
        sai(sala_anterior);
    }
    return NULL;
}

int main() {
    int S, T;
    if (scanf("%d %d", &S, &T) != 2) return 1;

    for (int i = 1; i <= S; i++) {
        salas[i].ocupada = 0;
        salas[i].esperando = 0;
        salas[i].faltam_entrar = 0;
        salas[i].faltam_sair = 0;
        pthread_mutex_init(&salas[i].mutex, NULL);
        pthread_cond_init(&salas[i].cond, NULL);
    }

    pthread_t threads[T];
    ThreadData* dados = malloc(sizeof(ThreadData) * T);

    for (int i = 0; i < T; i++) {
        scanf("%d %d %d", &dados[i].id, &dados[i].tempo_inicial, &dados[i].n_salas);
        for (int j = 0; j < dados[i].n_salas; j++) {
            scanf("%d %d", &dados[i].trajeto[j], &dados[i].tempos[j]);
        }
        pthread_create(&threads[i], NULL, thread_func, &dados[i]);
    }

    for (int i = 0; i < T; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 1; i <= S; i++) {
        pthread_mutex_destroy(&salas[i].mutex);
        pthread_cond_destroy(&salas[i].cond);
    }
    free(dados);

    return 0;
}
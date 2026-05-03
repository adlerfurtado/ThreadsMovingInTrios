#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sala.h"

extern Sala salas[MAX_SALAS];

void entra(int s) {
    pthread_mutex_lock(&salas[s].mutex);
    salas[s].esperando++;

    while (1) {
        // Se a sala está vazia e tem um trio pronto, o primeiro do trio abre a sala
        if (salas[s].ocupada == 0 && salas[s].esperando >= 3) {
            salas[s].ocupada = 1;
            salas[s].faltam_entrar = 3;
            salas[s].faltam_sair = 3;
            pthread_cond_broadcast(&salas[s].cond);
        }

        // Verifica se faz parte do trio que recebeu permissão
        if (salas[s].faltam_entrar > 0) {
            salas[s].faltam_entrar--;
            salas[s].esperando--;
            break;
        }

        pthread_cond_wait(&salas[s].cond, &salas[s].mutex);
    }
    pthread_mutex_unlock(&salas[s].mutex);
}

void sai(int s) {
    pthread_mutex_lock(&salas[s].mutex);
    
    salas[s].faltam_sair--;
    
    // A sala só fica disponível para o PRÓXIMO trio quando o ÚLTIMO do trio atual sai
    if (salas[s].faltam_sair == 0) {
        salas[s].ocupada = 0;
        pthread_cond_broadcast(&salas[s].cond);
    }
    
    pthread_mutex_unlock(&salas[s].mutex);
}

void passa_tempo(int tid, int sala, int decimos) {
    struct timespec zzz, agora;
    static struct timespec inicio = {0, 0};
    int tstamp;

    if ((inicio.tv_sec == 0) && (inicio.tv_nsec == 0)) {
        clock_gettime(CLOCK_REALTIME, &inicio);
    }

    zzz.tv_sec = decimos / 10;
    zzz.tv_nsec = (decimos % 10) * 100L * 1000000L;

    if (sala == 0) {
        nanosleep(&zzz, NULL);
        return;
    }

    clock_gettime(CLOCK_REALTIME, &agora);
    tstamp = (10 * agora.tv_sec + agora.tv_nsec / 100000000L) -
             (10 * inicio.tv_sec + inicio.tv_nsec / 100000000L);
    printf("%3d [ %2d @%2d z%4d\n", tstamp, tid, sala, decimos);

    nanosleep(&zzz, NULL);

    clock_gettime(CLOCK_REALTIME, &agora);
    tstamp = (10 * agora.tv_sec + agora.tv_nsec / 100000000L) -
             (10 * inicio.tv_sec + inicio.tv_nsec / 100000000L);
    printf("%3d ) %2d @%2d\n", tstamp, tid, sala);
}
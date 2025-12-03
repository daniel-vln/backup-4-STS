#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "baralho.h"

void criar_acoes_inimigo(Inimigo* inimigo) {
    if (inimigo->tipo == 1) { // FRACO
        inimigo->qtd_acoes = 2;
        inimigo->acoes[0].tipo = ATAQUE;
        inimigo->acoes[0].valor = 5 + (rand() % 6);
        inimigo->acoes[1].tipo = DEFESA;
        inimigo->acoes[1].valor = 3 + (rand() % 5);
    } else { // FORTE
        inimigo->qtd_acoes = 3;
        inimigo->acoes[0].tipo = ATAQUE;
        inimigo->acoes[0].valor = 10 + (rand() % 6);
        inimigo->acoes[1].tipo = DEFESA;
        inimigo->acoes[1].valor = 8 + (rand() % 6);
        inimigo->acoes[2].tipo = ATAQUE;
        inimigo->acoes[2].valor = 15 + (rand() % 16);
    }
    inimigo->proxima_acao = 0;
}

void inicializa_inimigos(GameState* gs) {
    int tem_forte = (rand() % 100) < 5; // 5% de chance
    
    // Inimigo 1 (sempre fraco)
    gs->inimigos[0].id = 0;
    gs->inimigos[0].tipo = 1;
    gs->inimigos[0].hp_max = 10 + (rand() % 21);
    gs->inimigos[0].hp_atual = gs->inimigos[0].hp_max;
    gs->inimigos[0].escudo = 0;
    gs->inimigos[0].vivo = 1;
    criar_acoes_inimigo(&gs->inimigos[0]);
    
    // Inimigo 2
    gs->inimigos[1].id = 1;
    gs->inimigos[1].tipo = tem_forte ? 2 : 1;
    gs->inimigos[1].hp_max = tem_forte ? (40 + rand() % 61) : (10 + rand() % 21);
    gs->inimigos[1].hp_atual = gs->inimigos[1].hp_max;
    gs->inimigos[1].escudo = 0;
    gs->inimigos[1].vivo = 1;
    criar_acoes_inimigo(&gs->inimigos[1]);
}

void setup_inicial(GameState* gs) {
    // Cria baralho
    inicializa_baralho(gs);
    
    // Jogador
    gs->hp_jogador = 100;
    gs->energia_jogador = 3;
    gs->escudo_jogador = 0;
    gs->qtd_mao = 0;
    gs->qtd_descarte = 0;
    
    // Copia baralho para pilha de compra
    for(int i = 0; i < gs->qtd_baralho; i++) {
        gs->compra[i] = gs->baralho[i];
    }
    gs->qtd_compra = gs->qtd_baralho;
    
    // Inimigos
    inicializa_inimigos(gs);
}
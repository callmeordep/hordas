#include "hordas.h"

void verificarRecorde(struct Jogador *recorde, FILE *arquivo)
{
    fseek(arquivo, 0, SEEK_SET);
    int i;
    struct Jogador aux;
    recorde->score = 0;
    recorde->nome[0] = '\0';
    while (fscanf(arquivo, "user: %15s | score: %d | onda: %d\n", aux.nome, &aux.score, &i) == 3)
        if (aux.score > recorde->score)
        {
            recorde->score = aux.score;
            strcpy(recorde->nome, aux.nome);
        }
}
void salvarJogo(struct Jogador *jogador, struct Horda *horda, FILE *arquivo)
{
    if (jogador->score > 0)
        fprintf(arquivo, "user: %s | score: %d | onda: %d\n", jogador->nome, jogador->score, horda->onda);
}
void zerarVariaveis(struct Personagem *ch, struct Jogador *jogador, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo)
{
    int i;
    // JOGADOR
    jogador->score = 0;
    ch[0].obj.raio = 10;
    ch[0].obj.posX = SCREEN_WIDTH / 2;
    ch[0].obj.posY = SCREEN_HEIGHT / 2;
    ch[0].obj.speed = 250.0f;
    ch[0].obj.boost = 250.0f;
    ch[0].obj.cor = BLUE;
    ch[0].obj.cor_dano = RED;
    ch[0].obj.active = true;
    ch[0].vida_max = ch[0].vida = 16;
    ch[0].damage = 3;
    // DESATIVANDO INIMIGOS
    for (i = 1; i < MAX_CHARS; i++)
        ch[i].obj.active = false;
    // DESATIVANDO AS BALAS
    for (i = 0; i < MAX_TIROS; i++)
        tiro[i].obj.active = false;
    // ZERANDO HORDA
    horda->onda = 0;
    horda->faltam_nascer = 0;
    horda->vivos = 0;
    // ZERANDO TEMPO
    tempo->onda = 0;
    tempo->frame = 0;
    tempo->dano = 0;
}


#ifndef HORDAS_H
#define HORDAS_H
#include "constantes.h"
#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef enum
{
    NULO,
    ESTADO_DIGITANDO_NOME,
    ESTADO_INICIAR,
    ESTADO_JOGANDO,
    ESTADO_PAUSA,
    ESTADO_FIM_DE_JOGO
} EstadoJogo;
typedef enum
{
    INIMIGO_COMUM,
    INIMIGO_RAPIDO,
    INIMIGO_TANQUE

} TipoInimigo;
struct Som
{
    Sound tiro, digitando, pausa, derrota;
    Sound dano_jogador, dano_inimigo;
    Sound morte_inimigo;
};
struct Musica
{
    Music menu, jogando, derrota;
};
struct Jogador
{
    char nome[16];
    int score;
};
struct Horda
{
    int onda, vivos, faltam_nascer;
    float speed, dano, danototal, vida;
};
struct Objeto
{
    float raio, speed, posX, posY, boost;
    Color cor, cor_dano, origcolor;
    bool active;
};
struct Personagem
{
    TipoInimigo tipo;
    struct Objeto obj;
    float vida, vida_max, damage;
    float dx, dy;
    float flash_dano;
};
struct Tiro
{
    struct Objeto obj;
    float posX_target, posY_target;
};
struct Tempo
{
    float dano, onda, frame, delta, mouse;
};
void digitarNome(struct Jogador *jogador, EstadoJogo *estado, struct Som som);
void verificarRecorde(struct Jogador *recorde, FILE *arquivo);
void salvarJogo(struct Jogador *jogador, struct Horda *horda, FILE *arquivo);
void zerarVariaveis(struct Personagem *ch, struct Jogador *jogador, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo);
void atualizarJogador(struct Personagem *ch, struct Tempo *tempo);
void nascerInimigos(struct Personagem *ch, struct Horda *horda, struct Tempo *tempo);
void colisaoInimigoJogador(struct Personagem *ch, struct Jogador *jogador, struct Jogador *recorde, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo, struct Som som);
void colisaoInimigoInimigo(struct Personagem *ch);
void aplicarDano(struct Personagem *ch, struct Tempo *tempo, EstadoJogo *estado, struct Horda *horda, struct Som som);
void atualizarTiro(struct Tiro *tiro, struct Personagem *ch, Sound som, struct Tempo *tempo);
void atualizarOnda(struct Horda *horda, struct Tempo *tempo, struct Personagem *ch);
void desenhaTelainicio(struct Jogador *jogador);
void desenhaJogo(struct Jogador *jogador, struct Jogador *recorde, struct Personagem *ch, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo);
void desenhaPausa(void);
void desenhaFimdejogo(struct Jogador *jogador, struct Jogador *recorde, struct Horda *horda);
void desenhaTextoCentralizado(const char *texto, int tam_fonte, int margem, Color cor, bool fundo, Color cor_fundo);

#endif
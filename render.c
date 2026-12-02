#include "hordas.h"

void desenhaTelainicio(struct Jogador *jogador)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(DARKGRAY, 0.90f));
    int tam_fonte = 60;
    desenhaTextoCentralizado(TextFormat("DIGITE SEU NOME: %s", jogador->nome), tam_fonte, SCREEN_HEIGHT / 2 - tam_fonte / 2, WHITE, false, WHITE);
}
void desenhaPausa(void)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(DARKGRAY, 0.65f));
    int tam_fonte = 100;
    desenhaTextoCentralizado(TextFormat("PAUSA"), tam_fonte, SCREEN_HEIGHT / 2 - tam_fonte / 2, RED, false, WHITE);
}
void desenhaJogo(struct Jogador *jogador, struct Jogador *recorde, struct Personagem *ch, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo)
{
    int i;
    int tam_fonte;
    Color cor_personagem;
    for (i = 0; i < MAX_CHARS; i++)
        if (ch[i].obj.active)
        {
            if (ch[i].flash_dano > 0)
                cor_personagem = ch[i].obj.cor_dano;
            else
                cor_personagem = ch[i].obj.origcolor;
            DrawCircle(ch[i].obj.posX, ch[i].obj.posY, ch[i].obj.raio, cor_personagem);
            DrawRectangle(ch[i].obj.posX - LARGURA_HEALTHBAR / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                          LARGURA_HEALTHBAR, ALTURA_HEALTHBAR, DARKGRAY);
            if (!i)
                DrawRectangle(ch[i].obj.posX - LARGURA_HEALTHBAR / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                              LARGURA_HEALTHBAR * (ch[i].vida / ch[i].vida_max), ALTURA_HEALTHBAR, DARKGREEN);
            else
                DrawRectangle(ch[i].obj.posX - LARGURA_HEALTHBAR / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                              LARGURA_HEALTHBAR * (ch[i].vida / ch[i].vida_max), ALTURA_HEALTHBAR, RED);
        }
    for (i = 0; i < MAX_TIROS; i++)
        if (tiro[i].obj.active)
            DrawCircle(tiro[i].obj.posX, tiro[i].obj.posY, tiro[i].obj.raio, tiro[i].obj.cor);
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    if (!horda->vivos && !horda->faltam_nascer)
    {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.85f));
        tam_fonte = 100;
        desenhaTextoCentralizado(TextFormat("%.0f", 3.0f - tempo->onda), tam_fonte, SCREEN_HEIGHT / 2 - tam_fonte / 2, WHITE, false, WHITE);
        tam_fonte = 80;
        desenhaTextoCentralizado(TextFormat("ONDA %d", horda->onda + 1), tam_fonte, SCREEN_HEIGHT / 2 - tam_fonte + 140, WHITE, false, WHITE);
    }
    else
    {
        tam_fonte = 30;
        desenhaTextoCentralizado(TextFormat("%s | SCORE: %d", jogador->nome, jogador->score), tam_fonte, 20, WHITE, true, Fade(DARKGRAY, 0.80f));
    }
    if (jogador->score < 10)
    {
        tam_fonte = 20;
        desenhaTextoCentralizado(TextFormat("MOVIMENTAR: WASD ou DIRECIONAIS | ATIRAR: LMB | CORRER: SHIFT"), tam_fonte, SCREEN_HEIGHT - tam_fonte - 40, WHITE, true, Fade(DARKGRAY, 0.80f));
    }
}
void desenhaFimdejogo(struct Jogador *jogador, struct Jogador *recorde, struct Horda *horda)
{

    int tam_fonte;
    tam_fonte = 100;
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.90f));
    desenhaTextoCentralizado(TextFormat("FIM DE JOGO"), tam_fonte, SCREEN_HEIGHT / 2 - tam_fonte / 2, RED, false, WHITE);
    tam_fonte = 30;
    desenhaTextoCentralizado(TextFormat("MAIOR RECORDE: %s | SCORE: %d", recorde->nome, recorde->score), tam_fonte, SCREEN_HEIGHT - tam_fonte - 20, WHITE, false, WHITE);
    tam_fonte = 20;
    desenhaTextoCentralizado(TextFormat("PRESSIONE ESPACO PARA REINICIAR"), 20, SCREEN_HEIGHT / 2 - tam_fonte + 100, RED, false, WHITE);
}
void desenhaTextoCentralizado(const char *texto, int tam_fonte, int altura, Color cor, bool fundo, Color cor_fundo)
{
    int tam_texto = MeasureText(texto, tam_fonte);
    if (fundo)
        DrawRectangle(SCREEN_WIDTH / 2 - tam_texto / 2 - 20, altura - 10, tam_texto + 40, tam_fonte + 20, cor_fundo);
    DrawText(texto, SCREEN_WIDTH / 2 - tam_texto / 2, altura, tam_fonte, cor);
}

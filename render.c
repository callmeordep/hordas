#include "hordas.h"

void desenhaTelainicio(struct Jogador *jogador)
{
    int tam_fonte = 45;
    const char *texto = TextFormat("DIGITE SEU NOME: %s", jogador->nome);
    int tam_texto = MeasureText(texto, tam_fonte);
    float x = SCREEN_WIDTH / 2 - tam_texto / 2;
    float y = SCREEN_HEIGHT / 2 - tam_fonte / 2;
    DrawText(TextFormat(texto), x, y, tam_fonte, BLACK);
}
void desenhaPausa(void)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(DARKGRAY, 0.65f));
    int tam_fonte = 100;
    const char *texto = TextFormat("PAUSA");
    int tam_texto = MeasureText(texto, tam_fonte);
    float x = SCREEN_WIDTH / 2 - tam_texto / 2;
    float y = SCREEN_HEIGHT / 2 - tam_fonte / 2;
    DrawText(TextFormat(texto), x, y, tam_fonte, YELLOW);
}
void desenhaJogo(struct Jogador *jogador, struct Jogador *recorde, struct Personagem *ch, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo)
{
    int i;
    for (i = 0; i < MAX_CHARS; i++)
        if (ch[i].obj.active)
        {
            DrawCircle(ch[i].obj.posX, ch[i].obj.posY, ch[i].obj.raio, ch[i].obj.cor);
            DrawRectangle(ch[i].obj.posX - LARGURA_HEALTHBAR / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                          LARGURA_HEALTHBAR, ALTURA_HEALTHBAR, DARKGRAY);
            DrawRectangle(ch[i].obj.posX - LARGURA_HEALTHBAR / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                          LARGURA_HEALTHBAR * (ch[i].vida / ch[i].vida_max), ALTURA_HEALTHBAR, DARKGREEN);
        }
    for (i = 0; i < MAX_TIROS; i++)
        if (tiro[i].obj.active)
            DrawCircle(tiro[i].obj.posX, tiro[i].obj.posY, tiro[i].obj.raio, tiro[i].obj.cor);
    DrawText(TextFormat("SCORE: %d", jogador->score), 10, 10, 20, GREEN);
    DrawText(TextFormat("BEST SCORE: %d - %s", recorde->score, recorde->nome), 10, 35, 20, GREEN);
    DrawText(TextFormat("Jogador: %s", jogador->nome), 10, 60, 20, GREEN);
    DrawText(TextFormat("ONDA: %d | VIVOS: %d | FALTAM NASCER: %d | PROX ONDA EM: %.0f", horda->onda, horda->vivos, horda->faltam_nascer, 3.0f - tempo->onda), 10, 85, 20, GREEN);
}
void desenhaFimdejogo(void)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.80f));
    int tam_fonte = 100;
    const char *texto = TextFormat("FIM DE JOGO");
    int tam_texto = MeasureText(texto, tam_fonte);
    float x = SCREEN_WIDTH / 2 - tam_texto / 2;
    float y = SCREEN_HEIGHT / 2 - tam_fonte / 2;
    DrawText(TextFormat(texto), x, y, tam_fonte, RED);
}
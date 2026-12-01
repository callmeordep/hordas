#include "hordas.h"

void desenhaTelainicio(struct Jogador *jogador)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(TextFormat("DIGITE SEU NOME: %s", jogador->nome), SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 20, 30, RED);
    EndDrawing();
}
void desenhaPausa(void)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(TextFormat("PAUSA"), SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 20, 60, YELLOW);
    EndDrawing();
}
void desenhaJogo(struct Jogador *jogador, struct Jogador *recorde, struct Personagem *ch, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo)
{
    int i;

    BeginDrawing();
    ClearBackground(RAYWHITE);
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

    EndDrawing();
}
void desenhaFimdejogo(void)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(TextFormat("FIM DE JOGO"), SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 20, 60, RED);
    EndDrawing();
}
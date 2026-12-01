#include "hordas.h"
int main(void)
{
    EstadoJogo estado;
    struct Personagem ch[MAX_CHARS];
    struct Tiro tiro[MAX_TIROS];
    struct Jogador jogador, recorde;
    struct Horda horda;
    struct Tempo tempo;
    jogador.nome[0] = '\0';
    jogador.score = 0;
    FILE *arquivo = fopen("save.txt", "a+");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }
    estado = ESTADO_DIGITANDO_NOME;
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "HORDAS");
    SetTargetFPS(FPSTARGET);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        switch (estado)
        {
        case ESTADO_DIGITANDO_NOME:
            digitarNome(&jogador, &estado);
            desenhaTelainicio(&jogador);
            break;
        case ESTADO_INICIAR:
            verificarRecorde(&recorde, arquivo);
            zerarVariaveis(ch, &jogador, tiro, &horda, &tempo);
            estado = ESTADO_JOGANDO;
            break;
        case ESTADO_JOGANDO:
            tempo.delta = GetFrameTime();
            if (IsKeyPressed(KEY_P))
                estado = ESTADO_PAUSA;
            atualizarOnda(&horda, &tempo, ch);
            atualizarJogador(ch, tempo.delta);
            nascerInimigos(ch, &horda, &tempo);
            colisaoInimigoJogador(ch, &jogador, &recorde, tiro, &horda, &tempo);
            colisaoInimigoInimigo(ch);
            aplicarDano(ch, &tempo, &estado, &horda);
            atualizarTiro(tiro, ch, tempo.delta);
            desenhaJogo(&jogador, &recorde, ch, tiro, &horda, &tempo);
            break;
        case ESTADO_PAUSA:
            if (IsKeyPressed(KEY_P))
                estado = ESTADO_JOGANDO;
            if (horda.vivos && horda.faltam_nascer)
                desenhaJogo(&jogador, &recorde, ch, tiro, &horda, &tempo);
            desenhaPausa();
            break;
        case ESTADO_FIM_DE_JOGO:
            desenhaJogo(&jogador, &recorde, ch, tiro, &horda, &tempo);
            desenhaFimdejogo(&jogador, &recorde, &horda);
            if (IsKeyDown(KEY_SPACE))
            {
                salvarJogo(&jogador, &horda, arquivo);
                estado = ESTADO_INICIAR;
                break;
            }
            break;
        }
        EndDrawing();
    }
    CloseWindow();
    salvarJogo(&jogador, &horda, arquivo);
    fclose(arquivo);
    return 0;
}

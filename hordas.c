#include "hordas.h"
int main(void)
{
    EstadoJogo estado, estado_anterior;
    struct Personagem ch[MAX_CHARS];
    struct Tiro tiro[MAX_TIROS];
    struct Jogador jogador, recorde;
    struct Horda horda;
    struct Tempo tempo;
    struct Som som;
    struct Musica msc;
    jogador.nome[0] = '\0';
    jogador.score = 0;
    FILE *arquivo = fopen("save.txt", "a+");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }
    estado = ESTADO_DIGITANDO_NOME;
    estado_anterior = NULO;
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "HORDAS");
    SetTargetFPS(FPSTARGET);
    InitAudioDevice();

    som.tiro = LoadSound("sons/tiro.wav");
    som.digitando = LoadSound("sons/digitando.wav");
    som.pausa = LoadSound("sons/pausa.wav");
    som.derrota = LoadSound("sons/derrota.wav");
    som.contagem = LoadSound("sons/contagem.wav");
    som.dano_inimigo = LoadSound("sons/dano_inimigo.wav");
    som.dano_jogador = LoadSound("sons/dano_jogador.wav");
    som.morte_inimigo = LoadSound("sons/morte_inimigo.wav");
    msc.menu = LoadMusicStream("sons/musica_menu.ogg");
    msc.jogando = LoadMusicStream("sons/musica_jogando.mp3");
    while (!WindowShouldClose())
    {

        if (estado != estado_anterior)
        {
            switch (estado)
            {
            case ESTADO_DIGITANDO_NOME:
                PlayMusicStream(msc.menu);
                break;
            case ESTADO_INICIAR:
                StopMusicStream(msc.menu);
                break;
            case ESTADO_JOGANDO:
                PlayMusicStream(msc.jogando);
                break;
            case ESTADO_PAUSA:
                PauseMusicStream(msc.jogando);
                break;
                case ESTADO_FIM_DE_JOGO:
                StopMusicStream(msc.jogando);
                break;
            }
            estado_anterior = estado;
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        switch (estado)
        {
        case ESTADO_DIGITANDO_NOME:
            UpdateMusicStream(msc.menu);
            digitarNome(&jogador, &estado, som);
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
            {
                PlaySound(som.pausa);
                estado = ESTADO_PAUSA;
            }
            UpdateMusicStream(msc.jogando);
            atualizarOnda(&horda, &tempo, ch, som);
            atualizarJogador(ch, &tempo);
            nascerInimigos(ch, &horda, &tempo);
            colisaoInimigoJogador(ch, &jogador, &recorde, tiro, &horda, &tempo, som);
            colisaoInimigoInimigo(ch);
            aplicarDano(ch, &tempo, &estado, &horda);
            atualizarTiro(tiro, ch, tempo.delta, som.tiro);
            desenhaJogo(&jogador, &recorde, ch, tiro, &horda, &tempo);
            if (!ch[0].obj.active)
                PlaySound(som.derrota);
            break;
        case ESTADO_PAUSA:
            if (IsKeyPressed(KEY_P))
                estado = ESTADO_JOGANDO;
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
    UnloadMusicStream(msc.jogando);
    UnloadMusicStream(msc.menu);
    UnloadSound(som.contagem);
    UnloadSound(som.derrota);
    UnloadSound(som.pausa);
    UnloadSound(som.digitando);
    UnloadSound(som.tiro);
    CloseAudioDevice();
    CloseWindow();
    salvarJogo(&jogador, &horda, arquivo);
    fclose(arquivo);
    return 0;
}

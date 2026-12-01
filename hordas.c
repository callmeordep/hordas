#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define MAX_TIROS 50                                                           
#define MAX_CHARS 50
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define LARGURA_HEALTHBAR 30
#define ALTURA_HEALTHBAR 6
#define FPSTARGET 60
#define MARGEM_CONTATO 3.0f
typedef enum
{
    ESTADO_DIGITANDO_NOME,
    ESTADO_INICIAR,
    ESTADO_JOGANDO,
    ESTADO_PAUSA,
    ESTADO_FIM_DE_JOGO
} EstadoJogo;
struct Jogador
{
    char nome[16];
    int score;
};
struct Horda
{
    int onda, vivos, faltam_nascer;
    float speed, dano, danototal;
};
struct Objeto
{
    float raio, speed, posX, posY, boost;
    Color cor, cor_dano, origcolor;
    bool active;
};
struct Personagem
{
    struct Objeto obj;
    float vida, vida_max, damage;
    float dx, dy;
};
struct Tiro
{
    struct Objeto obj;
    float posX_target, posY_target;
};
struct Tempo
{
    float dano, onda, frame, delta;
};
void digitarNome(struct Jogador *jogador, EstadoJogo *estado);
void verificarRecorde(struct Jogador *recorde, FILE *arquivo);
void salvarJogo(struct Jogador *jogador, struct Horda *horda, FILE *arquivo);
void zerarVariaveis(struct Personagem *ch, struct Jogador *jogador, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo);
void atualizarJogador(struct Personagem *ch, float delta);
void nascerInimigos(struct Personagem *ch, struct Horda *horda, struct Tempo *tempo);
void colisaoInimigoJogador(struct Personagem *ch, struct Jogador *jogador, struct Jogador *recorde, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo);
void colisaoInimigoInimigo(struct Personagem *ch);
void aplicarDano(struct Personagem *ch, struct Tempo *tempo, EstadoJogo *estado, struct Horda *horda);
void atualizarTiro(struct Tiro *tiro, struct Personagem *ch, float delta);
void atualizarOnda(struct Horda *horda, struct Tempo *tempo);
void desenhaTelainicio(struct Jogador *jogador);
void desenhaJogo(struct Jogador *jogador, struct Jogador *recorde, struct Personagem *ch, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo);
void desenhaPausa(void);
void desenhaFimdejogo(void);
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
        // ========= UPDATE DE VARIAVEIS ============ //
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
            atualizarOnda(&horda, &tempo);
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
            desenhaPausa();
            break;
        case ESTADO_FIM_DE_JOGO:
            desenhaFimdejogo();
            if (IsKeyDown(KEY_SPACE))
            {
                salvarJogo(&jogador, &horda, arquivo);
                zerarVariaveis(ch, &jogador, tiro, &horda, &tempo);
                estado = ESTADO_INICIAR;
                break;
            }
            break;
        }
    }
    CloseWindow();
    salvarJogo(&jogador, &horda, arquivo);
    fclose(arquivo);
    return 0;
}

void digitarNome(struct Jogador *jogador, EstadoJogo *estado)
{
    int letras, i;
    letras = strlen(jogador->nome);
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (letras > 0)
        {
            jogador->nome[letras - 1] = '\0';
            letras--;
        }
    }
    else if ((IsKeyPressed(KEY_ENTER) && letras > 0) || letras == 15)
    {
        jogador->nome[letras] = '\0';
        *estado = ESTADO_INICIAR;
        printf("chegou aqui e strlen = %d", letras);
    }
    else
    {
        for (i = 33; i < 127 && letras < 15; i++)
        {
            if (IsKeyPressed(i))
            {
                jogador->nome[letras] = i;
                jogador->nome[letras + 1] = '\0';
                letras++;
            }
        }
    }
}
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
void atualizarOnda(struct Horda *horda, struct Tempo *tempo)
{
    if (!horda->faltam_nascer && !horda->vivos)
    {
        tempo->onda += tempo->delta;
        if (tempo->onda >= 3.0f)
        {
            horda->onda++;
            horda->faltam_nascer = 5 + horda->onda * 3;
            horda->dano = 5 + horda->onda * 1.5;
            horda->speed = 150.0f + horda->onda * 0.75f;
            tempo->onda = 0;
            printf("dano: %.1f, speed: %.1f", horda->dano, horda->speed);
        }
    }
}
void atualizarJogador(struct Personagem *ch, float delta)
{
    // ---- VARIAVEIS MAIN Personagem ----
    float direcao, sobreposicao, distX, distY;
    int i;
    ch[0].obj.cor = BLUE;
    ch[0].dx = ch[0].dy = 0;
    // RECEBE A DIRECAO E ATUALIZA A POSICAO
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
        ch[0].dy -= 1;

    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
        ch[0].dy += 1;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
        ch[0].dx -= 1;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
        ch[0].dx += 1;
    direcao = sqrt(ch[0].dx * ch[0].dx + ch[0].dy * ch[0].dy);
    if (direcao > 0)
    {
        ch[0].dx /= direcao;
        ch[0].dy /= direcao;
    }
    if (IsKeyDown(KEY_LEFT_SHIFT))
    {
        ch[0].obj.posX += ch[0].dx * (ch[0].obj.speed + ch[0].obj.boost) * delta;
        ch[0].obj.posY += ch[0].dy * (ch[0].obj.speed + ch[0].obj.boost) * delta;
    }
    else
    {
        ch[0].obj.posX += ch[0].dx * ch[0].obj.speed * delta;
        ch[0].obj.posY += ch[0].dy * ch[0].obj.speed * delta;
    }
    // VERIFICA SE HAVERA COLISAO E REPOSICIONA
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (ch[i].obj.active)
        {
            distX = ch[0].obj.posX - ch[i].obj.posX;
            distY = ch[0].obj.posY - ch[i].obj.posY;
            direcao = sqrt(distX * distX + distY * distY);
            if (direcao < ch[0].obj.raio + ch[i].obj.raio && direcao > 0)
            {
                sobreposicao = ch[0].obj.raio + ch[i].obj.raio - direcao;
                distX /= direcao;
                distY /= direcao;
                ch[0].obj.posX += distX * sobreposicao;
                ch[0].obj.posY += distY * sobreposicao;
            }
        }
    }
    if (ch[0].obj.posX < ch[0].obj.raio)
        ch[0].obj.posX = ch[0].obj.raio;
    if (ch[0].obj.posX > SCREEN_WIDTH - ch[0].obj.raio)
        ch[0].obj.posX = SCREEN_WIDTH - ch[0].obj.raio;

    if (ch[0].obj.posY < ch[0].obj.raio)
        ch[0].obj.posY = ch[0].obj.raio;

    if (ch[0].obj.posY > SCREEN_HEIGHT - ch[0].obj.raio)
        ch[0].obj.posY = SCREEN_HEIGHT - ch[0].obj.raio;
}
void nascerInimigos(struct Personagem *ch, struct Horda *horda, struct Tempo *tempo)
{
    int sort, i;
    tempo->frame += tempo->delta;
    if (horda->faltam_nascer > 0)
    {
        if (tempo->frame >= 1.0f)
        {
            for (i = 1; i < MAX_CHARS; i++)
            {
                if (!ch[i].obj.active)
                {
                    horda->vivos++;
                    horda->faltam_nascer--;
                    ch[i].obj.raio = 10;
                    // LOGICA PRA ESCOLHER O LADO QUE SERA O SPAWN
                    sort = GetRandomValue(0, 3);
                    switch (sort)
                    {
                    case 0:
                        ch[i].obj.posX = 0;
                        ch[i].obj.posY = GetRandomValue(0, SCREEN_HEIGHT);
                        break;
                    case 1:
                        ch[i].obj.posX = SCREEN_WIDTH;
                        ch[i].obj.posY = GetRandomValue(0, SCREEN_HEIGHT);
                        break;
                    case 2:
                        ch[i].obj.posY = 0;
                        ch[i].obj.posX = GetRandomValue(0, SCREEN_WIDTH);
                        break;
                    case 3:
                        ch[i].obj.posY = SCREEN_HEIGHT;
                        ch[i].obj.posX = GetRandomValue(0, SCREEN_WIDTH);
                        break;
                    }
                    // ATRIBUICAO DE CORES
                    sort = GetRandomValue(0, 5);
                    switch (sort)
                    {
                    case 0:
                        ch[i].obj.origcolor = YELLOW;
                        break;
                    case 1:
                        ch[i].obj.origcolor = PURPLE;
                        break;
                    case 2:
                        ch[i].obj.origcolor = BROWN;
                        break;
                    case 3:
                        ch[i].obj.origcolor = PINK;
                        break;
                    case 4:
                        ch[i].obj.origcolor = GOLD;
                        break;
                    case 5:
                        ch[i].obj.origcolor = BEIGE;
                        break;
                    }
                    // ATRIBUICAO DE CARACTERISTICAS GLOBAIS DE INIMIGOS
                    ch[i].damage = horda->dano;
                    ch[i].vida_max = ch[i].vida = 6;
                    ch[i].obj.speed = horda->speed;
                    ch[i].obj.active = true;
                    ch[i].obj.cor_dano = BLACK;
                    break;
                }
            }
            tempo->frame = 0;
        }
    }
}
void colisaoInimigoJogador(struct Personagem *ch, struct Jogador *jogador, struct Jogador *recorde, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo)
{
    float direcao;
    float distX, distY;
    int i, j;
    horda->danototal = 0;
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (!ch[i].obj.active)
            continue;

        ch[i].obj.cor = ch[i].obj.origcolor;
        distX = ch[0].obj.posX - ch[i].obj.posX;
        distY = ch[0].obj.posY - ch[i].obj.posY;
        direcao = sqrt(distX * distX + distY * distY);
        if (direcao < ch[0].obj.raio + ch[i].obj.raio + MARGEM_CONTATO)
        {
            horda->danototal += ch[i].damage;
            ch[i].obj.cor = ch[i].obj.cor_dano;
            ch[0].obj.cor = RED;
        }

        if (direcao > 0)
        {
            distX /= direcao;
            distY /= direcao;
        }
        if (direcao >= ch[0].obj.raio + ch[i].obj.raio)
        {
            ch[i].obj.posX += distX * ch[i].obj.speed * tempo->delta;
            ch[i].obj.posY += distY * ch[i].obj.speed * tempo->delta;
        }
        // LOGICA PRA LIDAR COM A COLISAO ENTRE TIRO E INIMIGO
        for (j = 0; j < MAX_TIROS; j++)
        {
            if (tiro[j].obj.active)
            {
                direcao = sqrt(
                    pow(tiro[j].obj.posX - ch[i].obj.posX, 2) +
                    pow(tiro[j].obj.posY - ch[i].obj.posY, 2));
                if (direcao <= tiro[j].obj.raio + ch[i].obj.raio)
                {
                    tiro[j].obj.active = false;
                    ch[i].obj.cor = ch[i].obj.cor_dano;
                    ch[i].vida -= ch[0].damage;

                    if (ch[i].vida <= 0)
                    {
                        ch[i].obj.active = false;
                        jogador->score++;
                        horda->vivos--;
                        if (jogador->score > recorde->score)
                        {
                            recorde->score = jogador->score;
                            strcpy(recorde->nome, jogador->nome);
                        }
                        break;
                    }
                }
            }
        }
    }
}
void colisaoInimigoInimigo(struct Personagem *ch)
{
    float direcao, sobreposicao;
    float distX, distY;
    int i, j;
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (!ch[i].obj.active)
            continue;
        for (j = i + 1; j < MAX_CHARS; j++)
        {
            if (ch[j].obj.active)
            {
                distX = ch[i].obj.posX - ch[j].obj.posX;
                distY = ch[i].obj.posY - ch[j].obj.posY;
                direcao = sqrt(distX * distX + distY * distY);
                if (direcao < ch[i].obj.raio + ch[j].obj.raio && direcao > 0)
                {
                    sobreposicao = ch[i].obj.raio + ch[j].obj.raio - direcao;
                    sobreposicao /= 2.0f;
                    distX /= direcao;
                    distY /= direcao;
                    ch[i].obj.posX += distX * sobreposicao;
                    ch[i].obj.posY += distY * sobreposicao;
                    ch[j].obj.posX -= distX * sobreposicao;
                    ch[j].obj.posY -= distY * sobreposicao;
                }
            }
        }
    }
}

void aplicarDano(struct Personagem *ch, struct Tempo *tempo, EstadoJogo *estado, struct Horda *horda)
{
    if (horda->danototal > 0)
    {
        tempo->dano += tempo->delta;
        if (tempo->dano >= 0.75f)
        {
            ch[0].vida -= horda->danototal;
            tempo->dano = 0;

            if (ch[0].vida <= 0)
            {
                ch[0].obj.active = false;
                *estado = ESTADO_FIM_DE_JOGO;
            }
        }
    }
    else
        tempo->dano = 0;
}
void atualizarTiro(struct Tiro *tiro, struct Personagem *ch, float delta)
{
    Vector2 mouse = GetMousePosition();
    int i;
    float direcao;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (i = 0; i < MAX_TIROS; i++)
            if (!tiro[i].obj.active)
            {
                tiro[i].obj.posX = ch[0].obj.posX;
                tiro[i].obj.posY = ch[0].obj.posY;
                tiro[i].obj.active = true;
                tiro[i].obj.cor = BLACK;
                tiro[i].obj.speed = 800.0f;
                tiro[i].obj.raio = 4;
                tiro[i].posX_target = mouse.x - ch[0].obj.posX;
                tiro[i].posY_target = mouse.y - ch[0].obj.posY;
                break;
            }
    }
    for (i = 0; i < MAX_TIROS; i++)
    {
        if (tiro[i].obj.active)
        {
            direcao = sqrt(tiro[i].posX_target * tiro[i].posX_target + tiro[i].posY_target * tiro[i].posY_target);

            if (direcao > 0)
            {
                tiro[i].posX_target /= direcao;
                tiro[i].posY_target /= direcao;
            }
            tiro[i].obj.posX += tiro[i].posX_target * tiro[i].obj.speed * delta;
            tiro[i].obj.posY += tiro[i].posY_target * tiro[i].obj.speed * delta;

            if (tiro[i].obj.posX - tiro[i].obj.raio > SCREEN_WIDTH ||
                tiro[i].obj.posX + tiro[i].obj.raio < 0 ||
                tiro[i].obj.posY - tiro[i].obj.raio > SCREEN_HEIGHT ||
                tiro[i].obj.posY + tiro[i].obj.raio < 0)
            {
                tiro[i].obj.active = false;
            }
        }
    }
}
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
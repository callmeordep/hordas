#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define MAX_TIROS 50
#define MAX_CHARS 20
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define largura_healthbar 30
#define altura_healthbar 6
struct Jogador
{
    char nome[16];
    int score, best_score;
};
struct Horda
{
    int onda, vivos, faltam_nascer;
};
struct Objeto
{
    float raio, speed, posX, posY;
    Color cor, cor_dano;
    bool active;
};

struct Personagem
{
    struct Objeto obj;
    float vida, vida_max, damage;
    Color origcolor;
    float dx, dy, distX, distY;
};
struct Tiro
{
    struct Objeto obj;
    float posX_target, posY_target;
};
struct Time
{
    float dano, onda, frame;
};
void digitarNome(struct Jogador *p, bool *nome, bool *iniciar);
bool iniciarJogo(struct Personagem *ch, struct Jogador *p, FILE *arquivo, struct Tiro *tiro, bool iniciar, struct Horda *h, struct Time *tempo);
void atualizarJogador(struct Personagem *ch);
bool atualizarInimigo(struct Personagem *ch, struct Jogador *p, struct Tiro *tiro, struct Horda *h, struct Time *tempo);
void atualizartiro(struct Tiro *tiro, struct Personagem *ch);
void atualizarOnda(struct Horda *h, struct Time *tempo);
void desenhaFormas(struct Jogador *p, struct Personagem *ch, struct Tiro *tiro, struct Horda *h, struct Time *tempo);
void desenhaFimdejogo(void);
void desenhaTelainicio(struct Jogador *p);
int main(void)
{
    bool endgame, start, nameinput;
    endgame = nameinput = start = false;
    // structs declaration
    struct Personagem ch[MAX_CHARS];
    struct Tiro tiro[MAX_TIROS];
    struct Jogador p[3];
    struct Horda h;
    struct Time tempo;
    // -------------
    p[0].nome[0] = '\0';
    // -------------
    FILE *arquivo = fopen("save.txt", "a+");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "HORDAS");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // ========= UPDATE DE VARIAVEIS ============ //
        digitarNome(p, &nameinput, &start);
        if (nameinput)
        {
            if ((IsKeyDown(KEY_SPACE) && endgame) || start)
                endgame = start = iniciarJogo(ch, p, arquivo, tiro, start, &h, &tempo);
            if (!endgame)
            {
                atualizarOnda(&h, &tempo);
                atualizarJogador(ch);
                endgame = atualizarInimigo(ch, p, tiro, &h, &tempo);
                atualizartiro(tiro, ch);
            }
        }
        // ============ MUDANCAS NA TELA ============= //
        if (!nameinput)
            desenhaTelainicio(p);
        else
        {
            if (!endgame)
                desenhaFormas(p, ch, tiro, &h, &tempo);

            else
                desenhaFimdejogo();
        }
    }

    // =========================================== //
    CloseWindow();
    if (p[0].score > 0 && nameinput)
        fprintf(arquivo, "user: %s | score: %d | onda: %d\n", p[0].nome, p[0].score, h.onda);
    fclose(arquivo);
    return 0;
}
void digitarNome(struct Jogador *p, bool *nome, bool *iniciar)
{

    int letras, i;
    letras = strlen(p[0].nome);
    if (!*nome)
    {
        if (IsKeyPressed(KEY_BACKSPACE))
        {
            if (letras > 0)
            {
                p[0].nome[letras - 1] = '\0';
                letras--;
            }
        }
        else if ((IsKeyPressed(KEY_ENTER) && letras > 0) || letras == 15)
        {
            p[0].nome[letras] = '\0';
            *nome = true;
            *iniciar = true;
        }
        else
        {
            for (i = 33; i < 127 && letras < 15; i++)
            {
                if (IsKeyPressed(i))
                {
                    p[0].nome[letras] = i;
                    p[0].nome[letras + 1] = '\0';
                    letras++;
                }
            }
        }
    }
}

bool iniciarJogo(struct Personagem *ch, struct Jogador *p, FILE *arquivo, struct Tiro *tiro, bool iniciar, struct Horda *h, struct Time *tempo)
{
    int i;
    fseek(arquivo, 0, SEEK_SET);
    p[2].best_score = 0;
    p[2].nome[0] = '\0';
    while (fscanf(arquivo, "user: %15s | score: %d | onda: %d\n", p[1].nome, &p[1].best_score, &i) == 3)
    {
        if (p[1].best_score > p[2].best_score)
        {
            p[2].best_score = p[1].best_score;
            strcpy(p[2].nome, p[1].nome);
        }
    }
    if (iniciar)
        p[0].score = 0;
    if (p[0].score > 0)
        fprintf(arquivo, "user: %s | score: %d | onda: %d\n", p[0].nome, p[0].score, h->onda);
    // -------------
    // JOGADOR
    p[0].score = 0;
    ch[0].obj.raio = 10;
    ch[0].obj.posX = SCREEN_WIDTH / 2;
    ch[0].obj.posY = SCREEN_HEIGHT / 2;
    ch[0].obj.speed = 5;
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
    h->onda = h->faltam_nascer = h->vivos = tempo->onda = tempo->frame = tempo->dano = 0;
    return false;
}
void atualizarOnda(struct Horda *h, struct Time *tempo)
{
    if (!h->faltam_nascer && !h->vivos)
    {
        tempo->onda += GetFrameTime();
        if (tempo->onda >= 3.0f)
        {
            h->onda++;
            h->faltam_nascer = 5 + h->onda * 3;
            tempo->onda = 0;
        }
    }
}
void atualizarJogador(struct Personagem *ch)
{
    // ---- VARIAVEIS MAIN Personagem ----
    float direcao, sobreposicao;
    int i;
    ch[0].obj.cor = BLUE;
    ch[0].dx = ch[0].dy = 0;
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
    ch[0].obj.posX += ch[0].dx * ch[0].obj.speed;
    ch[0].obj.posY += ch[0].dy * ch[0].obj.speed;
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (ch[i].obj.active)
        {
            ch[i].distX = ch[0].obj.posX - ch[i].obj.posX;
            ch[i].distY = ch[0].obj.posY - ch[i].obj.posY;
            direcao = sqrt(ch[i].distX * ch[i].distX + ch[i].distY * ch[i].distY);
            if (direcao < ch[0].obj.raio + ch[i].obj.raio && direcao > 0)
            {
                sobreposicao = ch[0].obj.raio + ch[i].obj.raio - direcao;
                ch[i].distX /= direcao;
                ch[i].distY /= direcao;
                ch[0].obj.posX += ch[i].distX * sobreposicao;
                ch[0].obj.posY += ch[i].distY * sobreposicao;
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
bool atualizarInimigo(struct Personagem *ch, struct Jogador *p, struct Tiro *tiro, struct Horda *h, struct Time *tempo)
{
    bool endgame = false;
    float direcao;
    int sort, danototal, i, j;
    tempo->frame += GetFrameTime();
    if (h->faltam_nascer > 0)
    {
        if (tempo->frame >= 1.0f)
        {
            for (i = 1; i < MAX_CHARS; i++)
            {
                if (!ch[i].obj.active)
                {
                    h->vivos++;
                    h->faltam_nascer--;
                    ch[i].obj.raio = 10;
                    // LOGICA PRA ESCOLHER O LADO QUE SER O SPAWN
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
                    sort = GetRandomValue(0, 5);
                    switch (sort)
                    {
                    case 0:
                        ch[i].origcolor = YELLOW;
                        break;
                    case 1:
                        ch[i].origcolor = PURPLE;
                        break;
                    case 2:
                        ch[i].origcolor = BROWN;
                        break;
                    case 3:
                        ch[i].origcolor = PINK;
                        break;
                    case 4:
                        ch[i].origcolor = GOLD;
                        break;
                    case 5:
                        ch[i].origcolor = BEIGE;
                        break;
                    }
                    ch[i].damage = 2;
                    ch[i].vida_max = ch[i].vida = 6;
                    ch[i].obj.speed = 2;
                    ch[i].obj.active = true;
                    ch[i].obj.cor_dano = BLACK;
                    break;
                }
            }
            tempo->frame = 0;
        }
    }
    danototal = 0;
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (!ch[i].obj.active)
            continue;
        ch[i].obj.cor = ch[i].origcolor;
        ch[i].distX = ch[0].obj.posX - ch[i].obj.posX;
        ch[i].distY = ch[0].obj.posY - ch[i].obj.posY;
        direcao = sqrt(ch[i].distX * ch[i].distX + ch[i].distY * ch[i].distY);
        if (direcao < ch[0].obj.raio + ch[i].obj.raio)
        {
            danototal += ch[i].damage;
            ch[i].obj.cor = ch[i].obj.cor_dano;
            ch[0].obj.cor = RED;
        }
        if (direcao > 0)
        {
            ch[i].distX /= direcao;
            ch[i].distY /= direcao;
        }
        if (direcao >= ch[0].obj.raio + ch[i].obj.raio)
        {
            ch[i].obj.posX += ch[i].distX * ch[i].obj.speed;
            ch[i].obj.posY += ch[i].distY * ch[i].obj.speed;
        }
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
                        p[0].score++;
                        h->vivos--;
                        if (p[0].score > p[2].best_score)
                        {
                            p[2].best_score = p[0].score;
                            strcpy(p[2].nome, p[0].nome);
                        }
                        break;
                    }
                }
            }
        }
    }
    if (danototal > 0)
    {
        tempo->dano += GetFrameTime();
        if (tempo->dano >= 0.75f)
        {
            ch[0].vida -= danototal;
            tempo->dano = 0;
            if (ch[0].vida <= 0)
            {
                ch[0].obj.active = false;
                endgame = true;
            }
        }
    }
    return endgame;
}
void atualizartiro(struct Tiro *tiro, struct Personagem *ch)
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
                tiro[i].obj.speed = 8;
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
            tiro[i].obj.posX += tiro[i].posX_target * tiro[i].obj.speed;
            tiro[i].obj.posY += tiro[i].posY_target * tiro[i].obj.speed;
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
void desenhaTelainicio(struct Jogador *p)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(TextFormat("DIGITE SEU NOME: %s", p[0].nome), SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 20, 30, RED);
    EndDrawing();
}
void desenhaFormas(struct Jogador *p, struct Personagem *ch, struct Tiro *tiro, struct Horda *h, struct Time *tempo)
{
    int i;
    BeginDrawing();
    ClearBackground(RAYWHITE);
    for (i = 0; i < MAX_CHARS; i++)
        if (ch[i].obj.active)
        {
            DrawCircle(ch[i].obj.posX, ch[i].obj.posY, ch[i].obj.raio, ch[i].obj.cor);
            DrawRectangle(ch[i].obj.posX - largura_healthbar / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                          largura_healthbar, altura_healthbar, DARKGRAY);
            DrawRectangle(ch[i].obj.posX - largura_healthbar / 2, ch[i].obj.posY - ch[i].obj.raio - 10,
                          largura_healthbar * (ch[i].vida / ch[i].vida_max), altura_healthbar, DARKGREEN);
        }
    for (i = 0; i < MAX_TIROS; i++)
        if (tiro[i].obj.active)
            DrawCircle(tiro[i].obj.posX, tiro[i].obj.posY, tiro[i].obj.raio, tiro[i].obj.cor);
    DrawText(TextFormat("SCORE: %d", p[0].score), 10, 10, 20, GREEN);
    DrawText(TextFormat("BEST SCORE: %d - %s", p[2].best_score, p[2].nome), 10, 35, 20, GREEN);
    DrawText(TextFormat("Jogador: %s", p[0].nome), 10, 60, 20, GREEN);
    DrawText(TextFormat("ONDA: %d | VIVOS: %d | FALTAM NASCER: %d | PROX ONDA EM: %.0f", h->onda, h->vivos, h->faltam_nascer, 3.0f - tempo->onda), 10, 85, 20, GREEN);
    EndDrawing();
}
void desenhaFimdejogo(void)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawText(TextFormat("FIM DE JOGO"), SCREEN_WIDTH / 2 - 200, SCREEN_HEIGHT / 2 - 20, 60, RED);
    EndDrawing();
}
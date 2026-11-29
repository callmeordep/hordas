#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define MAX_BULLETS 50
#define MAX_CHARS 20
struct Player
{
    char nome[16];
    int score, best_score;
};

struct Object
{
    float raio, speed, posX, posY;
    Color cor;
    bool active;
};

struct Character
{
    struct Object obj;
    float vida, vida_max, damage;
    Color origcolor;
    float dx, dy, distX, distY;
};
struct Bullet
{
    struct Object obj;
    float posX_target, posY_target;
};
int main(void)
{
    // GLOBAIS
    const int screenWidth = 1280;
    const int screenHeight = 720;
    Vector2 mouse;
    float direcao, timer, time_tilldamage, timetillwave, largura_healthbar, altura_healthbar, danototal, sobreposicao;
    int i, j, sort, letras, onda, faltam_nascer, vivos;
    bool endgame, start, nameinput;
    Color cor_damage = BLACK;
    timer = time_tilldamage = letras = onda = vivos = faltam_nascer = timetillwave = 0;
    endgame = nameinput = start = false;
    largura_healthbar = 30;
    altura_healthbar = 6;
    // structs declaration
    struct Character ch[MAX_CHARS];
    struct Bullet bullet[MAX_BULLETS];
    struct Player p[3];
    p[0].nome[0] = '\0';
    // -------------
    FILE *arquivo = fopen("save.txt", "a+");
    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo\n");
        return 1;
    }

    InitWindow(screenWidth, screenHeight, "HORDAS");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // ========= UPDATE DE VARIAVEIS ============ //
        if (!nameinput)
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
                nameinput = true;
                start = true;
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
        if (nameinput)
        {
            if ((IsKeyDown(KEY_SPACE) && endgame) || start)
            {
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
                if (start)
                    p[0].score = 0;
                if (p[0].score > 0)
                    fprintf(arquivo, "user: %s | score: %d | onda: %d\n", p[0].nome, p[0].score, onda);
                // -------------
                // JOGADOR
                onda = faltam_nascer = vivos = timetillwave = 0;
                p[0].score = 0;
                ch[0].obj.raio = 10;
                ch[0].obj.posX = screenWidth / 2;
                ch[0].obj.posY = screenHeight / 2;
                ch[0].obj.speed = 5;
                ch[0].obj.cor = BLUE;
                ch[0].obj.active = true;
                ch[0].vida_max = ch[0].vida = 16;
                ch[0].damage = 3;
                // DESATIVANDO INIMIGOS
                for (i = 1; i < MAX_CHARS; i++)
                    ch[i].obj.active = false;
                // DESATIVANDO AS BALAS
                for (i = 0; i < MAX_BULLETS; i++)
                    bullet[i].obj.active = false;
                endgame = false;
                start = false;
            }
            if (!endgame)
            {
                if (!faltam_nascer && !vivos)
                {
                    timetillwave += GetFrameTime();
                    if (timetillwave >= 3.0f)
                    {
                        onda++;
                        faltam_nascer = 5 + onda * 3;
                        timetillwave = 0;
                    }
                }
                // ---- VARIAVEIS MAIN CHARACTER ----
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

                if (ch[0].obj.posX > screenWidth - ch[0].obj.raio)
                    ch[0].obj.posX = screenWidth - ch[0].obj.raio;

                if (ch[0].obj.posY < ch[0].obj.raio)
                    ch[0].obj.posY = ch[0].obj.raio;

                if (ch[0].obj.posY > screenHeight - ch[0].obj.raio)
                    ch[0].obj.posY = screenHeight - ch[0].obj.raio;

                //-----------------------------------------
                // ---- VARIAVEIS INIMIGOS ----
                timer += GetFrameTime();
                if (faltam_nascer > 0)
                {
                    if (timer >= 1.0f)
                    {
                        for (i = 1; i < MAX_CHARS; i++)
                        {
                            if (!ch[i].obj.active)
                            {
                                vivos++;
                                faltam_nascer--;
                                ch[i].obj.raio = 10;
                                // LOGICA PRA ESCOLHER O LADO QUE SER O SPAWN
                                sort = GetRandomValue(0, 3);
                                switch (sort)
                                {
                                case 0:
                                    ch[i].obj.posX = 0;
                                    ch[i].obj.posY = GetRandomValue(0, screenHeight);
                                    break;
                                case 1:
                                    ch[i].obj.posX = screenWidth;
                                    ch[i].obj.posY = GetRandomValue(0, screenHeight);
                                    break;
                                case 2:
                                    ch[i].obj.posY = 0;
                                    ch[i].obj.posX = GetRandomValue(0, screenWidth);
                                    break;
                                case 3:
                                    ch[i].obj.posY = screenHeight;
                                    ch[i].obj.posX = GetRandomValue(0, screenWidth);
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
                                break;
                            }
                        }
                        timer = 0;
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
                        ch[i].obj.cor = cor_damage;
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
                    for (j = 0; j < MAX_BULLETS; j++)
                    {
                        if (bullet[j].obj.active)
                        {
                            direcao = sqrt(
                                pow(bullet[j].obj.posX - ch[i].obj.posX, 2) +
                                pow(bullet[j].obj.posY - ch[i].obj.posY, 2));
                            if (direcao <= bullet[j].obj.raio + ch[i].obj.raio)
                            {
                                bullet[j].obj.active = false;
                                ch[i].obj.cor = cor_damage;
                                ch[i].vida -= ch[0].damage;
                                if (ch[i].vida <= 0)
                                {
                                    ch[i].obj.active = false;
                                    p[0].score++;
                                    vivos--;
                                    if (p[0].score > p[2].best_score)
                                    {
                                        p[2].best_score = p[0].score;
                                        strcpy(p[2].nome, p[0].nome);
                                    }
                                }
                            }
                        }
                    }
                }
                if (danototal > 0)
                {
                    time_tilldamage += GetFrameTime();
                    if (time_tilldamage >= 0.75f)
                    {
                        ch[0].vida -= danototal;
                        time_tilldamage = 0;
                        if (ch[0].vida <= 0)
                        {
                            ch[0].obj.active = false;
                            endgame = true;
                        }
                    }
                }
                //  ----- SHOOTING MECHANICS -----
                mouse = GetMousePosition();
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                {
                    for (i = 0; i < MAX_BULLETS; i++)
                        if (!bullet[i].obj.active)
                        {
                            bullet[i].obj.posX = ch[0].obj.posX;
                            bullet[i].obj.posY = ch[0].obj.posY;
                            bullet[i].obj.active = true;
                            bullet[i].obj.cor = BLACK;
                            bullet[i].obj.speed = 8;
                            bullet[i].obj.raio = 4;
                            bullet[i].posX_target = mouse.x - ch[0].obj.posX;
                            bullet[i].posY_target = mouse.y - ch[0].obj.posY;
                            break;
                        }
                }
                for (i = 0; i < MAX_BULLETS; i++)
                {
                    if (bullet[i].obj.active)
                    {
                        direcao = sqrt(bullet[i].posX_target * bullet[i].posX_target + bullet[i].posY_target * bullet[i].posY_target);
                        if (direcao > 0)
                        {
                            bullet[i].posX_target /= direcao;
                            bullet[i].posY_target /= direcao;
                        }
                        bullet[i].obj.posX += bullet[i].posX_target * bullet[i].obj.speed;
                        bullet[i].obj.posY += bullet[i].posY_target * bullet[i].obj.speed;
                        if (bullet[i].obj.posX - bullet[i].obj.raio > screenWidth ||
                            bullet[i].obj.posX + bullet[i].obj.raio < 0 ||
                            bullet[i].obj.posY - bullet[i].obj.raio > screenHeight ||
                            bullet[i].obj.posY + bullet[i].obj.raio < 0)
                        {
                            bullet[i].obj.active = false;
                        }
                    }
                }
            }
        }
        //------------------------------------------
        // =========================================== //

        // ============ MUDANCAS NA TELA ============= //
        if (!nameinput)
        {
            BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText(TextFormat("DIGITE SEU NOME: %s", p[0].nome), screenWidth / 2 - 200, screenHeight / 2 - 20, 30, RED);
            EndDrawing();
        }
        else
        {
            if (!endgame)
            {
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
                for (i = 0; i < MAX_BULLETS; i++)
                    if (bullet[i].obj.active)
                        DrawCircle(bullet[i].obj.posX, bullet[i].obj.posY, bullet[i].obj.raio, bullet[i].obj.cor);
                DrawText(TextFormat("SCORE: %d", p[0].score), 10, 10, 20, GREEN);
                DrawText(TextFormat("BEST SCORE: %d - %s", p[2].best_score, p[2].nome), 10, 35, 20, GREEN);
                DrawText(TextFormat("PLAYER: %s", p[0].nome), 10, 60, 20, GREEN);
                DrawText(TextFormat("ONDA: %d | VIVOS: %d | FALTAM NASCER: %d | PROX ONDA EM: %.0f", onda, vivos, faltam_nascer, timetillwave), 10, 85, 20, GREEN);
                EndDrawing();
            }
            else
            {
                BeginDrawing();
                ClearBackground(RAYWHITE);
                DrawText(TextFormat("FIM DE JOGO"), screenWidth / 2 - 200, screenHeight / 2 - 20, 60, RED);
                EndDrawing();
            }
        }
    }

    // =========================================== //
    CloseWindow();
    if (p[0].score > 0 && nameinput)
        fprintf(arquivo, "user: %s | score: %d | onda: %d\n", p[0].nome, p[0].score, onda);
    fclose(arquivo);
    return 0;
}
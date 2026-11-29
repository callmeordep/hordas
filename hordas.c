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

struct Character
{
    float raio_char, vida, vida_max, damage;
    Color cor_char, origcolor_char;
    float speed_char, posX_char, posY_char, dx_char, dy_char, distX_char, distY_char;
    bool char_active;
};
struct Bullet
{
    int raio_bullet;
    Color cor_bullet;
    float speed_bullet, posX_bullet, posY_bullet, posX_target, posY_target;
    bool bullet_active;
};
int main(void)
{
    // GLOBAIS
    const int screenWidth = 1280;
    const int screenHeight = 720;
    Vector2 mouse;
    float direcao, timer, time_tilldamage, largura_healthbar, altura_healthbar, danototal, sobreposicao;
    int i, j, sort;
    bool endgame, start;
    Color cor_damage = BLACK;
    timer = time_tilldamage = 0;
    endgame = false;
    start = true;
    largura_healthbar = 30;
    altura_healthbar = 6;
    // structs declaration
    struct Character ch[MAX_CHARS];
    struct Bullet bullet[MAX_BULLETS];
    struct Player p[2];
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
        if ((IsKeyDown(KEY_SPACE) && endgame) || start)
        {
            endgame = false;
            start = false;
            fseek(arquivo, 0, SEEK_SET);
            p[1].best_score = 0;
            while (fscanf(arquivo, "%15s | %d\n", p[1].nome, &p[1].score) == 2)
            {
                if (p[1].score > p[1].best_score)
                    p[1].best_score = p[1].score;
            }
            if (start)
                p[0].score = 0;
            if (p[0].score > 0)
                fprintf(arquivo, "%s | %d\n", p[0].nome, p[0].score);
            // -------------
            // JOGADOR
            p[0].score = 0;
            strcpy(p[0].nome, "Pedro");
            ch[0].raio_char = 10;
            ch[0].posX_char = screenWidth / 2;
            ch[0].posY_char = screenHeight / 2;
            ch[0].speed_char = 5;
            ch[0].cor_char = BLUE;
            ch[0].char_active = true;
            ch[0].vida_max = ch[0].vida = 16;
            ch[0].damage = 3;
            // DESATIVANDO INIMIGOS
            for (i = 1; i < MAX_CHARS; i++)
                ch[i].char_active = false;
            // DESATIVANDO AS BALAS
            for (i = 0; i < MAX_BULLETS; i++)
                bullet[i].bullet_active = false;
            // ---- VARIAVEIS MAIN CHARACTER ----
        }
        if (!endgame)
        {
            ch[0].cor_char = BLUE;
            ch[0].dx_char = ch[0].dy_char = 0;
            if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
                ch[0].dy_char -= 1;
            if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
                ch[0].dy_char += 1;
            if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
                ch[0].dx_char -= 1;
            if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
                ch[0].dx_char += 1;
            direcao = sqrt(ch[0].dx_char * ch[0].dx_char + ch[0].dy_char * ch[0].dy_char);
            if (direcao > 0)
            {
                ch[0].dx_char /= direcao;
                ch[0].dy_char /= direcao;
            }
            ch[0].posX_char += ch[0].dx_char * ch[0].speed_char;
            ch[0].posY_char += ch[0].dy_char * ch[0].speed_char;
            for (i = 1; i < MAX_CHARS; i++)
            {
                if (ch[i].char_active)
                {
                    ch[i].distX_char = ch[0].posX_char - ch[i].posX_char;
                    ch[i].distY_char = ch[0].posY_char - ch[i].posY_char;
                    direcao = sqrt(ch[i].distX_char * ch[i].distX_char + ch[i].distY_char * ch[i].distY_char);
                    if (direcao < ch[0].raio_char + ch[i].raio_char && direcao > 0)
                    {
                        sobreposicao = ch[0].raio_char + ch[i].raio_char - direcao;
                        ch[i].distX_char /= direcao;
                        ch[i].distY_char /= direcao;
                        ch[0].posX_char += ch[i].distX_char * sobreposicao;
                        ch[0].posY_char += ch[i].distY_char * sobreposicao;
                    }
                }
            }

            if (ch[0].posX_char < ch[0].raio_char)
                ch[0].posX_char = ch[0].raio_char;

            if (ch[0].posX_char > screenWidth - ch[0].raio_char)
                ch[0].posX_char = screenWidth - ch[0].raio_char;

            if (ch[0].posY_char < ch[0].raio_char)
                ch[0].posY_char = ch[0].raio_char;

            if (ch[0].posY_char > screenHeight - ch[0].raio_char)
                ch[0].posY_char = screenHeight - ch[0].raio_char;

            //-----------------------------------------
            // ---- VARIAVEIS INIMIGOS ----
            timer += GetFrameTime();
            if (timer >= 1.0f)
            {
                for (i = 1; i < MAX_CHARS; i++)
                {
                    if (!ch[i].char_active)
                    {
                        ch[i].raio_char = 10;
                        // LOGICA PRA ESCOLHER O LADO QUE SER O SPAWN
                        sort = GetRandomValue(0, 3);
                        switch (sort)
                        {
                        case 0:
                            ch[i].posX_char = 0;
                            ch[i].posY_char = GetRandomValue(0, screenHeight);
                            break;
                        case 1:
                            ch[i].posX_char = screenWidth;
                            ch[i].posY_char = GetRandomValue(0, screenHeight);
                            break;
                        case 2:
                            ch[i].posY_char = 0;
                            ch[i].posX_char = GetRandomValue(0, screenWidth);
                            break;
                        case 3:
                            ch[i].posY_char = screenHeight;
                            ch[i].posX_char = GetRandomValue(0, screenWidth);
                            break;
                        }
                        sort = GetRandomValue(0, 5);
                        switch (sort)
                        {
                        case 0:
                            ch[i].origcolor_char = YELLOW;
                            break;
                        case 1:
                            ch[i].origcolor_char = PURPLE;
                            break;
                        case 2:
                            ch[i].origcolor_char = BROWN;
                            break;
                        case 3:
                            ch[i].origcolor_char = PINK;
                            break;
                        case 4:
                            ch[i].origcolor_char = GOLD;
                            break;
                        case 5:
                            ch[i].origcolor_char = BEIGE;
                            break;
                        }
                        ch[i].damage = 2;
                        ch[i].vida_max = ch[i].vida = 6;
                        ch[i].speed_char = 2;
                        ch[i].char_active = true;
                        break;
                    }
                }
                timer = 0;
            }
            danototal = 0;
            for (i = 1; i < MAX_CHARS; i++)
            {
                if (!ch[i].char_active)
                    continue;
                ch[i].cor_char = ch[i].origcolor_char;
                ch[i].distX_char = ch[0].posX_char - ch[i].posX_char;
                ch[i].distY_char = ch[0].posY_char - ch[i].posY_char;
                direcao = sqrt(ch[i].distX_char * ch[i].distX_char + ch[i].distY_char * ch[i].distY_char);
                if (direcao < ch[0].raio_char + ch[i].raio_char)
                {
                    danototal += ch[i].damage;
                    ch[i].cor_char = cor_damage;
                    ch[0].cor_char = RED;
                }
                if (direcao > 0)
                {
                    ch[i].distX_char /= direcao;
                    ch[i].distY_char /= direcao;
                }
                if (direcao >= ch[0].raio_char + ch[i].raio_char)
                {
                    ch[i].posX_char += ch[i].distX_char * ch[i].speed_char;
                    ch[i].posY_char += ch[i].distY_char * ch[i].speed_char;
                }
                for (j = 0; j < MAX_BULLETS; j++)
                {
                    if (bullet[j].bullet_active)
                    {
                        direcao = sqrt(
                            pow(bullet[j].posX_bullet - ch[i].posX_char, 2) +
                            pow(bullet[j].posY_bullet - ch[i].posY_char, 2));
                        if (direcao <= bullet[j].raio_bullet + ch[i].raio_char)
                        {
                            bullet[j].bullet_active = false;
                            ch[i].cor_char = cor_damage;
                            ch[i].vida -= ch[0].damage;
                            if (ch[i].vida <= 0)
                            {
                                ch[i].char_active = false;
                                p[0].score++;
                                printf("score: %d\n", p[0].score);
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
                        ch[0].char_active = false;
                        endgame = true;
                    }
                }
            }
            //  ----- SHOOTING MECHANICS -----
            mouse = GetMousePosition();
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                for (i = 0; i < MAX_BULLETS; i++)
                    if (!bullet[i].bullet_active)
                    {
                        bullet[i].posX_bullet = ch[0].posX_char;
                        bullet[i].posY_bullet = ch[0].posY_char;
                        bullet[i].bullet_active = true;
                        bullet[i].cor_bullet = BLACK;
                        bullet[i].speed_bullet = 8;
                        bullet[i].raio_bullet = 4;
                        bullet[i].posX_target = mouse.x - ch[0].posX_char;
                        bullet[i].posY_target = mouse.y - ch[0].posY_char;
                        break;
                    }
            }
            for (i = 0; i < MAX_BULLETS; i++)
            {
                if (bullet[i].bullet_active)
                {
                    direcao = sqrt(bullet[i].posX_target * bullet[i].posX_target + bullet[i].posY_target * bullet[i].posY_target);
                    if (direcao > 0)
                    {
                        bullet[i].posX_target /= direcao;
                        bullet[i].posY_target /= direcao;
                    }
                    bullet[i].posX_bullet += bullet[i].posX_target * bullet[i].speed_bullet;
                    bullet[i].posY_bullet += bullet[i].posY_target * bullet[i].speed_bullet;
                    if (bullet[i].posX_bullet - bullet[i].raio_bullet > screenWidth ||
                        bullet[i].posX_bullet + bullet[i].raio_bullet < 0 ||
                        bullet[i].posY_bullet - bullet[i].raio_bullet > screenHeight ||
                        bullet[i].posY_bullet + bullet[i].raio_bullet < 0)
                    {
                        bullet[i].bullet_active = false;
                    }
                }
            }
        }
        //------------------------------------------
        // =========================================== //

        // ============ MUDANCAS NA TELA ============= //
        if (!endgame)
        {
            BeginDrawing();
            ClearBackground(RAYWHITE);
            for (i = 0; i < MAX_CHARS; i++)
                if (ch[i].char_active)
                {
                    DrawCircle(ch[i].posX_char, ch[i].posY_char, ch[i].raio_char, ch[i].cor_char);
                    DrawRectangle(ch[i].posX_char - largura_healthbar / 2, ch[i].posY_char - ch[i].raio_char - 10,
                                  largura_healthbar, altura_healthbar, DARKGRAY);
                    DrawRectangle(ch[i].posX_char - largura_healthbar / 2, ch[i].posY_char - ch[i].raio_char - 10,
                                  largura_healthbar * (ch[i].vida / ch[i].vida_max), altura_healthbar, DARKGREEN);
                }
            for (i = 0; i < MAX_BULLETS; i++)
                if (bullet[i].bullet_active)
                    DrawCircle(bullet[i].posX_bullet, bullet[i].posY_bullet, bullet[i].raio_bullet, bullet[i].cor_bullet);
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

    // =========================================== //
    CloseWindow();
    if (p[0].score > 0)
        fprintf(arquivo, "%15s | %d\n", p[0].nome, p[0].score);
    fclose(arquivo);
    return 0;
}
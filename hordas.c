#include <raylib.h>
#include <math.h>
#define MAX_BULLETS 50
#define MAX_CHARS 20
struct Character
{
    int raio_char;
    Color cor_char;
    float speed_char, posX_char, posY_char, dx_char, dy_char, proxX_char, proxY_char, distX_char, distY_char;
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
    // variaveis globais
    const int screenWidth = 1280;
    const int screenHeight = 720;
    Vector2 mouse;
    float direcao;
    int i, j;
    bool pode_mover;
    // structs declaration
    struct Character ch[MAX_CHARS];
    struct Bullet bullet[MAX_BULLETS];
    // --------------
    // variaveis do main character
    ch[0].raio_char = 10;
    ch[0].posX_char = screenWidth / 2;
    ch[0].posY_char = screenHeight / 2;
    ch[0].speed_char = 5;
    ch[0].cor_char = BLUE;
    ch[0].char_active = true;
    // variaveis do inimigo
    ch[1].raio_char = 10;
    ch[1].posX_char = screenWidth / 2;
    ch[1].posY_char = ch[0].raio_char;
    ch[1].speed_char = 2;
    ch[1].char_active = true;

    for (i = 2; i < MAX_CHARS; i++)
        ch[i].char_active = false;
    for (i = 0; i < MAX_BULLETS; i++)
        bullet[i].bullet_active = false;

    InitWindow(screenWidth, screenHeight, "HORDAS");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // ========= UPDATE DE VARIAVEIS ============ //
        // ---- VARIAVEIS MAIN CHARACTER ----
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
        ch[0].proxX_char = ch[0].posX_char + ch[0].dx_char * ch[0].speed_char;
        ch[0].proxY_char = ch[0].posY_char + ch[0].dy_char * ch[0].speed_char;
        pode_mover = true;
        for (i = 1; pode_mover && i < MAX_CHARS; i++)
        {
            if(ch[i].char_active)
            if (sqrt(
                    pow((ch[0].proxX_char - ch[i].posX_char), 2) +
                    pow((ch[0].proxY_char - ch[i].posY_char), 2)) < ch[0].raio_char + ch[i].raio_char)
                pode_mover = false;
        }
        if (pode_mover)
        {
            ch[0].posX_char += ch[0].dx_char * ch[0].speed_char;
            ch[0].posY_char += ch[0].dy_char * ch[0].speed_char;
            if (ch[0].posX_char < ch[0].raio_char)
                ch[0].posX_char = ch[0].raio_char;

            if (ch[0].posX_char > screenWidth - ch[0].raio_char)
                ch[0].posX_char = screenWidth - ch[0].raio_char;

            if (ch[0].posY_char < ch[0].raio_char)
                ch[0].posY_char = ch[0].raio_char;

            if (ch[0].posY_char > screenHeight - ch[0].raio_char)
                ch[0].posY_char = screenHeight - ch[0].raio_char;
        }
        //-----------------------------------------
        // ---- VARIAVEIS INIMIGOS ----
        for (i = 1; i < MAX_CHARS; i++)
        {
            if (!ch[i].char_active)
                continue;
            ch[i].cor_char = ORANGE;
            ch[i].char_active = true;
            ch[i].distX_char = ch[0].posX_char - ch[i].posX_char;
            ch[i].distY_char = ch[0].posY_char - ch[i].posY_char;
            direcao = sqrt(ch[i].distX_char * ch[i].distX_char + ch[i].distY_char * ch[i].distY_char);
            if (direcao < ch[0].raio_char + ch[i].raio_char)
            {
                ch[i].cor_char = BLACK;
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
                if (bullet[j].bullet_active && i != 0)
                {
                    direcao = sqrt(
                        pow(bullet[j].posX_bullet - ch[i].posX_char, 2) +
                        pow(bullet[j].posY_bullet - ch[i].posY_char, 2));
                    if (direcao <= bullet[j].raio_bullet + ch[i].raio_char)
                    {
                        bullet[j].bullet_active = false;
                        ch[i].cor_char = RED;
                    }
                }
            }
        }
        //  ----- SHOOTING MECHANICS -----
        mouse = GetMousePosition();
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (i = 0; bullet[i].bullet_active; i++)
                ;
            bullet[i].posX_bullet = ch[0].posX_char;
            bullet[i].posY_bullet = ch[0].posY_char;
            bullet[i].bullet_active = true;
            bullet[i].cor_bullet = BLACK;
            bullet[i].speed_bullet = 8;
            bullet[i].raio_bullet = 4;
            bullet[i].posX_target = mouse.x - ch[0].posX_char;
            bullet[i].posY_target = mouse.y - ch[0].posY_char;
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
        //------------------------------------------
        // =========================================== //

        // ============ MUDANCAS NA TELA ============= //
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for (i = 0; i < MAX_CHARS; i++)
            if (ch[i].char_active)
                DrawCircle(ch[i].posX_char, ch[i].posY_char, ch[i].raio_char, ch[i].cor_char);
        for (i = 0; i < MAX_BULLETS; i++)
            if (bullet[i].bullet_active)
                DrawCircle(bullet[i].posX_bullet, bullet[i].posY_bullet, bullet[i].raio_bullet, bullet[i].cor_bullet);
        EndDrawing();
    }
    // =========================================== //
    CloseWindow();
    return 0;
}
#include <raylib.h>
#include <math.h>
#include <stdio.h>

int main(void)
{
    const int screenWidth = 1280;
    const int screenHeight = 720;
    // variaveis do main character
    int raio_char00;
    Color cor_char00;
    float speed_char00, posX_char00, posY_char00, dx_char00, dy_char00, proxX_char00, proxY_char00;
    raio_char00 = 10;
    posX_char00 = screenWidth / 2;
    posY_char00 = screenHeight / 2;
    speed_char00 = 5;
    // variaveis do inimigo
    int raio_char01;
    Color cor_char01;
    float speed_char01, posX_char01, posY_char01, dx_char01, dy_char01, distX_char01, distY_char01;
    raio_char01 = 10;
    posX_char01 = screenWidth / 2;
    posY_char01 = raio_char01;
    speed_char01 = 2;
    float direcao;
    InitWindow(screenWidth, screenHeight, "HORDAS");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // ========= UPDATE DE VARIAVEIS ============ //
        cor_char00 = BLUE;
        // ---- VARIAVEIS MAIN CHARACTER ----
        dx_char00 = dy_char00 = 0;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
            dy_char00 -= 1;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
            dy_char00 += 1;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
            dx_char00 -= 1;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
            dx_char00 += 1;
        direcao = sqrt(dx_char00 * dx_char00 + dy_char00 * dy_char00);
        if (direcao > 0)
        {
            dx_char00 /= direcao;
            dy_char00 /= direcao;
        }
        proxX_char00 = posX_char00 + dx_char00 * speed_char00;
        proxY_char00 = posY_char00 + dy_char00 * speed_char00;
        if (sqrt(pow((proxX_char00 - posX_char01), 2) + pow((proxY_char00 - posY_char01), 2)) >= raio_char00 + raio_char01)
        {
            posX_char00 += dx_char00 * speed_char00;
            posY_char00 += dy_char00 * speed_char00;
        }

        if (posX_char00 < raio_char00)
            posX_char00 = raio_char00;

        if (posX_char00 > screenWidth - raio_char00)
            posX_char00 = screenWidth - raio_char00;

        if (posY_char00 < raio_char00)
            posY_char00 = raio_char00;

        if (posY_char00 > screenHeight - raio_char00)
            posY_char00 = screenHeight - raio_char00;
        // ---- VARIAVEIS INIMIGO ----
        cor_char01 = ORANGE;
        distX_char01 = posX_char00 - posX_char01;
        distY_char01 = posY_char00 - posY_char01;
        direcao = sqrt(distX_char01 * distX_char01 + distY_char01 * distY_char01);
        if (direcao < raio_char00 + raio_char01)
        {
            cor_char01 = RED;
            printf("dist x = %.2f | dist y = %.2f\n", distX_char01, distY_char01);
        }
        if (direcao > 0)
        {
            distX_char01 /= direcao;
            distY_char01 /= direcao;
        }
        if (direcao >= raio_char00 + raio_char01)
        {
            posX_char01 += distX_char01 * speed_char01;
            posY_char01 += distY_char01 * speed_char01;
        }
        // =========================================== //

        // ============ MUDANCAS NA TELA ============= //
        BeginDrawing(); // MAIN CHARACTER
        ClearBackground(RAYWHITE);
        DrawCircle(posX_char00, posY_char00, raio_char00, cor_char00); //  MAIN CHARACTER
        DrawCircle(posX_char01, posY_char01, raio_char01, cor_char01); // INIMIGO
        EndDrawing();

        // =========================================== //
    }
    CloseWindow();
    return 0;
}
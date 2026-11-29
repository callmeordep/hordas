#include <raylib.h>
#include <math.h>
int main(void)
{
    const int screenWidth = 1280;
    const int screenHeight = 720;
    int raio_char00;
    float speed_char00, posX_char00, posY_char00, dx_char00, dy_char00;
    raio_char00 = 10;
    posX_char00 = screenWidth / 2;
    posY_char00 = screenHeight / 2;
    speed_char00 = 5;
    float direcao;
    InitWindow(screenWidth, screenHeight, "HORDAS");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // ========= UPDATE DE VARIAVEIS ============ //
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
        posX_char00 += dx_char00 * speed_char00;
        posY_char00 += dy_char00 * speed_char00;

        if (posX_char00 < raio_char00)
            posX_char00 = raio_char00;

        if (posX_char00 > screenWidth - raio_char00)
            posX_char00 = screenWidth - raio_char00;

        if (posY_char00 < raio_char00)
            posY_char00 = raio_char00;

        if (posY_char00 > screenHeight - raio_char00)
            posY_char00 = screenHeight - raio_char00;
        // =========================================== //

        // ============ MUDANCAS NA TELA ============= //
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircle(posX_char00, posY_char00, raio_char00, BLUE);
        EndDrawing();
        // =========================================== //
    }
    CloseWindow();
    return 0;
}
#include "hordas.h"

void atualizarTiro(struct Tiro *tiro, struct Personagem *ch, Sound som, struct Tempo *tempo)
{
    Vector2 mouse = GetMousePosition();
    int i;
    float direcao;
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        tempo->mouse += tempo->delta;
        if (tempo->mouse >= TEMPO_MOUSE_LIMITE || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            tempo->mouse = 0;
            for (i = 0; i < MAX_TIROS; i++)
                if (!tiro[i].obj.active)
                {
                    tiro[i].obj.posX = ch[0].obj.posX;
                    tiro[i].obj.posY = ch[0].obj.posY;
                    tiro[i].obj.active = true;
                    tiro[i].obj.cor = BLACK;
                    tiro[i].obj.speed = SPEED_TIRO;
                    tiro[i].obj.raio = RAIO_TIRO;
                    tiro[i].posX_target = mouse.x - ch[0].obj.posX;
                    tiro[i].posY_target = mouse.y - ch[0].obj.posY;
                    PlaySound(som);
                    break;
                }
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
            tiro[i].obj.posX += tiro[i].posX_target * tiro[i].obj.speed * tempo->delta;
            tiro[i].obj.posY += tiro[i].posY_target * tiro[i].obj.speed * tempo->delta;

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
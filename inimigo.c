#include "hordas.h"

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


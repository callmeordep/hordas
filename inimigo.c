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

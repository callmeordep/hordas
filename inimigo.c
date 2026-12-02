#include "hordas.h"

void atualizarOnda(struct Horda *horda, struct Tempo *tempo, struct Personagem *ch)
{
    if (!horda->faltam_nascer && !horda->vivos)
    {
        tempo->onda += tempo->delta;
        if (tempo->onda >= TEMPO_ESPERA_ONDA)
        {
            horda->onda++;
            horda->vida = VIDA_MAX_INIMIGO + horda->onda * MULTIPLICADOR_VIDA_ONDA;
            horda->faltam_nascer = QTD_INIMIGO_INICIAL + horda->onda * MULTIPLICADOR_QTD_INIMIGO;
            horda->dano = DANO_INICIAL_ONDA + horda->onda * MULTIPLICADOR_DANO_ONDA;
            horda->speed = SPEED_INICIAL_INIMIGO + horda->onda * MULTIPLICADOR_SPEED_ONDA;
            if (horda->speed > SPEED_LIMITE_ONDA)
                horda->speed = SPEED_LIMITE_ONDA;
            tempo->onda = 0;
            if (horda->onda % 3 == 0 && horda->onda != 0)

            {
                ch[0].vida_max = VIDA_INICIAL_MAX_JOGADOR + horda->onda * MULTIPLICADOR_VIDA_JOGADOR;
                ch[0].damage = DANO_JOGADOR + horda->onda * MULTIPLICADOR_DANO_JOGADOR;
            }
            if (ch[0].vida + VIDA_INICIAL_MAX_JOGADOR * MULTIPLICADOR_CURA_JOGADOR > ch[0].vida_max)
                ch[0].vida = ch[0].vida_max;
            else
                ch[0].vida += VIDA_INICIAL_MAX_JOGADOR * MULTIPLICADOR_CURA_JOGADOR;
        }
    }
}

void aplicarDano(struct Personagem *ch, struct Tempo *tempo, EstadoJogo *estado, struct Horda *horda, struct Som som)
{
    if (horda->danototal > 0)
    {
        tempo->dano += tempo->delta;
        if (tempo->dano >= TEMPO_ESPERA_DANO)
        {
            ch[0].vida -= horda->danototal;
            ch[0].flash_dano = TEMPO_FLASH_DANO;
            PlaySound(som.dano_jogador);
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
        if (tempo->frame >= TEMPO_ESPERA_NASCER_INIMIGO)
        {
            for (i = 1; i < MAX_CHARS; i++)
            {
                if (!ch[i].obj.active)
                {
                    horda->vivos++;
                    horda->faltam_nascer--;
                    // LOGICA PRA ESCOLHER O LADO QUE SERA O SPAWN
                    sort = GetRandomValue(1, 4);
                    switch (sort)
                    {
                    case 1:
                        ch[i].obj.posX = 0;
                        ch[i].obj.posY = GetRandomValue(0, SCREEN_HEIGHT);
                        break;
                    case 2:
                        ch[i].obj.posX = SCREEN_WIDTH;
                        ch[i].obj.posY = GetRandomValue(0, SCREEN_HEIGHT);
                        break;
                    case 3:
                        ch[i].obj.posY = 0;
                        ch[i].obj.posX = GetRandomValue(0, SCREEN_WIDTH);
                        break;
                    case 4:
                        ch[i].obj.posY = SCREEN_HEIGHT;
                        ch[i].obj.posX = GetRandomValue(0, SCREEN_WIDTH);
                        break;
                    }
                    // ATRIBUICAO DO TIPO DE INIMIGO
                    sort = GetRandomValue(0, 99);
                    if (sort <= SORTE_INIMIGO_COMUM)
                    {
                        ch[i].tipo = INIMIGO_COMUM;
                        ch[i].obj.origcolor = BROWN;
                    }
                    else if (sort <= SORTE_INIMIGO_RAPIDO)
                    {
                        ch[i].tipo = INIMIGO_RAPIDO;
                        ch[i].obj.origcolor = ORANGE;
                    }
                    else if (sort <= SORTE_INIMIGO_TANQUE)
                    {
                        ch[i].tipo = INIMIGO_TANQUE;
                        ch[i].obj.origcolor = MAGENTA;
                    }
                    // ATRIBUICAO DE CARACTERISTICAS GLOBAIS DE INIMIGOS
                    ch[i].damage = horda->dano;
                    ch[i].obj.raio = RAIO_INIMIGO;
                    ch[i].obj.active = true;
                    ch[i].flash_dano = 0;
                    ch[i].obj.cor_dano = COR_DANO_INIMIGO;
                    ch[i].vida_max = ch[i].vida = horda->vida;
                    ch[i].obj.speed = horda->speed;
                    if (ch[i].tipo == INIMIGO_TANQUE)
                    {
                        ch[i].vida_max = ch[i].vida = horda->vida * MULTIPLICADOR_VIDA_TANQUE;
                        ch[i].obj.raio = RAIO_INIMIGO * MULTIPLICADOR_TAMANHO_TANQUE;
                    }
                    if (ch[i].tipo == INIMIGO_RAPIDO)
                    {
                        ch[i].obj.speed = horda->speed * MULTIPLICADOR_SPEED_RAPIDO;
                        ch[i].obj.raio *= MULTIPLICADOR_TAMANHO_RAPIDO;
                    }
                    break;
                }
            }
            tempo->frame = 0;
        }
    }
}
void colisaoInimigoJogador(struct Personagem *ch, struct Jogador *jogador, struct Jogador *recorde, struct Tiro *tiro, struct Horda *horda, struct Tempo *tempo, struct Som som)
{
    float direcao;
    float distX, distY;
    int i, j;
    bool morreu = false;
    bool atingiu = false;
    horda->danototal = 0;
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (!ch[i].obj.active)
            continue;
        ch[i].flash_dano = fmaxf(0, ch[i].flash_dano - tempo->delta);
        distX = ch[0].obj.posX - ch[i].obj.posX;
        distY = ch[0].obj.posY - ch[i].obj.posY;
        direcao = sqrt(distX * distX + distY * distY);
        if (direcao < ch[0].obj.raio + ch[i].obj.raio + MARGEM_CONTATO)
            horda->danototal += ch[i].damage;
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
                    ch[i].vida -= ch[0].damage;
                    ch[i].flash_dano = TEMPO_FLASH_DANO;
                    atingiu = true;
                    if (ch[i].vida <= 0)
                    {
                        ch[i].obj.active = false;
                        morreu = true;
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
    if (morreu)
        PlaySound(som.morte_inimigo);
    if (atingiu)
        PlaySound(som.dano_inimigo);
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

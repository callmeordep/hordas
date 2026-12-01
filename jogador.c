#include "hordas.h"

void digitarNome(struct Jogador *jogador, EstadoJogo *estado)
{
    int letras, i;
    letras = strlen(jogador->nome);
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (letras > 0)
        {
            jogador->nome[letras - 1] = '\0';
            letras--;
        }
    }
    else if ((IsKeyPressed(KEY_ENTER) && letras > 0) || letras == 15)
    {
        jogador->nome[letras] = '\0';
        *estado = ESTADO_INICIAR;
        printf("chegou aqui e strlen = %d", letras);
    }
    else
    {
        for (i = 33; i < 127 && letras < 15; i++)
        {
            if (IsKeyPressed(i))
            {
                jogador->nome[letras] = i;
                jogador->nome[letras + 1] = '\0';
                letras++;
            }
        }
    }
}
void atualizarJogador(struct Personagem *ch, float delta)
{
    // ---- VARIAVEIS MAIN Personagem ----
    float direcao, sobreposicao, distX, distY;
    int i;
    ch[0].obj.cor = BLUE;
    ch[0].dx = ch[0].dy = 0;
    // RECEBE A DIRECAO E ATUALIZA A POSICAO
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
    if (IsKeyDown(KEY_LEFT_SHIFT))
    {
        ch[0].obj.posX += ch[0].dx * (ch[0].obj.speed + ch[0].obj.boost) * delta;
        ch[0].obj.posY += ch[0].dy * (ch[0].obj.speed + ch[0].obj.boost) * delta;
    }
    else
    {
        ch[0].obj.posX += ch[0].dx * ch[0].obj.speed * delta;
        ch[0].obj.posY += ch[0].dy * ch[0].obj.speed * delta;
    }
    // VERIFICA SE HAVERA COLISAO E REPOSICIONA
    for (i = 1; i < MAX_CHARS; i++)
    {
        if (ch[i].obj.active)
        {
            distX = ch[0].obj.posX - ch[i].obj.posX;
            distY = ch[0].obj.posY - ch[i].obj.posY;
            direcao = sqrt(distX * distX + distY * distY);
            if (direcao < ch[0].obj.raio + ch[i].obj.raio && direcao > 0)
            {
                sobreposicao = ch[0].obj.raio + ch[i].obj.raio - direcao;
                distX /= direcao;
                distY /= direcao;
                ch[0].obj.posX += distX * sobreposicao;
                ch[0].obj.posY += distY * sobreposicao;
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
void atualizarTiro(struct Tiro *tiro, struct Personagem *ch, float delta)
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
                tiro[i].obj.speed = 800.0f;
                tiro[i].obj.raio = 4;
                tiro[i].posX_target = mouse.x - ch[0].obj.posX;
                tiro[i].posY_target = mouse.y - ch[0].obj.posY;
                break;
            }
    }
}

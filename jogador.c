#include "hordas.h"

void digitarNome(struct Jogador *jogador, EstadoJogo *estado, struct Som som)
{
    int letras, i;
    letras = strlen(jogador->nome);
    int c;
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (letras > 0)
        {
            jogador->nome[letras - 1] = '\0';
            letras--;
            PlaySound(som.digitando);
        }
    }
    else if ((IsKeyPressed(KEY_ENTER) && letras > 0) || letras == 15)
    {
        jogador->nome[letras] = '\0';
        *estado = ESTADO_INICIAR;
    }
    else
    {

        while ((c = GetCharPressed()) > 0)
            if ((c >= 33 && c <= 126) && letras < 15)
            {
                jogador->nome[letras] = c;
                jogador->nome[letras + 1] = '\0';
                PlaySound(som.digitando);
                letras++;
            }
    }
}
void atualizarJogador(struct Personagem *ch, struct Tempo *tempo)
{
    // ---- VARIAVEIS MAIN Personagem ----
    float direcao, sobreposicao, distX, distY;
    int i;
    ch[0].flash_dano = fmaxf(0, ch[0].flash_dano - tempo->delta);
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
        ch[0].obj.posX += ch[0].dx * (ch[0].obj.speed + ch[0].obj.boost) * tempo->delta;
        ch[0].obj.posY += ch[0].dy * (ch[0].obj.speed + ch[0].obj.boost) * tempo->delta;
    }
    else
    {
        ch[0].obj.posX += ch[0].dx * ch[0].obj.speed * tempo->delta;
        ch[0].obj.posY += ch[0].dy * ch[0].obj.speed * tempo->delta;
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

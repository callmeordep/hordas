# HORDAS

Jogo de sobrevivência em hordas com visão de cima (Top-Down), desenvolvido em **C** utilizando a biblioteca **raylib**.

## Sobre o projeto

O objetivo é desenvolver um jogo inspirado em títulos como Vampire Survivors, Crimsonland e Brotato, começando com mecânicas fundamentais e evoluindo gradualmente para um sistema completo de sobrevivência em hordas.

## Tecnologias

- Linguagem C
- Biblioteca raylib
- Git e GitHub

## Funcionalidades

### Jogador
- [x] Movimentação com WASD e setas
- [x] Movimento diagonal normalizado
- [x] Movimento limitado às bordas da janela
- [x] Corrida (boost) segurando Shift
- [x] Colisão com deslizamento: o jogador é empurrado para fora dos inimigos e pode contorná-los
- [ ] Evolução de atributos entre ondas

### Inimigos
- [x] Perseguição ao jogador
- [x] Múltiplos inimigos em jogo
- [x] Surgimento em bordas aleatórias da tela
- [x] Cores aleatórias
- [x] Colisão entre inimigos (não se empilham)
- [ ] Tipos de inimigo com atributos diferentes

### Ondas
- [x] Cada onda tem uma quantidade fixa de inimigos, que cresce a cada onda
- [x] Nova onda começa quando todos os inimigos da anterior foram derrotados
- [x] Pausa de 3 segundos entre ondas, com contagem no HUD
- [x] Inimigos aguardam um espaço livre quando o limite simultâneo é atingido
- [ ] Dificuldade balanceada (junto com a evolução do jogador)

### Disparos
- [x] Disparo com o botão esquerdo do mouse na direção do cursor
- [x] Várias balas ativas ao mesmo tempo
- [x] Balas desativadas ao sair da tela
- [x] Colisão entre balas e inimigos

### Vida e combate
- [x] Vida para jogador e inimigos
- [x] Barra de vida acima de cada personagem
- [x] Dano por contato, somando o dano de todos os inimigos encostados
- [x] Margem de contato: o dano é detectado mesmo quando os círculos apenas se tocam
- [x] Inimigos morrem ao perder toda a vida

### Estados do jogo
- [x] Máquina de estados com `enum`: digitar nome, iniciar, jogando, pausa e fim de jogo
- [x] Pausa com a tecla P
- [x] Fim de jogo e reinício com a barra de espaço

### Pontuação e progresso
- [x] Tela para digitar o nome do jogador
- [x] Pontuação por inimigo derrotado
- [x] Scores salvos em arquivo (`save.txt`), com nome, pontuação e onda alcançada
- [x] Recorde exibido com o nome de quem o fez
- [x] HUD com pontuação, recorde, jogador e onda atual

### Técnico
- [x] Movimento baseado em delta time (independente do FPS)
- [x] Código organizado em funções por responsabilidade
- [x] Separação em múltiplos arquivos (`.h` e `.c`)

### Polimento (planejado)
- [ ] Sprites no lugar dos círculos
- [ ] Efeitos sonoros
- [ ] Piscada de dano com temporizador
- [ ] Jogo visível ao fundo da tela de pausa
- [ ] Textos centralizados

## Como executar

É necessário ter um compilador C e a biblioteca raylib instalados e configurados.

Exemplo de compilação no Linux:

```bash
gcc hordas.c jogador.c inimigo.c render.c save.c -o hordas -lraylib -lm -lGL -lpthread -ldl -lrt -lX11

Exemplo de compilação no Windows (w64devkit, que acompanha a raylib):
Bash

gcc hordas.c jogador.c inimigo.c render.c save.c -o hordas.exe -lraylib -lopengl32 -lgdi32 -lwinmm

Dependendo da instalação, pode ser necessário indicar os caminhos da raylib com -I (headers) e -L (bibliotecas).
Controles

    WASD / setas: mover

    Shift: correr

    Botão esquerdo do mouse: atirar

    P: pausar / continuar

    Espaço: reiniciar após o fim de jogo

Status

Em desenvolvimento.
Autor

Pedro Lucas
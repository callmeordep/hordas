# HORDAS

Jogo de sobrevivência em hordas com visão de cima (Top-Down), desenvolvido em **C** utilizando a biblioteca **raylib**.

![Gameplay do HORDAS](imagens/gameplay.gif)

## Download

Baixe a versão mais recente para Windows na aba [Releases](https://github.com/callmeordep/hordas/releases): descompacte o `.zip` e abra o `hordas.exe`. Não é preciso instalar nada.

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
- [x] Evolução a cada 3 ondas: aumenta a vida máxima e o dano dos tiros
- [x] Cura ao derrotar inimigos (limitada à vida máxima)

### Inimigos
- [x] Perseguição ao jogador
- [x] Múltiplos inimigos em jogo
- [x] Surgimento em bordas aleatórias da tela
- [x] Colisão entre inimigos (não se empilham)
- [x] Vida, dano e velocidade crescem por onda (velocidade com teto, para sempre ser possível fugir)
- [x] Três tipos de inimigo, sorteados ao nascer (70% comum, 20% rápido, 10% tanque):
  - Comum: atributos padrão da onda
  - Rápido: mais veloz e menor
  - Tanque: mais vida e maior
- [x] Cor própria para cada tipo, para identificar o perigo de longe

### Ondas
- [x] Cada onda tem uma quantidade de inimigos que cresce a cada onda
- [x] Nova onda começa quando todos os inimigos da anterior foram derrotados
- [x] Pausa de 3 segundos entre ondas, com contagem regressiva na tela
- [x] Inimigos aguardam um espaço livre quando o limite simultâneo é atingido
- [x] Dificuldade balanceada, com todos os valores ajustáveis em `constantes.h`

### Disparos
- [x] Disparo com o botão esquerdo do mouse na direção do cursor
- [x] Tiro contínuo segurando o botão, com intervalo mínimo entre disparos (o primeiro sai no clique)
- [x] Várias balas ativas ao mesmo tempo
- [x] Balas desativadas ao sair da tela
- [x] Colisão entre balas e inimigos

### Vida e combate
- [x] Vida para jogador e inimigos
- [x] Barra de vida acima de cada personagem
- [x] Dano por contato, somando o dano de todos os inimigos encostados
- [x] Margem de contato: o dano é detectado mesmo quando os círculos apenas se tocam
- [x] Inimigos morrem ao perder toda a vida
- [x] Piscada de dano com temporizador por personagem

### Estados do jogo
- [x] Máquina de estados com `enum`: digitar nome, iniciar, jogando, pausa e fim de jogo
- [x] Pausa com a barra de espaço, com o jogo visível ao fundo
- [x] Fim de jogo com o recorde em destaque e reinício com a barra de espaço

### Pontuação e progresso
- [x] Tela para digitar o nome do jogador (aceita minúsculas e símbolos)
- [x] Pontuação por inimigo derrotado
- [x] Scores salvos em arquivo (`save.txt`), com nome, pontuação e onda alcançada
- [x] Recorde exibido com o nome de quem o fez
- [x] HUD centralizado com nome e pontuação, e dica de controles no início

### Áudio
- [x] Música do menu e música da partida, trocadas automaticamente conforme o estado do jogo
- [x] Músicas em loop contínuo, com volume ajustado para não cobrir os efeitos
- [x] Música da partida pausa e retoma junto com o jogo, e recomeça a cada nova partida
- [x] Efeitos sonoros: tiro, digitação do nome, pausa, dano no jogador e nos inimigos, morte de inimigo e derrota

### Técnico
- [x] Movimento baseado em delta time (independente do FPS)
- [x] Código organizado em funções por responsabilidade
- [x] Separação em múltiplos arquivos (`.h` e `.c`)
- [x] Constantes de balanceamento centralizadas em `constantes.h`
- [x] Um único `BeginDrawing`/`EndDrawing` por frame, com as telas desenhadas em camadas
- [x] Função de texto centralizado com fundo opcional

### Polimento (planejado)
- [ ] Sprites no lugar dos círculos

## Capturas de tela

| Partida | Fim de jogo |
|---|---|
| ![Partida em andamento](imagens/jogo.png) | ![Tela de fim de jogo](imagens/fim_de_jogo.png) |

## Estrutura do projeto

| Arquivo | Conteúdo |
|---|---|
| `hordas.c` | `main` e máquina de estados |
| `hordas.h` | structs, enum e protótipos |
| `constantes.h` | valores de balanceamento e configuração |
| `jogador.c` | entrada do nome e movimento do jogador |
| `inimigo.c` | ondas, spawn, colisões e dano |
| `tiros.c` | criação e movimento dos tiros |
| `render.c` | todas as funções de desenho |
| `save.c` | recorde, gravação e reinício de variáveis |
| `sons/` | músicas (`.ogg`) e efeitos sonoros (`.wav`) |

## Como executar

É necessário ter um compilador C e a biblioteca raylib instalados e configurados.

Linux:

```
gcc hordas.c jogador.c inimigo.c tiros.c render.c save.c -o hordas -lraylib -lm -lGL -lpthread -ldl -lrt -lX11
```

Windows (w64devkit, que acompanha a raylib):

```
gcc hordas.c jogador.c inimigo.c tiros.c render.c save.c -o hordas.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Dependendo da instalação, pode ser necessário indicar os caminhos da raylib com `-I` (headers) e `-L` (bibliotecas).

O jogo carrega os sons da pasta `sons/` a partir da pasta onde é executado, então o executável precisa estar ao lado dela.

## Controles

- WASD / setas: mover
- Shift: correr
- Botão esquerdo do mouse: atirar (segure para tiro contínuo)
- Espaço: pausar / continuar durante a partida
- Espaço: reiniciar após o fim de jogo

## Créditos

Músicas fornecidas pela [NoCopyrightSounds](https://ncs.io):

- Música da partida: JNATHYN – Dioma (Demo) [NCS Release] — https://ncs.io/DiomaDemo
- Música do menu: Sam Day – 18:28 OUTBOUND [NCS Release] — https://ncs.io/1828OB

## Status

Em desenvolvimento

## Autor

Pedro Lucas

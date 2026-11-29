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
- [x] Colisão com deslizamento: o jogador é empurrado para fora dos inimigos e pode contorná-los

### Inimigos
- [x] Perseguição ao jogador
- [x] Múltiplos inimigos em jogo
- [x] Surgimento em bordas aleatórias da tela
- [x] Cores aleatórias
- [ ] Colisão entre inimigos

### Ondas
- [x] Sistema de ondas: cada onda tem uma quantidade fixa de inimigos, que cresce a cada onda
- [x] Nova onda começa quando todos os inimigos da anterior foram derrotados
- [x] Inimigos aguardam um espaço livre quando o limite simultâneo é atingido
- [ ] Pausa entre ondas com aviso na tela
- [ ] Dificuldade crescente (vida, velocidade e ritmo de surgimento)

### Disparos
- [x] Disparo com o botão esquerdo do mouse na direção do cursor
- [x] Várias balas ativas ao mesmo tempo
- [x] Balas desativadas ao sair da tela
- [x] Colisão entre balas e inimigos

### Vida e combate
- [x] Vida para jogador e inimigos
- [x] Barra de vida acima de cada personagem
- [x] Dano por contato, somando o dano de todos os inimigos encostados
- [x] Inimigos morrem ao perder toda a vida
- [x] Fim de jogo e reinício com a barra de espaço

### Pontuação e progresso
- [x] Tela para digitar o nome do jogador
- [x] Pontuação por inimigo derrotado
- [x] Scores salvos em arquivo (`save.txt`), com nome, pontuação e onda alcançada
- [x] Recorde exibido com o nome de quem o fez
- [x] HUD com pontuação, recorde, jogador e onda atual

## Como executar

É necessário ter um compilador C e a biblioteca raylib instalados e configurados.

Exemplo de compilação no Windows (w64devkit, que acompanha a raylib):

```
gcc hordas.c -o hordas.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Dependendo da instalação, pode ser necessário indicar os caminhos da raylib com `-I` (headers) e `-L` (bibliotecas).

## Controles

- **WASD / setas:** mover
- **Botão esquerdo do mouse:** atirar
- **Espaço:** reiniciar após o fim de jogo

## Status

Em desenvolvimento.

## Autor

Pedro Lucas

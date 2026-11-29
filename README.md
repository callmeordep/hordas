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

### Inimigos
- [x] Inimigo que persegue o jogador
- [x] Detecção de colisão entre jogador e inimigo
- [x] Bloqueio de movimento para impedir sobreposição entre os personagens
- [x] Lógica generalizada para percorrer todos os inimigos ativos
- [ ] Múltiplos inimigos em jogo *(em andamento)*

### Disparos
- [x] Disparo com o botão esquerdo do mouse na direção do cursor
- [x] Várias balas ativas ao mesmo tempo
- [x] Balas desativadas ao sair da tela
- [x] Colisão entre balas e inimigos

### Próximas etapas
- [ ] Sistema de vida
- [ ] Sistema de ondas
- [ ] Pontuação
- [ ] Game Over e reinício

## Como executar

É necessário ter um compilador C e a biblioteca raylib instalados e configurados.

Exemplo de compilação no Windows (w64devkit, que acompanha a raylib):

```
gcc hordas.c -o hordas.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Dependendo da instalação, pode ser necessário indicar os caminhos da raylib com `-I` (headers) e `-L` (bibliotecas).

## Status

Em desenvolvimento.

## Autor

Pedro Lucas
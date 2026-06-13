# Space Shooter - Grupo 13

Prototipo final de referencia para o trabalho de Introducao a Programacao para
Engenharias. O jogo usa C, Allegro 5 e uma arquitetura modular simples.

## Controles

- `Enter`: iniciar ou reiniciar
- `D`: trocar dificuldade no menu
- `WASD` ou setas: mover a nave
- `P`: pausar ou continuar
- `Esc`: sair

Os disparos sao automaticos. A arma muda para o modo `POWER` quando o jogador
atinge 700 pontos.

## Como jogar

Destrua as ondas de inimigos, colete itens verdes para recuperar vidas e
derrote o boss. O jogo termina quando o boss e derrotado ou quando as tres
vidas acabam.

## Arquitetura

- `main.c`: inicializacao do Allegro e loop de eventos.
- `game.c`: estados, regras, cura, score e coordenacao dos sistemas.
- `player.c`: movimento, vidas e cooldown de disparo.
- `projectile.c`: pool fixo de tiros do jogador e inimigos.
- `enemy.c`: ondas, inimigos e boss.
- `collision.c`: todas as colisoes principais.
- `level.c`: dificuldades e matriz da formacao inimiga.
- `save.c`: ranking em arquivo e memoria dinamica.

## Conceitos de C demonstrados

O projeto usa funcoes, structs, ponteiros, vetores, matriz, strings, arquivos,
`malloc`, `realloc`, `free`, `if`, `else`, `switch`, `while`, `for` e
`do-while`.

## Compilar no Linux/WSL

```bash
cmake -S . -B /tmp/trabalho-ipe-final-build
cmake --build /tmp/trabalho-ipe-final-build
/tmp/trabalho-ipe-final-build/trabalho_ipe
```

O projeto `trabalho_ipe.cbp` permanece configurado para Code::Blocks com a
distribuicao Allegro incluida no repositorio.

## Compilar no Code::Blocks

1. Abra `trabalho_ipe.cbp`.
2. Escolha o alvo `Debug` ou `Release`.
3. Use `Build and run`.

O Code::Blocks deve estar configurado com uma versao MinGW compativel com as
bibliotecas Allegro incluidas. O som de fundo usa `sons/sound.wav`, mas e
opcional: se o arquivo ou dispositivo de audio falhar, o jogo continua.

O ranking e gravado em `ranking.txt` no diretorio de execucao. Se o arquivo
nao existir, o jogo inicia com recorde zero e cria o arquivo ao terminar uma
partida.

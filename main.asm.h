#define SCREEN_SIZE 65536

#ifndef COORDENADAS_LETRA_NUMERO
#define COORDENADAS_LETRA_NUMERO 1
#endif

#ifndef DIRECAO_NUMPAD
#define DIRECAO_NUMPAD 1
#endif

#ifndef CLEAR_SCREEN_AT_INIT
#define CLEAR_SCREEN_AT_INIT 1
#endif

#ifndef CORES_DETALHADAS
#define CORES_DETALHADAS 1
#endif

#ifndef CORES_DETALHADAS_2
#define CORES_DETALHADAS_2 1
#endif

#ifndef JOGADORES_CPU
#define JOGADORES_CPU 1
#endif

#ifndef DEBUG
#define DEBUG 0
#endif

#ifndef CPU_WAIT_TIME
#define CPU_WAIT_TIME 1000
#endif

#ifndef ALL_CPUS_START_WAIT_TIME
#define ALL_CPUS_START_WAIT_TIME 1500
#endif

#ifndef END_TIME
#define END_TIME 1000
#endif

.macro mostrar_string($str)
  la $a0, $str
  li $v0, 4
  syscall
.end_macro

.macro mostrar_reg($r)
  move $a0, $r
  li $v0, 1
  syscall
.end_macro

.macro mostrar_reg_char($r)
  move $a0, $r
  li $v0, 11
  syscall
.end_macro

.macro mostrar_char($c)
  li $a0, $c
  li $v0, 11
  syscall
.end_macro

.macro sleep($n)
  li $a0, $n
  li $v0, 32
  syscall
.end_macro

.macro ler_inteiro($lb, $ub, $prompt)
ler_inteiro.loop:
  mostrar_string($prompt)

  li $v0, 5
  syscall

  blt $v0, $lb, ler_inteiro.falha
  blt $ub, $v0, ler_inteiro.falha
  j ler_inteiro.sucesso

ler_inteiro.falha:
  mostrar_string(strings.valor_invalido)
  j ler_inteiro.loop
  
ler_inteiro.sucesso:

.end_macro

.macro debug_r($t)
#if DEBUG != 0
debug_label:
  addi $sp, $sp, -8
  sw $a0, 0($sp)
  sw $v0, 4($sp)
  mostrar_string(debug.a)
  lw $a0, 0($sp)
  lw $v0, 4($sp)
  move $a0, $t
  li $v0, 1
  syscall
  mostrar_string(debug.b)
  la $a0, debug_label
  li $v0, 1
  syscall
  mostrar_string(debug.c)
  lw $a0, 0($sp)
  lw $v0, 4($sp)
  addi $sp, $sp, 8
#endif
.end_macro


.data
static_data:
.space SCREEN_SIZE

debug.a: .asciiz "Debug MSG: "
debug.b: .asciiz "("
debug.c: .asciiz ")\n"

.text
start:
  jal main
  li $v0, 10
  syscall

#include "erro.asm.h"
#include "tabuleiro.asm.h"
#include "cor.asm.h"

.text
main:
  addi $sp, $sp, -4
  sw $ra, 0($sp)

#if CLEAR_SCREEN_AT_INIT != 0
  la $t0, static_data
  addi $t1, $t0, SCREEN_SIZE
main.clear_screen.loop:
  sw $zero, 0($t0)
  addi $t0, $t0, 4
  bne $t0, $t1, main.clear_screen.loop
#endif
  
  li $t0, 2
  li $t1, 5
  ler_inteiro($t0, $t1, strings.qtd_jogadores)
  move $t2, $v0


#if JOGADORES_CPU != 0
  ler_inteiro($zero, $t2, strings.qtd_jogadores_cpu)
  sub $s6, $t2, $v0
#endif

  li $t0, 5
  li $t1, 10
  ler_inteiro($t0, $t1, strings.tmn_tabuleiro)


  move $a0, $v0
  move $a1, $t2

  jal tabuleiro.criar
  move $s0, $v0

#if JOGADORES_CPU != 0
  bne $s6, $zero, main.nao_pausar
  sleep(ALL_CPUS_START_WAIT_TIME)
main.nao_pausar: 
#endif


  li $s1, 0
  lb $s2, TABULEIRO_TAMANHO($s0)
  lb $s3, TABULEIRO_NUM_JOGADORES($s0)

  add $s4, $s0, TABULEIRO_JOGADORES
  li $t0, MEMORIA_POR_JOGADOR
  mul $t0, $t0, $s3
  add $s4, $s4, $t0

  add $s5, $s0, TABULEIRO_JOGADORES

main.loop_jogo:
  mul $t1, $s1, MEMORIA_POR_JOGADOR
  add $t1, $t1, $s5
  lw $t1, 0($t1)
  bne $t1, $zero, main.loop_jogo.pode_jogar
  addi $s1, $s1, 1
  bne $s1, $s3, main.loop_jogo
  move $s1, $zero
  j main.loop_jogo

main.loop_jogo.pode_jogar:
  mostrar_string(strings.turno_jogador)
  la $t0, strings.color.table
  mul $t1, $s1, 9
  add $t0, $t0, $t1
  move $a0, $t0
  li $v0, 4
  syscall
  mostrar_string(strings.nova_linha)

#if JOGADORES_CPU != 0
  blt $s1, $s6, main.loop_jogo.jogador_humano
  move $a0, $s0
  move $a1, $s1
  jal tabuleiro.jogar_cpu
  lb $t1, ESPACO_COORD_X($v0)
  lb $t2, ESPACO_COORD_Y($v0)
  move $t3, $v1

  mostrar_string(strings.jogada)
#if COORDENADAS_LETRA_NUMERO != 0
  addi $t4, $t2, 'A'
  mostrar_reg_char($t4)
  mostrar_reg($t1)
  mostrar_char(' ')
#else
  mostrar_reg($t1)
  mostrar_char(' ')
  mostrar_reg($t2)
  mostrar_char(' ')
#endif
  la $a0, strings.direcao.table
  sll $t0, $t3, 3
  add $a0, $a0, $t0
  li $v0, 4
  syscall
  mostrar_char('\n')
  j main.loop_jogo.mover
#endif

main.loop_jogo.jogador_humano:
#if COORDENADAS_LETRA_NUMERO != 0
main.loop_jogo.coordenadas:
  mostrar_string(strings.coordenadas)
  la $a0, strings.buffer
  li $a1, 64
  li $v0, 8
  syscall

  lb $t1, 2($a0)
  li $t2, '\n'
  bne $t1, $t2, main.loop_jogo.coordenadas.falha
  lb $t1, 1($a0)
  li $t2, '0'
  blt $t1, $t2, main.loop_jogo.coordenadas.falha
  add $t2, $t2, $s2
  bge $t1, $t2, main.loop_jogo.coordenadas.falha
  lb $t2, 0($a0)
  li $t3, 'A'
  blt $t2, $t3, main.loop_jogo.coordenadas.falha
  add $t3, $t3, $s2
  bge $t2, $t3, main.loop_jogo.coordenadas.falha
  addi $t1, $t1, -48 # -'0'
  addi $t2, $t2, -65 # -'A'
  j main.loop_jogo.coordenadas.sucesso
 
main.loop_jogo.coordenadas.falha:
  mostrar_string(strings.valor_invalido)
  j main.loop_jogo.coordenadas

main.loop_jogo.coordenadas.sucesso:
#else
  ler_inteiro($zero, $s2, strings.coordenada_x)
  move $t1, $v0
  ler_inteiro($zero, $s2, strings.coordenada_y)
  move $t2, $v0
#endif

  sll $t3, $t1, 3
  sll $t4, $t2, 3
  mul $t4, $t4, $s2
  add $t3, $t3, $t4
  add $t3, $t3, $s4
  lb $t4, ESPACO_TAMANHO($t3)
  beq $t4, $zero, main.loop_jogo.origem_vazia

  lw $t3, ESPACO_PILHA($t3)
  lw $t3, PILHA_COR($t3)
  addi $t3, $t3, -1
  bne $t3, $s1, main.loop_jogo.origem_nao_pertence
  j main.loop_jogo.ler_direcao

main.loop_jogo.origem_vazia:
  mostrar_string(strings.origem_vazia)
  j main.loop_jogo

main.loop_jogo.origem_nao_pertence:
  mostrar_string(strings.origem_nao_pertence)
  j main.loop_jogo

main.loop_jogo.ler_direcao:
#if DIRECAO_NUMPAD != 0
  li $t3, 1
  li $t4, 9
  ler_inteiro($t3, $t4, strings.direcao)
  move $t3, $v0
  li $t4, 5
  beq $t3, $t4, main.loop_jogo.ler_direcao.falha
  la $t4, main.direcao_numpad
  add $t3, $t3, $t4
  lbu $t3, 0($t3)
  j main.loop_jogo.mover

#else
  mostrar_string(strings.direcao)
  la $a0, strings.buffer
  li $a1, 64
  li $v0, 8
  syscall

  lb $t3, 0($a0)
  li $t4, 'S'
  bne $t3, $t4, main.loop_jogo.ler_direcao.nao_sul
  lb $t3, 1($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.sul_proximo1
  li $t3, DIRECAO_SUL
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.sul_proximo1:
  li $t4, 'E'
  bne $t3, $t4, main.loop_jogo.ler_direcao.sul_proximo2
  lb $t3, 2($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_SUDESTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.sul_proximo2:
  li $t4, 'W'
  bne $t3, $t4, main.loop_jogo.ler_direcao.nao_sul
  lb $t3, 2($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_SUDOESTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.nao_sul:
  lb $t3, 0($a0)
  li $t4, 'N'
  bne $t3, $t4, main.loop_jogo.ler_direcao.nao_norte
  lb $t3, 1($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.norte_proximo1
  li $t3, DIRECAO_NORTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.norte_proximo1:
  lb $t3, 1($a0)
  li $t4, 'E'
  bne $t3, $t4, main.loop_jogo.ler_direcao.norte_proximo2
  lb $t3, 2($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_NORDESTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.norte_proximo2:
  li $t4, 'W'
  bne $t3, $t4, main.loop_jogo.ler_direcao.nao_norte
  lb $t3, 2($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_NOROESTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.nao_norte:
  lb $t3, 0($a0)
  li $t4, 'E'
  bne $t3, $t4, main.loop_jogo.ler_direcao.nao_leste
  lb $t3, 1($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_LESTE
  j main.loop_jogo.mover

main.loop_jogo.ler_direcao.nao_leste:
  lb $t3, 0($a0)
  li $t4, 'W'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  lb $t3, 1($a0)
  li $t4, '\n'
  bne $t3, $t4, main.loop_jogo.ler_direcao.falha
  li $t3, DIRECAO_OESTE
  j main.loop_jogo.mover
#endif

main.loop_jogo.ler_direcao.falha:
  mostrar_string(strings.valor_invalido)
  j main.loop_jogo.ler_direcao

main.loop_jogo.mover:
  move $a0, $s0
  move $a1, $t1
  move $a2, $t2
  move $a3, $t3
  jal tabuleiro.mover
  beq $v0, $zero, main.loop_jogo.jogada_invalida
  blt $s1, $s6, main.loop_jogo.mover.jogador_humano
  sleep(CPU_WAIT_TIME)
main.loop_jogo.mover.jogador_humano:
  move $t0, $s5
  addi $s1, $s1, 1
  bne $s1, $s3, main.loop_jogo.testar_fim_de_jogo
  move $s1, $zero
main.loop_jogo.testar_fim_de_jogo:
  lw $t1, 0($t0)
  bne $t1, $zero, main.loop_jogo
  addi $t0, $t0, MEMORIA_POR_JOGADOR
  bne $t0, $s4, main.loop_jogo.testar_fim_de_jogo
  j main.fim_de_jogo

main.loop_jogo.jogada_invalida:
  mostrar_string(strings.jogada_invalida)
  j main.loop_jogo

main.fim_de_jogo:
  move $t0, $s4
  la $t1, global.pontuacao
  la $t9, global.pilhas_finais
  mul $t2, $s2, $s2
  mul $t2, $t2, MEMORIA_POR_ESPACO
  add $t2, $t2, $s4
  li $t8, 1

main.fim_de_jogo.achar_pontuacao:
  lbu $t7, ESPACO_TAMANHO($t0)
  beq $t7, $zero, main.fim_de_jogo.achar_pontuacao.proximo
  lw $t3, ESPACO_PILHA($t0)
  lw $t4, PILHA_COR($t3)
  sll $t4, $t4, 2
  add $t5, $t4, $t9 
  add $t4, $t4, $t1
  lw $t6, 0($t4)
  add $t6, $t6, $t7
  sw $t6, 0($t4)

  li $t6, 0
  lw $t4, 0($t5)
  mover_pilha_inversamente($t6, $t3, $t7)
  mover_pilha_inversamente($t6, $t4, $t7)
  mover_pilha_inversamente($t4, $t6, $t7)
  sw $t4, 0($t5)

main.fim_de_jogo.achar_pontuacao.proximo:
  addi $t0, $t0, MEMORIA_POR_ESPACO
  bne $t0, $t2, main.fim_de_jogo.achar_pontuacao


  move $s0, $t1
  move $s1, $t9

  sleep(END_TIME)

  la $t0, static_data
  addi $t1, $t0, SCREEN_SIZE
main.fim_de_jogo.clear_screen.loop:
  sw $zero, 0($t0)
  addi $t0, $t0, 4
  bne $t0, $t1, main.fim_de_jogo.clear_screen.loop

  lw $t2, 4($s0)
  lw $t3, 8($s0)
  lw $t4, 12($s0)
  lw $t5, 16($s0)
  lw $t6, 20($s0)

  move $t0, $t2
  li $t1, 1

  blt $t3, $t0, main.fim_de_jogo.cmp1
  beq $t3, $t0, main.fim_de_jogo.cmp0.eq
  move $t0, $t3
  li $t1, 2
  j main.fim_de_jogo.cmp1
main.fim_de_jogo.cmp0.eq:
  ori $t1, $t1, 2

main.fim_de_jogo.cmp1:
  blt $t4, $t0, main.fim_de_jogo.cmp2
  beq $t4, $t0, main.fim_de_jogo.cmp1.eq
  move $t0, $t4
  li $t1, 4
  j main.fim_de_jogo.cmp2
main.fim_de_jogo.cmp1.eq:
  ori $t1, $t1, 4

main.fim_de_jogo.cmp2:
  blt $t5, $t0, main.fim_de_jogo.cmp3
  beq $t5, $t0, main.fim_de_jogo.cmp2.eq
  move $t0, $t5
  li $t1, 8
  j main.fim_de_jogo.cmp3
main.fim_de_jogo.cmp2.eq:
  ori $t1, $t1, 8

main.fim_de_jogo.cmp3:
  blt $t6, $t0, main.fim_de_jogo.mostrar_resultado
  beq $t6, $t0, main.fim_de_jogo.cmp3.eq
  move $t0, $t6
  li $t1, 16
  j main.fim_de_jogo.mostrar_resultado
main.fim_de_jogo.cmp3.eq:
  ori $t1, $t1, 16

main.fim_de_jogo.mostrar_resultado:
  mostrar_string(strings.pontuacao)
  mostrar_string(strings.jogadores.vermelho)
  mostrar_reg($t2)

  mostrar_string(strings.jogadores.verde)
  mostrar_reg($t3)

  li $t7, 3
  blt $s3, $t7, main.fim_de_jogo.mostrar_vencedor
  mostrar_string(strings.jogadores.azul)
  mostrar_reg($t4)

  li $t7, 4
  blt $s3, $t7, main.fim_de_jogo.mostrar_vencedor
  mostrar_string(strings.jogadores.amarelo)
  mostrar_reg($t5)

  li $t7, 5
  blt $s3, $t7, main.fim_de_jogo.mostrar_vencedor
  mostrar_string(strings.jogadores.roxo)
  mostrar_reg($t6)

main.fim_de_jogo.mostrar_vencedor:
  mostrar_string(strings.nova_linha)
  la $a0, strings.vencedores.table
  mul $t1, $t1, 50
  add $a0, $a0, $t1
  li $v0, 4
  syscall

  move $s2, $t0
  li $s4, 5
  sub $s4, $s4, $s3
  sll $s4, $s4, 1
  
  lw $a0, 4($s1)
  lw $a1, 4($s0)
  addi $a2, $s4, 7
  move $a3, $s2
  jal cor.mostrar_pilha

  lw $a0, 8($s1)
  lw $a1, 8($s0)
  addi $a2, $s4, 11
  move $a3, $s2
  jal cor.mostrar_pilha

  li $t7, 3
  blt $s3, $t7, main.retorno
  lw $a0, 12($s1)
  lw $a1, 12($s0)
  addi $a2, $s4, 15
  move $a3, $s2
  jal cor.mostrar_pilha

  li $t7, 4
  blt $s3, $t7, main.retorno
  lw $a0, 16($s1)
  lw $a1, 16($s0)
  addi $a2, $s4, 19
  move $a3, $s2
  jal cor.mostrar_pilha

  li $t7, 5
  lw $a0, 20($s1)
  lw $a1, 20($s0)
  addi $a2, $s4, 23
  move $a3, $s2
  jal cor.mostrar_pilha

main.retorno:
  lw $ra, 0($sp)
  addi $sp, $sp, 4
  jr $ra

.data
.align 4
global.pontuacao:     .word 0 0 0 0 0 0 0
global.pilhas_finais: .word 0 0 0 0 0 0 0
strings.buffer:              .space 64
strings.pontuacao:           .asciiz "\n\nPontuacao:\n"
strings.valor_invalido:      .asciiz "\nValor invalido!\n\n"
strings.jogada_invalida:     .asciiz "\nJogada invalida!\n\n"
strings.qtd_jogadores:       .asciiz "Quantidade de jogadores (2=>5); Digite um numero: "
strings.qtd_jogadores_cpu:   .asciiz "Quantidade de jogadores CPU; Digite um numero: "
strings.tmn_tabuleiro:       .asciiz "Tamanho do Tabuleiro (5=>10); Digite um numero: "
strings.coordenadas:         .asciiz "Coordenadas; Digite uma letra e numero: "
strings.coordenada_x:        .asciiz "Coordenada X; Digite um numero: "
strings.coordenada_y:        .asciiz "Coordenada Y; Digite um numero: "
strings.direcao:             .asciiz "Direcao de Movimento; Digite uma direcao: "
strings.origem_vazia:        .asciiz "\nPonto de origem vazio.\n\n"
strings.origem_nao_pertence: .asciiz "\nPonto de origem nao pertence ao jogador atual.\n\n"
strings.turno_jogador:       .asciiz "\nTurno do Jogador: "
strings.jogada:              .asciiz "Jogada: "

strings.direcao.table:
.asciiz "       "
.asciiz "S(2)   "
.asciiz "N(8)   "
.space  8
.asciiz "E(6)   "
.space  24
.asciiz "W(4)   "
.space  56
.asciiz "NE(9)  "
.space  120
.asciiz "NW(7)  "
.space  248
.asciiz "SE(3)  "
.space  504
.asciiz "SW(1)  "

strings.color.table:
  .asciiz "VERMELHO"
  .asciiz "VERDE   "
  .asciiz "AZUL    "
  .asciiz "AMARELO "
  .asciiz "ROXO    "

strings.jogadores.vermelho: .asciiz "Jogador VERMELHO: "
strings.jogadores.verde:    .asciiz "\nJogador VERDE: "
strings.jogadores.azul:     .asciiz "\nJogador AZUL: "
strings.jogadores.amarelo:  .asciiz "\nJogador AMARELO: "
strings.jogadores.roxo:     .asciiz "\nJogador ROXO: "
strings.nova_linha:         .asciiz "\n"

strings.vencedores.table:
  .asciiz "                                                \n"
  .asciiz "Vencedor: VERMELHO                              \n"
  .asciiz "Vencedor: VERDE                                 \n"
  .asciiz "Vencedores: VERMELHO, VERDE                     \n"
  .asciiz "Vencedor: AZUL                                  \n"
  .asciiz "Vencedores: VERMELHO, AZUL                      \n"
  .asciiz "Vencedores: VERDE, AZUL                         \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AZUL               \n"
  .asciiz "Vencedor: AMARELO                               \n"
  .asciiz "Vencedores: VERMELHO, AMARELO                   \n"
  .asciiz "Vencedores: VERDE, AMARELO                      \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AMARELO            \n"
  .asciiz "Vencedores: AZUL, AMARELO                       \n"
  .asciiz "Vencedores: VERMELHO, AZUL, AMARELO             \n"
  .asciiz "Vencedores: VERDE, AZUL, AMARELO                \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AZUL, AMARELO      \n"
  .asciiz "Vencedor: ROXO                                  \n"
  .asciiz "Vencedores: VERMELHO                            \n"
  .asciiz "Vencedores: VERDE, ROXO                         \n"
  .asciiz "Vencedores: VERMELHO, VERDE, ROXO               \n"
  .asciiz "Vencedores: AZUL, ROXO                          \n"
  .asciiz "Vencedores: VERMELHO, AZUL, ROXO                \n"
  .asciiz "Vencedores: VERDE, AZUL, ROXO                   \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AZUL, ROXO         \n"
  .asciiz "Vencedores: AMARELO, ROXO                       \n"
  .asciiz "Vencedores: VERMELHO, AMARELO, ROXO             \n"
  .asciiz "Vencedores: VERDE, AMARELO, ROXO                \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AMARELO, ROXO      \n"
  .asciiz "Vencedores: AZUL, AMARELO, ROXO                 \n"
  .asciiz "Vencedores: VERMELHO, AZUL, AMARELO, ROXO       \n"
  .asciiz "Vencedores: VERDE, AZUL, AMARELO, ROXO          \n"
  .asciiz "Vencedores: VERMELHO, VERDE, AZUL, AMARELO, ROXO\n"

main.direcao_numpad:
  .byte 0
  .byte DIRECAO_SUDOESTE
  .byte DIRECAO_SUL
  .byte DIRECAO_SUDESTE
  .byte DIRECAO_OESTE
  .byte 0
  .byte DIRECAO_LESTE
  .byte DIRECAO_NOROESTE
  .byte DIRECAO_NORTE
  .byte DIRECAO_NORDESTE

#ifndef JGP_MIPS_COR
#define JGP_MIPS_COR

#define COR_VERMLHO 1
#define COR_VERDE   2
#define COR_AZUL    3
#define COR_AMARELO 4
#define COR_ROXO    5
#define COR_NADA    0
#define COR_ERRO    100

.text
.macro mostrar_cor_granular($cor, $graphics, $altura, $p0, $p1)
mostrar_cor_granular.loop:
#if CORES_DETALHADAS_2 != 0
  lw $cor, 1024($p0)
  addi $p0, $p0, 48
  addi $p1, $p1, 4
  andi $t9, $p1, 8
  sra $t9, $t9, 1
  add $p1, $p1, $t9
#endif
  sw $cor, 0($graphics)
  sw $cor, 4($graphics)
  sw $cor, 8($graphics)
  sw $cor, 12($graphics)
  sw $cor, 16($graphics)
  sw $cor, 20($graphics)
  sw $cor, 24($graphics)
  sw $cor, 28($graphics)
  sw $cor, 32($graphics)
  addi $graphics, $graphics, 512
  addi $altura, $altura, -1
  bne $altura, $zero, mostrar_cor_granular.loop
  addi $p1, $p1, 4
.end_macro

.macro mostrar_cor_granular_det_linha1($l, $n, $s, $graphics, $altura, $p0, $p1)
#if CORES_DETALHADAS_2 != 0
  lw $l, 0($p0)
  addi $p0, $p0, 48
  addi $p1, $p1, 4
  andi $t9, $p1, 8
  sra $t9, $t9, 1
  add $p1, $p1, $t9
#endif
  sw $l, 0($graphics)
  sw $l, 4($graphics)
  sw $l, 8($graphics)
  sw $l, 12($graphics)
  sw $l, 16($graphics)
  sw $l, 20($graphics)
  sw $l, 24($graphics)
  sw $l, 28($graphics)
  sw $l, 32($graphics)
  addi $graphics, $graphics, 512
.end_macro

.macro mostrar_cor_granular_det_linha_meio($l, $n, $s, $graphics, $altura, $p0, $p1)
mostrar_cor_granular_det_linha_meio.loop:
#if CORES_DETALHADAS_2 != 0
  lw $l, 0($p0)
  lw $n, 1024($p0)
  lw $s, 2048($p0)
  addi $p0, $p0, 48
  addi $p1, $p1, 4
  andi $t9, $p1, 8
  sra $t9, $t9, 1
  add $p1, $p1, $t9
#endif
  sw $l, 0($graphics)
  sw $n, 4($graphics)
  sw $n, 8($graphics)
  sw $n, 12($graphics)
  sw $n, 16($graphics)
  sw $n, 20($graphics)
  sw $n, 24($graphics)
  sw $n, 28($graphics)
  sw $s, 32($graphics)
  addi $graphics, $graphics, 512
  addi $altura, $altura, -1
  bne $altura, $zero, mostrar_cor_granular_det_linha_meio.loop
.end_macro

.macro mostrar_cor_granular_det_linhaN($l, $n, $s, $graphics, $altura, $p0, $p1)
#if CORES_DETALHADAS_2 != 0
  lw $s, 2048($p0)
  addi $p0, $p0, 48
  addi $p1, $p1, 4
  andi $t9, $p1, 8
  sra $t9, $t9, 1
  add $p1, $p1, $t9
#endif
  sw $s, 0($graphics)
  sw $s, 4($graphics)
  sw $s, 8($graphics)
  sw $s, 12($graphics)
  sw $s, 16($graphics)
  sw $s, 20($graphics)
  sw $s, 24($graphics)
  sw $s, 28($graphics)
  sw $s, 32($graphics)
  addi $graphics, $graphics, 512
.end_macro

.macro carregar_cor($resultado, $table, $pilha, $grad)
  lw $resultado, PILHA_COR($pilha)

#if CORES_DETALHADAS_2 != 0
  la $grad, cor.pilha.shadow.table
  sll $resultado, $resultado, 12
  add $grad, $grad, $resultado
  sra $resultado, $resultado, 12
#endif
#if CORES_DETALHADAS != 0
  sll $resultado, $resultado, 8
  add $resultado, $table, $resultado
#else
  sll $resultado, $resultado, 2
  add $resultado, $table, $resultado
  lw $resultado, 0($resultado)
#endif
.end_macro

.macro mostrar_pilha($pilha, $x, $tamanho, $tamanho_max, $yshift, $altura)
#if CORES_DETALHADAS != 0
  la $t0, cor.shadow.table
#else
  la $t0, cor.table
#endif
  carregar_cor($t1, $t0, $pilha, $t7)

  la $t2, static_data
  sll $t3, $x, 4
  add $t2, $t2, $t3

  li $t3, 8
  addi $t3, $t3, -$altura
  sll $t3, $t3, 9
  
#if CORES_DETALHADAS_2 != 0
  li $t4, $tamanho_max
  sub $t4, $t4, $tamanho
  sll $t4, $t4, $yshift
  sra $t4, $t4, 7
  move $t8, $t4
  add $t7, $t7, $t8
#endif
  li $t4, $tamanho_max
  sub $t4, $t4, $tamanho
  sll $t4, $t4, $yshift
  sub $t4, $t4, $t3
  add $t2, $t2, $t4

#if CORES_DETALHADAS != 0
  lw $t4, 28($t1)
  lw $t5, 216($t1)
  lw $t6, 252($t1)
  li $t3, 6
  mostrar_cor_granular_det_linha1($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  mostrar_cor_granular_det_linha_meio($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  mostrar_cor_granular_det_linhaN($t4, $t5, $t6, $t2, $t3, $t7, $t8)
#else
  li $t3, 8
  mostrar_cor_granular($t1, $t2, $t3)
#endif

mostrar_pilha.loop:
  lw $pilha, PILHA_PROXIMO($pilha)
  beq $pilha, $zero, mostrar_pilha.loop.fim
  carregar_cor($t1, $t0, $pilha, $t7)
#if CORES_DETALHADAS_2 != 0
  add $t7, $t7, $t8
#endif
#if CORES_DETALHADAS != 0
  li $t3, $altura
  addi $t3, $t3, -2
  blt $t3, $zero, mostrar_pilha.loop.linha_unica
  beq $t3, $zero, mostrar_pilha.loop.linha_dupla
  lw $t4, 28($t1)
  lw $t5, 216($t1)
  lw $t6, 252($t1)
  mostrar_cor_granular_det_linha1($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  mostrar_cor_granular_det_linha_meio($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  mostrar_cor_granular_det_linhaN($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  j mostrar_pilha.loop
mostrar_pilha.loop.linha_dupla:
  li $t3, 1
  lw $t4, 28($t1)
  lw $t5, 216($t1)
  lw $t6, 252($t1)
  mostrar_cor_granular_det_linha1($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  mostrar_cor_granular_det_linha_meio($t4, $t5, $t6, $t2, $t3, $t7, $t8)
  j mostrar_pilha.loop
mostrar_pilha.loop.linha_unica:
  li $t3, 1
  lw $t4, 216($t1)
  mostrar_cor_granular($t4, $t2, $t3, $t7, $t8)
#else
  li $t3, $altura
  mostrar_cor_granular($t1, $t2, $t3, $zero, $zero)
#endif
  j mostrar_pilha.loop
mostrar_pilha.loop.fim:
.end_macro

cor.mostrar:
  move $t8, $a0
  sll $a0, $a0, 6
  sll $a1, $a1, 2
  sll $a2, $a2, 4
  sll $a3, $a3, 11
  la $t1, static_data
  add $t1, $t1, $a2
  add $t1, $t1, $a3
  la $t3, cor.numero.table
  add $t3, $t3, $a0
  addi $t2, $t3, 64
#if CORES_DETALHADAS != 0
  la $t4, cor.shadow.table
  sll $t5, $a1, 6
  add $t4, $t4, $t5
#else
  la $t4, cor.table
  add $t4, $t4, $a1
  lw $t4, 0($t4)
#endif
  li $t5, 0x00ffffff
  li $t6, 0
  li $t7, 8
  li $t9, 0

cor.mostrar.loop:
  lb $t0, 0($t3)
  bne $t0, $zero, cor.mostrar.loop.zero
#if CORES_DETALHADAS != 0
  lw $t8, 0($t4)
  sw $t8, 0($t1)
#else
  sw $t4, 0($t1)
#endif
  j cor.mostrar.loop.proximo
cor.mostrar.loop.zero:
  sw $t5, 0($t1)
cor.mostrar.loop.proximo:
  addi $t3, $t3, 1
  addi $t1, $t1, 4
  addi $t6, $t6, 1
#if CORES_DETALHADAS != 0
  addi $t4, $t4, 4
#endif
  bne $t6, $t7, cor.mostrar.loop
#if CORES_DETALHADAS_2 != 0
  add $t5, $t5, $t9
  addi $t9, $t9, -0x00020202
#endif
  move $t6, $zero
  addi $t1, $t1, 480
  bne $t3, $t2, cor.mostrar.loop
cor.mostrar.fim:
  jr $ra


cor.mostrar_pilha:
  debug_r($a0)
  debug_r($a1)
  debug_r($a2)
  bne $a0, $zero, cor.mostrar_pilha.nao_zero
  jr $ra
cor.mostrar_pilha.nao_zero:
  li $t0, 15
  blt $a3, $t0, cor.mostrar_pilha.tamanho_blt_15
  li $t0, 31
  blt $a3, $t0, cor.mostrar_pilha.tamanho_blt_31
  li $t0, 63
  blt $a3, $t0, cor.mostrar_pilha.tamanho_blt_63

cor.mostrar_pilha.tamanho_max:
  mostrar_pilha($a0, $a2, $a1, 128, 9, 1)
  jr $ra
cor.mostrar_pilha.tamanho_blt_63:
  mostrar_pilha($a0, $a2, $a1, 64, 10, 2)
  jr $ra
cor.mostrar_pilha.tamanho_blt_31:
  mostrar_pilha($a0, $a2, $a1, 32, 11, 4)
  jr $ra
cor.mostrar_pilha.tamanho_blt_15:
  mostrar_pilha($a0, $a2, $a1, 16, 12, 8)
  jr $ra

.data
.macro shadow_table($l, $n, $s)
  .word $l $l $l $l $l $l $l $l
  .word $l $n $n $n $n $n $n $s
  .word $l $n $n $n $n $n $n $s
  .word $l $n $n $n $n $n $n $s
  .word $l $n $n $n $n $n $n $s
  .word $l $n $n $n $n $n $n $s
  .word $l $n $n $n $n $n $n $s
  .word $l $s $s $s $s $s $s $s
.end_macro

cor.table: .word 0x000000 0xff0000 0x00ff00 0x0000ff 0xbbee00 0xff00ff
cor.k.table: .word 0x000000 0x000101 0x010001 0x010100 0x010001 0x010001

cor.shadow.table:
#if CORES_DETALHADAS_2 != 0
#include "shadow_table.asm.h"

cor.pilha.shadow.table:
#include "stack_shadow_table.asm.h"
#else
cor.shadow.nada:
shadow_table(0x000000, 0x222222, 0x000000)

cor.shadow.vermelho:
shadow_table(0xffaaaa, 0xff0000, 0x550000)

cor.shadow.verde:
shadow_table(0xccffcc, 0x00ff00, 0x008800)

cor.shadow.azul:
shadow_table(0xaaaaff, 0x0000ff, 0x000055)

cor.shadow.amarelo:
shadow_table(0xffffaa, 0xbbee00, 0x88bb00)

cor.shadow.roxo:
shadow_table(0xffaaff, 0xff00ff, 0x770077)
#endif


cor.numero.table:
#include "cor_numeros.asm.h"

#endif

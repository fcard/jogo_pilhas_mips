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
.macro mostrar_cor_granular($cor, $graphics, $altura)
mostrar_cor_granular.loop:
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
.end_macro

.macro carregar_cor($resultado, $table, $pilha)
  lw $resultado, PILHA_COR($pilha)
  sll $resultado, $resultado, 2
  add $resultado, $table, $resultado
  lw $resultado, 0($resultado)
.end_macro

.macro mostrar_pilha($pilha, $x, $tamanho, $tamanho_max, $yshift, $altura)
  la $t0, cor.table
  carregar_cor($t1, $t0, $pilha)

  la $t2, static_data
  sll $t3, $x, 5
  add $t2, $t2, $t3

  li $t3, 8
  addi $t3, $t3, -$altura
  sll $t3, $t3, 9
  
  li $t4, $tamanho_max
  sub $t4, $t4, $tamanho
  sll $t4, $t4, $yshift
  sub $t4, $t4, $t3
  add $t2, $t2, $t4

  li $t3, 8
  mostrar_cor_granular($t1, $t2, $t3)

mostrar_pilha.loop:
  lw $pilha, PILHA_PROXIMO($pilha)
  beq $pilha, $zero, mostrar_pilha.loop.fim
  carregar_cor($t1, $t0, $pilha)
  li $t3, $altura
  mostrar_cor_granular($t1, $t2, $t3)
  j mostrar_pilha.loop
mostrar_pilha.loop.fim:
.end_macro

cor.mostrar:
  move $t8, $a0
  sll $a0, $a0, 6
  sll $a1, $a1, 2
  sll $a2, $a2, 5
  sll $a3, $a3, 12
  la $t1, static_data
  add $t1, $t1, $a2
  add $t1, $t1, $a3
  la $t3, cor.numero.table
  add $t3, $t3, $a0
  addi $t2, $t3, 64
  la $t4, cor.table
  add $t4, $t4, $a1
  lw $t4, 0($t4)
  li $t5, 0x00ffffff
  li $t6, 0
  li $t7, 8

cor.mostrar.loop:
  lb $t0, 0($t3)
  bne $t0, $zero, cor.mostrar.loop.zero
  sw $t4, 0($t1)
  j cor.mostrar.loop.proximo
cor.mostrar.loop.zero:
  sw $t5, 0($t1)
cor.mostrar.loop.proximo:
  addi $t3, $t3, 1
  addi $t1, $t1, 4
  addi $t6, $t6, 1
  bne $t6, $t7, cor.mostrar.loop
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
cor.table: .word 0x000000 0xff0000 0x00ff00 0x0000ff 0xbbee00 0xff00ff

cor.numero.table:
cor.numero.0:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0

cor.numero.1:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0

cor.numero.2:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 0 0 1 0 0 0
  .byte 0 0 0 0 1 0 0 0
  .byte 0 0 0 1 0 0 0 0
  .byte 0 0 1 0 0 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 0 0 0 0 0 0
  
cor.numero.4:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 1 0 1 0 0 0
  .byte 0 0 1 0 1 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 0 0 1 0 0 0
  .byte 0 0 0 0 1 0 0 0
  .byte 0 0 0 0 1 0 0 0
  .byte 0 0 0 0 0 0 0 0

cor.numero.8:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 1 0 1 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 1 0 1 0 0 0
  .byte 0 0 1 0 1 0 0 0
  .byte 0 0 1 1 1 0 0 0
  .byte 0 0 0 0 0 0 0 0

cor.numero.16:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 0 1 0 0 1 1 1
  .byte 0 1 1 0 0 1 0 0
  .byte 0 0 1 0 0 1 0 0
  .byte 0 0 1 0 0 1 1 1
  .byte 0 0 1 0 0 1 0 1
  .byte 0 1 1 1 0 1 1 1
  .byte 0 0 0 0 0 0 0 0

cor.numero.32:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 1 1 1 0 1 1 1
  .byte 0 0 0 1 0 0 0 1
  .byte 0 0 1 1 0 0 0 1
  .byte 0 1 1 1 0 0 1 0
  .byte 0 0 0 1 0 1 0 0
  .byte 0 1 1 1 0 1 1 1
  .byte 0 0 0 0 0 0 0 0

cor.numero.64:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 1 1 1 0 1 0 1
  .byte 0 1 0 0 0 1 0 1
  .byte 0 1 0 0 0 1 0 1
  .byte 0 1 1 1 0 0 0 1
  .byte 0 1 0 1 0 0 0 1
  .byte 0 1 1 1 0 0 0 1
  .byte 0 0 0 0 0 0 0 0

#endif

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

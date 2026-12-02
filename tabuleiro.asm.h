#ifndef JGP_MIPS_TABULEIRO
#define JGP_MIPS_TABULEIRO

#define DIRECAO_SUL 1
#define DIRECAO_NORTE 2
#define DIRECAO_LESTE 4
#define DIRECAO_OESTE 8
#define DIRECAO_NORDESTE 16
#define DIRECAO_NOROESTE 32
#define DIRECAO_SUDESTE  64
#define DIRECAO_SUDOESTE 128

#define TABULEIRO_TAMANHO 0
#define TABULEIRO_NUM_JOGADORES 1
#define TABULEIRO_JOGADORES 4

#define MEMORIA_POR_ESPACO  8
#define ESPACO_COORD_X 0
#define ESPACO_COORD_Y 1
#define ESPACO_TAMANHO 2
#define ESPACO_PODE_JOGAR_PARA 3
#define ESPACO_PILHA 4

#define MEMORIA_POR_JOGADOR 4
#define JOGADOR_NUM_JOGADAS 0

#define MEMORIA_POR_PILHA 8
#define PILHA_COR 0
#define PILHA_PROXIMO 4

.text
.macro cor_aleatoria($result, $permitidas)
  la $a1, tabuleiro.tamanho_cores
  add $a1, $a1, $permitidas
  lb $a1, 0($a1)

  li $v0, 42
  li $a0, 0
  syscall
  addi $a0, $a0, 1

  move $s0, $permitidas
  li $result, 0

cor_aleatoria.loop:
  andi $s1, $s0, 1
  bne  $s1, $zero, cor_aleatoria.loop.proximo
  sra $s0, $s0, 1
  addi $result, $result, 1
  j cor_aleatoria.loop

cor_aleatoria.loop.proximo:
  sra $s0, $s0, 1
  addi $result, $result, 1
  addi $a0, $a0, -1
  bne  $a0, $zero, cor_aleatoria.loop
  
.end_macro

.macro atualizar_cores_permitidas($cor, $permitidas, $num_espacos)
  li $s0, 6
  mul $s0, $s0, $cor
  addi $s0, $s0, -6
  li $s1, 1
  sllv $s1, $s1, $s0
  sub $num_espacos, $num_espacos, $s1
  srav $s1, $num_espacos, $s0
  andi $s1, $s1, 0x3f
  bne $s1, $zero, atualizar_cores_permitidas.fim
  li $s0, 1
  sllv $s0, $s0, $cor
  sra $s0, $s0, 1
  sub $permitidas, $permitidas, $s0
atualizar_cores_permitidas.fim:

.end_macro

.macro mover_pilha_inversamente($a, $b, $aux)
  beq $b, $zero, loop.fim
loop:
  lw $aux, PILHA_PROXIMO($b)
  sw $a, PILHA_PROXIMO($b)
  move $a, $b
  move $b, $aux
  bne $b, $zero, loop
loop.fim:

.end_macro

tabuleiro.criar:
  add $sp, $sp, -28
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)
  sw $s4, 20($sp)

  jal tabuleiro.mostrar_coordenadas

  move $t0, $a0
  mul $a0, $a0, $a0
  mul $a0, $a0, MEMORIA_POR_ESPACO
  mul $t1, $a1, MEMORIA_POR_JOGADOR
  add $a0, $a0, $t1
  addi $a0, $a0, 4
  li $v0, 9
  syscall
  sb $t0, 0($v0)
  sb $a1, 1($v0)
  sw $v0, 24($sp)
  move $t8, $a1
 
tabuleiro.criar.aleatorizar:
  la $t2, tabuleiro.criar.cores_aleatorias
  move $t5, $zero
  move $t6, $zero
  add $t7, $t2, $t0
  addi $t7, $t7, -1
  mul $t3, $t0, $t0
  div $t3, $t8
  mfhi $t4
  beq $t4, $zero, tabuleiro.criar.aleatorizar.div_espacos
  addi $t3, $t3, -4
  li $t5, 1
  div $t3, $t8
  mfhi $t4
  beq $t4, $zero, tabuleiro.criar.aleatorizar.div_espacos
  addi $t3, $t3, -1
  li $t6, 1
  div $t3, $t8
  mfhi $t4
  beq $t4, $zero, tabuleiro.criar.aleatorizar.div_espacos
  move $t5, $zero
  addi $t3, $t3, 4

tabuleiro.criar.aleatorizar.div_espacos:
  div $t3, $t8
  mflo $t4
  move $t3, $t4
  sll $t4, $t4, 6
  add $t3, $t3, $t4
  sll $t4, $t4, 6
  add $t3, $t3, $t4
  sll $t4, $t4, 6
  add $t3, $t3, $t4
  sll $t4, $t4, 6
  add $t3, $t3, $t4
  
tabuleiro.criar.aleatorizar.loop0.init:
  li $t4, 1
  sllv $t4, $t4, $t8
  addi $t4, $t4, -1
  addi $t2, $t2, 1
  
  sb $zero, -1($t2)
  bne $t5, $zero, tabuleiro.criar.aleatorizar.loop0
  cor_aleatoria($s2, $t4)
  sb $s2, -1($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)

tabuleiro.criar.aleatorizar.loop0:
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)
  addi $t2, $t2, 1
  bne $t2, $t7, tabuleiro.criar.aleatorizar.loop0

tabuleiro.criar.aleatorizar.loop0.fim:
  sb $zero, 0($t2)
  bne $t5, $zero, tabuleiro.criar.aleatorizar.loop_me.init
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)

tabuleiro.criar.aleatorizar.loop_me.init:
  mul $s0, $t0, $t0
  andi $s1, $s0, 1
  slti $s1, $s1, 1
  mul $s1, $s1, $t0
  sra $s1, $s1, 1
  sra $s0, $s0, 1
  sub $s0, $s0, $t0 
  add $t7, $t7, $s0
  add $t7, $t7, $s1
  addi $t7, $t7, 1
  addi $t2, $t2, 1

tabuleiro.criar.aleatorizar.loop_me:
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)
  addi $t2, $t2, 1
  bne $t2, $t7, tabuleiro.criar.aleatorizar.loop_me
  
tabuleiro.criar.aleatorizar.meio:
  sb $zero, 0($t2)
  bne $t6, $zero, tabuleiro.criar.aleatorizar.loop_md.init
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)

tabuleiro.criar.aleatorizar.loop_md.init:
  mul $s0, $t0, $t0
  andi $s2, $s0, 1
  andi $s1, $s0, 1
  slti $s1, $s1, 1
  mul $s1, $s1, $t0
  sra $s1, $s1, 1
  sra $s0, $s0, 1
  sub $s0, $s0, $t0 
  add $t7, $t7, $s0
  add $t7, $t7, $s2
  sub $t7, $t7, $s1
  addi $t2, $t2, 1

tabuleiro.criar.aleatorizar.loop_md:
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)
  addi $t2, $t2, 1
  bne $t2, $t7, tabuleiro.criar.aleatorizar.loop_md

tabuleiro.criar.aleatorizar.loop_fim.init:
  add $t7, $t7, $t0
  addi $t7, $t7, -1
  addi $t2, $t2, 1
  
  bne $t5, $zero, tabuleiro.criar.aleatorizar.loop_fim
  cor_aleatoria($s2, $t4)
  sb $s2, -1($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)

tabuleiro.criar.aleatorizar.loop_fim:
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)
  addi $t2, $t2, 1
  bne $t2, $t7, tabuleiro.criar.aleatorizar.loop_fim

tabuleiro.criar.aleatorizar.loop_fim.fim:
  bne $t5, $zero, tabuleiro.criar.mostrar_tabuleiro
  cor_aleatoria($s2, $t4)
  sb $s2, 0($t2)
  atualizar_cores_permitidas($s2, $t4, $t3)
  
tabuleiro.criar.mostrar_tabuleiro:
  move $s0, $t0
  la $s1, tabuleiro.criar.cores_aleatorias
  move $s2, $zero
  move $s3, $zero
  li $s4, 16
  sub $s4, $s4, $s0

tabuleiro.criar.mostrar_tabuleiro.loop:
  li $a0, 1
  lb $a1, 0($s1)
  sll $a2, $s2, 1
  add $a2, $a2, $s4
  sll $a3, $s3, 1
  add $a3, $a3, $s4
  jal cor.mostrar
  addi $s1, $s1, 1
  addi $s2, $s2, 1
  bne $s2, $s0, tabuleiro.criar.mostrar_tabuleiro.loop
  move $s2, $zero
  addi $s3, $s3, 1
  bne $s3, $s0, tabuleiro.criar.mostrar_tabuleiro.loop
 

tabuleiro.criar.atribuir_jogadores:
  lw $t0, 24($sp)
  lb $t1, TABULEIRO_TAMANHO($t0)
  lb $t2, TABULEIRO_NUM_JOGADORES($t0)
  mul $t3, $t2, MEMORIA_POR_JOGADOR
  addi $t3, $t3, 4
  add $t3, $t3, $t0
  addi $t4, $t0, 4
  
tabuleiro.criar.atribuir_jogadores.loop:
  sw $zero, 0($t4)
  addi $t4, $t4, 4
  bne $t4, $t3, tabuleiro.criar.atribuir_jogadores.loop

tabuleiro.criar.atribuir_espacos:
  addi $t2, $t0, TABULEIRO_JOGADORES
  move $t4, $t3
  move $t5, $zero
  move $t6, $zero
  la $t7, tabuleiro.criar.cores_aleatorias

tabuleiro.criar.atribuir_espacos.loop:
  lb $t8, 0($t7)
  li $t9, 1
  slt $t8, $t8, $t9
  sub $t8, $t9, $t8
  sb $t5, ESPACO_COORD_X($t4)
  sb $t6, ESPACO_COORD_Y($t4)
  sb $t8, ESPACO_TAMANHO($t4)

  li $s0, 0
  addi $s1, $t1, -1
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_fim

tabuleiro.criar.atribuir_espacos.dir_sul:
  beq $t6, $s1, tabuleiro.criar.atribuir_espacos.dir_norte
  add $s2, $t7, $t1
  lb $t8, 0($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_norte
  li $s0, DIRECAO_SUL
tabuleiro.criar.atribuir_espacos.dir_norte:
  beq $t6, $zero, tabuleiro.criar.atribuir_espacos.dir_leste
  sub $s2, $t7, $t1
  lb $t8, 0($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_leste
  ori $s0, $s0, DIRECAO_NORTE
tabuleiro.criar.atribuir_espacos.dir_leste:
  beq $t5, $s1, tabuleiro.criar.atribuir_espacos.dir_oeste
  lb $t8, 1($t7)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_oeste
  ori $s0, $s0, DIRECAO_LESTE
tabuleiro.criar.atribuir_espacos.dir_oeste:
  beq $t5, $zero, tabuleiro.criar.atribuir_espacos.dir_nordeste
  lb $t8, -1($t7)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_nordeste
  ori $s0, $s0, DIRECAO_OESTE
tabuleiro.criar.atribuir_espacos.dir_nordeste:
  beq $t5, $s1, tabuleiro.criar.atribuir_espacos.dir_noroeste
  beq $t6, $zero, tabuleiro.criar.atribuir_espacos.dir_noroeste
  sub $s2, $t7, $t1
  lb $t8, 1($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_noroeste
  ori $s0, $s0, DIRECAO_NORDESTE
tabuleiro.criar.atribuir_espacos.dir_noroeste:
  beq $t5, $zero, tabuleiro.criar.atribuir_espacos.dir_sudeste
  beq $t6, $zero, tabuleiro.criar.atribuir_espacos.dir_sudeste
  sub $s2, $t7, $t1
  lb $t8, -1($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_sudeste
  ori $s0, $s0, DIRECAO_NOROESTE
tabuleiro.criar.atribuir_espacos.dir_sudeste:
  beq $t5, $s1, tabuleiro.criar.atribuir_espacos.dir_sudoeste
  beq $t6, $s1, tabuleiro.criar.atribuir_espacos.dir_sudoeste
  add $s2, $t7, $t1
  lb $t8, 1($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_sudoeste
  ori $s0, $s0, DIRECAO_SUDESTE
tabuleiro.criar.atribuir_espacos.dir_sudoeste:
  beq $t5, $zero, tabuleiro.criar.atribuir_espacos.dir_fim
  beq $t6, $s1, tabuleiro.criar.atribuir_espacos.dir_fim
  add $s2, $t7, $t1
  lb $t8, -1($s2)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.dir_fim
  ori $s0, $s0, DIRECAO_SUDOESTE
tabuleiro.criar.atribuir_espacos.dir_fim:
  sb $s0, ESPACO_PODE_JOGAR_PARA($t4)

tabuleiro.criar.atribuir_espacos.num_jogadas:
  lb $t8, 0($t7)
  beq $t8, $zero, tabuleiro.criar.atribuir_espacos.pilha.vazia
  addi $s1, $t8, -1
  mul $s1, $s1, MEMORIA_POR_JOGADOR
  add $s1, $s1, $t2
  la $s2, tabuleiro.tamanho_direcao
  add $s2, $s2, $s0
  lb $s2, 0($s2)
  lw $s3, 0($s1)
  add $s3, $s3, $s2
  sw $s3, 0($s1)
  
tabuleiro.criar.atribuir_espacos.pilha:
  li $a0, MEMORIA_POR_PILHA
  li $v0, 9
  syscall
  sw $v0, ESPACO_PILHA($t4)
  sw $t8, 0($v0)
  sw $zero, 4($v0)
  j tabuleiro.criar.atribuir_espacos.pilha.fim
tabuleiro.criar.atribuir_espacos.pilha.vazia:
  sw $zero, 4($t4)
tabuleiro.criar.atribuir_espacos.pilha.fim:

  addi $t4, $t4, MEMORIA_POR_ESPACO
  addi $t7, $t7, 1
  addi $t5, $t5, 1
  bne $t5, $t1, tabuleiro.criar.atribuir_espacos.loop
  move $t5, $zero
  addi $t6, $t6, 1
  bne $t6, $t1, tabuleiro.criar.atribuir_espacos.loop

  move $v0, $t0
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  lw $s4, 20($sp)
  addi $sp, $sp, 28
  jr $ra


tabuleiro.mover:
  add $sp, $sp, -36
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)
  sw $s4, 20($sp)
  sw $s5, 24($sp)
  sw $s6, 28($sp)
  sw $s7, 32($sp)

  li $v0, 0
  lb $t9, TABULEIRO_NUM_JOGADORES($a0)

  add $s0, $a0, TABULEIRO_JOGADORES
  li $t0, MEMORIA_POR_JOGADOR
  mul $t0, $t0, $t9
  add $s0, $s0, $t0

  lb $t8, TABULEIRO_TAMANHO($a0)
  sll $t0, $a1, 3
  sll $t1, $a2, 3
  mul $t1, $t1, $t8
  add $t0, $t0, $t1
  add $t0, $t0, $s0

  lw $s5, ESPACO_PILHA($t0)
  beq $s5, $zero, tabuleiro.mover.retorno

  lbu $t1, ESPACO_PODE_JOGAR_PARA($t0)
  and $t2, $t1, $a3
  beq $t2, $zero, tabuleiro.mover.retorno

  la $t1, tabuleiro.direcao_xdelta
  la $t2, tabuleiro.direcao_ydelta
  add $t1, $t1, $a3
  add $t2, $t2, $a3
  lb $s3, 0($t1)
  lb $s4, 0($t2)
  add $s3, $s3, $a1
  add $s4, $s4, $a2
  sll $t1, $s3, 3
  sll $t2, $s4, 3
  mul $t2, $t2, $t8
  add $t1, $t1, $t2
  add $t1, $t1, $s0
  
  lbu $t2, ESPACO_TAMANHO($t1)
  lbu $t3, ESPACO_TAMANHO($t0)
  add $t2, $t2, $t3
  sb $t2, ESPACO_TAMANHO($t1)
  sb $zero, ESPACO_TAMANHO($t0)

  lw $s6, ESPACO_PILHA($t1)
  lw $t4, PILHA_COR($s5)
  lw $t5, PILHA_COR($s6)
  move $t2, $zero

  mover_pilha_inversamente($t2, $s5, $t3)
  mover_pilha_inversamente($t2, $s6, $t3)
  mover_pilha_inversamente($s6, $t2, $t3)

  sw $zero, ESPACO_PILHA($t0)
  sw $s6, ESPACO_PILHA($t1)

  lbu $s5, ESPACO_PODE_JOGAR_PARA($t0)
  lbu $s6, ESPACO_PODE_JOGAR_PARA($t1)

  sb $zero, ESPACO_PODE_JOGAR_PARA($t0)
  sb $zero, ESPACO_PODE_JOGAR_PARA($t1)

  la $s7, tabuleiro.tamanho_direcao
  add $s5, $s5, $s7 
  add $s6, $s6, $s7 
  lb $s5, 0($s5)
  lb $s6, 0($s6)

  addi $t4, $t4, -1
  addi $t5, $t5, -1
  mul $t4, $t4, 6
  mul $t5, $t5, 6
  sllv $t4, $s5, $t4
  sllv $t5, $s6, $t5
  add $t5, $t5, $t4
  move $t4, $zero
  debug_r($s5)
  debug_r($s6)

  li $t2, 1
  li $t3, 256

  la $s1, tabuleiro.direcao_xdelta
  la $s2, tabuleiro.direcao_ydelta
  li $s5, 1
  la $s6, tabuleiro.direcao_inversa
  
tabuleiro.mover.checar_jogadas_para_origem:
  add $t6, $s1, $t2
  add $t7, $s2, $t2
  lb $t6, 0($t6)
  lb $t7, 0($t7)
  add $t6, $t6, $a1
  add $t7, $t7, $a2
  bgeu $t6, $t8, tabuleiro.mover.checar_jogadas_para_origem.proximo
  bgeu $t7, $t8, tabuleiro.mover.checar_jogadas_para_origem.proximo
  sll $t6, $t6, 3
  sll $t7, $t7, 3
  mul $t7, $t7, $t8
  add $t6, $t6, $t7
  add $t6, $t6, $s0
  lb $t7, ESPACO_PODE_JOGAR_PARA($t6)
  add $t0, $s6, $t2
  lb $t0, 0($t0)
  and $s7, $t7, $t0
  beq $s7, $zero, tabuleiro.mover.checar_jogadas_para_origem.proximo
  sub $t7, $t7, $t0
  sb $t7, ESPACO_PODE_JOGAR_PARA($t6)
  lw $t7, ESPACO_PILHA($t6)
  lw $t7, PILHA_COR($t7)
  addi $t7, $t7, -1
  mul $t7, $t7, 6
  sllv $s7, $s5, $t7
  add $t5, $t5, $s7

tabuleiro.mover.checar_jogadas_para_origem.proximo:
  sll $t2, $t2, 1
  bne $t2, $t3, tabuleiro.mover.checar_jogadas_para_origem


  li $t2, 1

tabuleiro.mover.checar_jogadas_para_destino:
  add $t6, $s1, $t2
  add $t7, $s2, $t2
  lb $t6, 0($t6)
  lb $t7, 0($t7)
  add $t6, $t6, $s3
  add $t7, $t7, $s4
  bgeu $t6, $t8, tabuleiro.mover.checar_jogadas_para_destino.proximo
  bgeu $t7, $t8, tabuleiro.mover.checar_jogadas_para_destino.proximo
  sll $t6, $t6, 3
  sll $t7, $t7, 3
  mul $t7, $t7, $t8
  add $t6, $t6, $t7
  add $t6, $t6, $s0
  lb $t7, ESPACO_TAMANHO($t6)
  lb $s7, ESPACO_TAMANHO($t1)
  beq $t7, $zero, tabuleiro.mover.checar_jogadas_para_destino.proximo
  blt $t7, $s7, tabuleiro.mover.checar_jogadas_para_destino.tamanho_maior
  beq $t7, $s7, tabuleiro.mover.checar_jogadas_para_destino.tamanhos_iguais

  lbu $t7, ESPACO_PODE_JOGAR_PARA($t6)
  add $t0, $s6, $t2
  lbu $t0, 0($t0)
  and $s7, $t7, $t0
  bne $s7, $zero, tabuleiro.mover.checar_jogadas_para_destino.proximo
  add $t7, $t7, $t0
  sb $t7, ESPACO_PODE_JOGAR_PARA($t6)
  lw $t7, ESPACO_PILHA($t6)
  lw $t7, PILHA_COR($t7)
  addi $t7, $t7, -1
  mul $t7, $t7, 6
  sllv $s7, $s5, $t7
  add $t4, $t4, $s7
  j tabuleiro.mover.checar_jogadas_para_destino.proximo


tabuleiro.mover.checar_jogadas_para_destino.tamanhos_iguais:
  lbu $t7, ESPACO_PODE_JOGAR_PARA($t6)
  add $t0, $s6, $t2
  lbu $t0, 0($t0)
  and $s7, $t7, $t0
  bne $s7, $zero, tabuleiro.mover.checar_jogadas_para_destino.adicionar_jogada
  add $t7, $t7, $t0
  sb $t7, ESPACO_PODE_JOGAR_PARA($t6)
  lw $t7, ESPACO_PILHA($t6)
  lw $t7, PILHA_COR($t7)
  addi $t7, $t7, -1
  mul $t7, $t7, 6
  sllv $s7, $s5, $t7
  add $t4, $t4, $s7
  j tabuleiro.mover.checar_jogadas_para_destino.adicionar_jogada

tabuleiro.mover.checar_jogadas_para_destino.tamanho_maior:
  lbu $t7, ESPACO_PODE_JOGAR_PARA($t6)
  add $t0, $s6, $t2
  lbu $t0, 0($t0)
  and $s7, $t7, $t0
  beq $s7, $zero, tabuleiro.mover.checar_jogadas_para_destino.adicionar_jogada
  sub $t7, $t7, $t0
  sb $t7, ESPACO_PODE_JOGAR_PARA($t6)
  lw $t7, ESPACO_PILHA($t6)
  lw $t7, PILHA_COR($t7)
  addi $t7, $t7, -1
  mul $t7, $t7, 6
  li $s7, 1
  sllv $s7, $s7, $t7
  add $t5, $t5, $s7

tabuleiro.mover.checar_jogadas_para_destino.adicionar_jogada:
  lbu $t7, ESPACO_PODE_JOGAR_PARA($t1)
  add $t7, $t7, $t2
  sb $t7, ESPACO_PODE_JOGAR_PARA($t1)
  lw $t7, ESPACO_PILHA($t1)
  lw $t7, PILHA_COR($t7)
  addi $t7, $t7, -1
  mul $t7, $t7, 6
  li $s7, 1
  sllv $s7, $s7, $t7
  add $t4, $t4, $s7

tabuleiro.mover.checar_jogadas_para_destino.proximo:
  sll $t2, $t2, 1
  bne $t2, $t3, tabuleiro.mover.checar_jogadas_para_destino

  lw $s0, ESPACO_PILHA($t1)
  lw $s0, PILHA_COR($s0)
  lb $s1, ESPACO_TAMANHO($t1)

  addi $t0, $a0, TABULEIRO_JOGADORES
  move $t1, $t4
  move $t2, $t5

  andi $t3, $t1, 0x3f
  andi $t4, $t2, 0x3f
  lw $t5, 0($t0)
  add $t5, $t5, $t3
  sub $t5, $t5, $t4
  sw $t5, 0($t0)
  debug_r($t5)

  sra $t1, $t1, 6
  sra $t2, $t2, 6
  andi $t3, $t1, 0x3f
  andi $t4, $t2, 0x3f
  lw $t5, 4($t0)
  add $t5, $t5, $t3
  sub $t5, $t5, $t4
  sw $t5, 4($t0)
  debug_r($t5)

  sra $t1, $t1, 6
  sra $t2, $t2, 6
  andi $t3, $t1, 0x3f
  andi $t4, $t2, 0x3f
  lw $t5, 8($t0)
  add $t5, $t5, $t3
  sub $t5, $t5, $t4
  sw $t5, 8($t0)

  sra $t1, $t1, 6
  sra $t2, $t2, 6
  andi $t3, $t1, 0x3f
  andi $t4, $t2, 0x3f
  lw $t5, 12($t0)
  add $t5, $t5, $t3
  sub $t5, $t5, $t4
  sw $t5, 12($t0)

  sra $t3, $t1, 6
  sra $t4, $t2, 6
  lw $t5, 16($t0)
  add $t5, $t5, $t3
  sub $t5, $t5, $t4
  sw $t5, 16($t0)

  li $t0, 16
  lb $t1, TABULEIRO_TAMANHO($a0)
  sub $s5, $t0, $t1

  sll $a3, $a2, 1
  add $a3, $a3, $s5
  sll $a2, $a1, 1
  add $a2, $a2, $s5
  li $a0, 0
  li $a1, 0
  jal cor.mostrar

  move $a0, $s1
  move $a1, $s0
  sll $a2, $s3, 1
  add $a2, $a2, $s5
  sll $a3, $s4, 1
  add $a3, $a3, $s5
  jal cor.mostrar

  li $v0, 1
tabuleiro.mover.retorno:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  lw $s4, 20($sp)
  lw $s5, 24($sp)
  lw $s6, 28($sp)
  lw $s7, 32($sp)
  add $sp, $sp, 36
  jr $ra


tabuleiro.jogar_cpu:
  addi $t0, $a0, TABULEIRO_JOGADORES
  lb $t1, TABULEIRO_NUM_JOGADORES($a0)
  mul $t1, $t1, MEMORIA_POR_JOGADOR
  add $t0, $t0, $t1

  lb $t1, TABULEIRO_TAMANHO($a0)
  mul $t1, $t1, $t1
  mul $t1, $t1, MEMORIA_POR_ESPACO
  add $t1, $t1, $t0

  la $t2, tabuleiro.jogar_cpu.xy
  move $t3, $t2

  li $t4, 0
  li $t6, 75

tabuleiro.jogar_cpu.loop:
  lbu $t5, ESPACO_PODE_JOGAR_PARA($t0)
  beq $t5, $zero, tabuleiro.jogar_cpu.loop.proximo
  lw $t5, ESPACO_PILHA($t0)
  beq $t5, $zero, tabuleiro.jogar_cpu.loop.proximo
  lw $t5, PILHA_COR($t5)
  addi $t5, $t5, -1
  bne $t5, $a1, tabuleiro.jogar_cpu.loop.proximo
  lb $t5, ESPACO_TAMANHO($t0)
  blt $t5, $t4, tabuleiro.jogar_cpu.loop.proximo
  beq $t5, $t4, tabuleiro.jogar_cpu.loop.eq
  beq $t4, $zero tabuleiro.jogar_cpu.loop.novo_xy
  li $a0, 0
  li $a1, 100
  li $v0, 42
  syscall
  blt $a0, $t6, tabuleiro.jogar_cpu.loop.proximo
tabuleiro.jogar_cpu.loop.novo_xy:
  move $t4, $t5
  addi $t3, $t2, 4
  sw $t0, 0($t2)
  j tabuleiro.jogar_cpu.loop.proximo

tabuleiro.jogar_cpu.loop.eq:
  sw $t0, 0($t3)
  addi $t3, $t3, 4
  
tabuleiro.jogar_cpu.loop.proximo:
  addi $t0, $t0, MEMORIA_POR_ESPACO
  bne $t0, $t1, tabuleiro.jogar_cpu.loop
  
  sub $a1, $t3, $t2
  sra $a1, $a1, 2
  li $a0, 0
  li $v0, 42
  syscall

  sll $t0, $a0, 2
  add $t0, $t0, $t2
  lw $t0, 0($t0)

  lbu $t1, ESPACO_PODE_JOGAR_PARA($t0)
  la $a1, tabuleiro.tamanho_direcao
  add $a1, $a1, $t1
  lb $a1, 0($a1)
  li $a0, 0
  li $v0, 42
  syscall
  
  addi $t2, $a0, 1
  li $t3, 1
tabuleiro.jogar_cpu.loop_direcao:
  andi $t4, $t1, 1
  bne  $t4, $zero, tabuleiro.jogar_cpu.loop_direcao.proximo
  sra $t1, $t1, 1
  sll $t3, $t3, 1
  j tabuleiro.jogar_cpu.loop_direcao

tabuleiro.jogar_cpu.loop_direcao.proximo:
  sra $t1, $t1, 1
  sll $t3, $t3, 1
  addi $t2, $t2, -1
  bne  $t2, $zero, tabuleiro.jogar_cpu.loop_direcao
  
  move $v0, $t0
  sra $v1, $t3, 1
  jr $ra


tabuleiro.mostrar_coordenadas:
  move $t8, $a0
  li $t1, 16
  sub $t0, $t1, $t8
  addi $t0, $t0, -4
  sll $t1, $t0, 11
  addi $t0, $t0, 2
  sll $t0, $t0, 4
  add $t1, $t0, $t1
  la $t0, static_data
  add $t0, $t0, $t1
  li $t1, 0xffffff
#include "tabuleiro_coordenadas.asm.h"
  jr $ra
  

.data
.align 4
tabuleiro.jogar_cpu.xy:
.space 400

tabuleiro.direcao_inversa:
 .byte 0
 .byte DIRECAO_NORTE
 .byte DIRECAO_SUL
 .byte 0 DIRECAO_OESTE
 .byte 0 0 0 DIRECAO_LESTE
 .byte 0 0 0 0 0 0 0 DIRECAO_SUDOESTE
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 DIRECAO_SUDESTE
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 DIRECAO_NOROESTE
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 DIRECAO_NORDESTE

tabuleiro.direcao_xdelta:
 .byte 0
 .byte 0 0 0 1 0 0 0 -1
 .byte 0 0 0 0 0 0 0 1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 -1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 -1
 
tabuleiro.direcao_ydelta:
 .byte 0
 .byte 1 -1 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 -1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 -1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 1
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 0
 .byte 0 0 0 0 0 0 0 1

tabuleiro.tamanho_direcao:
  .byte 0 1 1 2 1 2 2 3 1 2 2 3 2 3 3 4
  .byte 1 2 2 3 2 3 3 4 2 3 3 4 3 4 4 5
  .byte 1 2 2 3 2 3 3 4 2 3 3 4 3 4 4 5
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 1 2 2 3 2 3 3 4 2 3 3 4 3 4 4 5
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 3 4 4 5 4 5 5 6 4 5 5 6 5 6 6 7
  .byte 1 2 2 3 2 3 3 4 2 3 3 4 3 4 4 5
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 3 4 4 5 4 5 5 6 4 5 5 6 5 6 6 7
  .byte 2 3 3 4 3 4 4 5 3 4 4 5 4 5 5 6
  .byte 3 4 4 5 4 5 5 6 4 5 5 6 5 6 6 7
  .byte 3 4 4 5 4 5 5 6 4 5 5 6 5 6 6 7
  .byte 4 5 5 6 5 6 6 7 5 6 6 7 6 7 7 8

tabuleiro.criar.cores_aleatorias:
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0
  .byte 0 0 0 0 0 0 0 0 0 0

tabuleiro.tamanho_cores:
  .byte 0 1 1 2 1 2 2 3 1 2 2 3 2 3 3 4
  .byte 1 2 2 3 2 3 3 4 2 3 3 4 3 4 4 5



#endif

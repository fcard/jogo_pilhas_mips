#ifndef JGP_MIPS_ERRO
#define JGP_MIPS_ERRO

#define SUCESSO 0
#define ERRO_FALTA_DE_MEMORIA 1
#define ERRO_PILHA_VAZIA 2
#define ERRO_PILHA_NULA 3
#define ERRO_TAMANHO_ACIMA_DO_LIMITE 4

.text
erro.validar:
  beq $a0, $zero, erro.validar.sucesso
  addi $t0, $a0, -1
  sll $t0, $t0, 5
  la $t1, erro.string.table
  move $t2, $a0

  add $a0, $t0, $t1
  li $v0, 4
  syscall

  addi $a0, $t2, 200
  li $v0, 17
  syscall
 
erro.validar.sucesso:
  jr $ra

.data
erro.string.table:
erro.string.falta_de_memoria: .ascii "Falta de memoria.\n"
                              .byte 0 0 0 0 0 0 0 0 0 0 0 0 0 0
erro.string.pilha_vazia:      .ascii "Pilha vazia.\n"             
                              .byte 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
erro.string.pilha_nula:       .ascii "Pilha nula.\n"
                              .byte 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
erro.string.tamanho_acima:    .ascii "Tamanho acima do limite.\n"
                              .byte 0 0 0 0 0 0 0

#endif

function shadow_table(l,n,s,k0,k1)
  L = [l for i in 1:128]
  N = [n for i in 1:128]
  S = [s for i in 1:128]
  for i in 1:64
    L[i] += div(64-i,2)*k0
    N[i] += div(5(64-i),2)*k0
    S[i] += (64-i)*k0
  end
  for i in 65:128
    L[i] -= (div(i-65,2)*k1) | (div(i-65,2)*k0)
    N[i] -= div(5(i-65),2)*k1
    S[i] -= (i-65)*k1
  end
  return (L,N,S)
end

NADA = ("nada",
        shadow_table(0x000000, 0x222222, 0x000000, 0x000000, 0x000000))
VERMELHO = ("vermelho",
	    shadow_table(0xffaaaa, 0xff0000, 0x550000, 0x000101, 0x010000))
VERDE = ("verde",
	 shadow_table(0xccffcc, 0x00ff00, 0x008800, 0x010001, 0x000100))
AZUL = ("azul",
	shadow_table(0xaaaaff, 0x0000ff, 0x000055, 0x010100, 0x000001))
AMARELO = ("amarelo",
	   shadow_table(0xffffaa, 0xb0ee00, 0x88bb00, 0x000001, 0x010100))
ROXO = ("roxo",
	shadow_table(0xffaaff, 0xff00ff, 0x770077, 0x000100, 0x010001))

open("stack_shadow_table.asm.h", "w") do file
  for (nome, (L,N,S)) in [NADA, VERMELHO, VERDE, AZUL, AMARELO, ROXO]
    print(file, "cor.pilha.shadow.$nome:")
    print(file, "\n  .word")
    for i in 1:128
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(L[i], base=256, pad=3))...]))")
    end
    print(file, "\n  .word")
    for i in 1:128
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(N[i], base=256, pad=3))...]))")
    end
    print(file, "\n  .word")
    for i in 1:128
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(S[i], base=256, pad=3))...]))")
    end
    println(file, "\n  .space 512")
  end
  println(file, "\n")
end


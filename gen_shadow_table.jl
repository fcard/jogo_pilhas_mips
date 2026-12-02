function shadow_table(a,b,c,d,e,k)
  A = [
     a a a a a a a a
     a b b b b b b e
     a b c c c c b e
     a b c d d c b e
     a b c d d c b e
     a b c c c c b e
     a b b b b b b e
     a e e e e e e e
  ]
  for i in 1:8
    for j in 1:8
      if A[i,j] == a
	A[i,j] += div(3(8-i)*k + 3(8-j)*k, 4)
      else
	A[i,j] += div(2(8-i)*(8-i)*k + 2(8-j)*(8-j)*k, 4)
      end
    end
  end
  return A
end

NADA = ("nada",
        shadow_table(0x000000, 0x101010, 0x222222, 0x444444, 0x000000, 0x000000))
VERMELHO = ("vermelho",
	    shadow_table(0xffaaaa, 0xff0000, 0xff2222, 0xff3333, 0x550000, 0x000404))
VERDE = ("verde",
	 shadow_table(0xccffcc, 0x00ff00, 0x22ff22, 0x33ff33, 0x008800, 0x040004))
AZUL = ("azul",
	shadow_table(0xaaaaff, 0x0000ff, 0x2222ff, 0x3333ff, 0x000055, 0x040400))
AMARELO = ("amarelo",
	   shadow_table(0xffffaa, 0xb0ee00, 0xc0f022, 0xd0f82a, 0x88bb00, 0x000006))
ROXO = ("roxo",
	shadow_table(0xffaaff, 0xff00ff, 0xff22ff, 0xff33ff, 0x770077, 0x000400))

open("shadow_table.asm.h", "w") do file
  for (nome, matriz) in [NADA, VERMELHO, VERDE, AZUL, AMARELO, ROXO]
    print(file, "cor.shadow.$nome:")
    for i in 1:8
      print(file, "\n  .word")
      for j in 1:8
	print(file, " 0x$(bytes2hex(UInt8[reverse(digits(matriz[i,j], base=256, pad=3))...]))")
      end
    end
    println(file, "\n")
  end
end


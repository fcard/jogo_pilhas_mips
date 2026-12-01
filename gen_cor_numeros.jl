A0 = [
 1 1 1
 1 0 1
 1 0 1
 1 0 1
 1 0 1
 1 1 1
]

A1 = [
 0 1 0
 1 1 0
 0 1 0
 0 1 0
 0 1 0
 1 1 1
]

A2 = [
 1 1 1
 0 0 1
 0 0 1
 0 1 0
 1 0 0
 1 1 1
]

A3 = [
 1 1 1
 0 0 1
 1 1 1
 0 0 1
 1 0 1
 1 1 1
]

A4 = [
 1 0 1
 1 0 1
 1 1 1
 0 0 1
 0 0 1
 0 0 1
]

A5 = [
 1 1 1
 1 0 0
 1 1 1
 0 0 1
 0 0 1
 1 1 1
]

A6 = [
 1 1 1
 1 0 0
 1 1 1
 1 0 1
 1 0 1
 1 1 1
]

A7 = [
 1 1 1
 0 0 1
 0 0 1
 0 0 1
 0 0 1
 0 0 1
]

A8 = [
 1 1 1
 1 0 1
 1 1 1
 1 0 1
 1 0 1
 1 1 1
]

A9 = [
 1 1 1
 1 0 1
 1 1 1
 0 0 1
 0 0 1
 0 0 1
]

B = [A0,A1,A2,A3,A4,A5,A6,A7,A8,A9]

open("cor_numeros.asm.h", "w") do file
  for b in 0:9
    for a in 0:9
      println(file, "cor.numero.$(b*10 + a):")
      println(file, "  .byte 0 0 0 0 0 0 0 0")
      Ax = B[a+1]
      Bx = B[b+1]
      for i in 1:6
        if b == 0
	  if a < 2
            println(file, "  .byte 0 0 0 0 0 0 0 0")
	  else
            println(file, "  .byte 0 0 $(Ax[i,1]) $(Ax[i,2]) $(Ax[i,3]) 0 0 0")
	  end
        else 
          println(file, "  .byte 0 $(Bx[i,1]) $(Bx[i,2]) $(Bx[i,3]) 0 $(Ax[i,1]) $(Ax[i,2]) $(Ax[i,3])")
        end
      end
      println(file, "  .byte 0 0 0 0 0 0 0 0\n")
    end
  end
  println(file,
"""
cor.numero.100:
  .byte 0 0 0 0 0 0 0 0
  .byte 0 1 0 0 0 0 1 0
  .byte 0 0 1 0 0 1 0 0
  .byte 0 0 0 1 1 0 0 0
  .byte 0 0 0 1 1 0 0 0
  .byte 0 0 1 0 0 1 0 0
  .byte 0 1 0 0 0 0 1 0
  .byte 0 0 0 0 0 0 0 0
""")

end


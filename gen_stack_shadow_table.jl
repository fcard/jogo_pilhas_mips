function get_hsl(p)
  r = p & 0xff0000
  g = p & 0x00ff00
  b = p & 0x0000ff
  
  rp = (r >> 16)/255
  gp = (g >> 8)/255
  bp = b/255

  M = max(rp, gp, bp)
  m = min(rp, gp, bp)

  c = M - m
  if c == 0
    return (0, 0, m)
  else
    h = (M + m)/2
    s = (M + m)/2
    l = (M + m)/2

    if l > 0.5
      s = c / (2 - M - m)
    else
      s = c / (M + m)
    end

    if M == rp
      h = (gp - bp)/c
      if gp < bp
        h += 6
      end
    elseif M == gp
      h = (bp - rp)/c + 2
    else
      h = (rp - gp)/c + 4
    end

    h /= 6
    return (h,s,l)
  end
end

function hue2rgb(p,q,t)
  if t < 0
    t += 1
  end
  if t > 1
    t -= 1
  end
  if t < 1/6
    return p + (q - p) * 6 * t
  elseif t < 1/2
    return q
  elseif t < 2/3
    return p + (q - p) * (2/3 - t) * 6
  else
    return p
  end
end

function get_rgb(h,s,l)
  if s == 0
    return (round(Int,255*l), round(Int,255*l), round(Int,255*l))
  else
    q = l
    if l < 0.5
      q *= 1 + s
    else
      q += s - l*s
    end
    p = 2 * l - q;
    r = round(Int, hue2rgb(p, q, h + 1/3) * 255)
    g = round(Int, hue2rgb(p, q, h) * 255)
    b = round(Int, hue2rgb(p, q, h - 1/3) * 255)
    return (r,g,b)
  end
end

function apply_shadow(hsl,n,d)
  h, s, l = hsl
  r, g, b = get_rgb(h, s, min(1.0, n*l/d))
  return (r << 16) | (g << 8) | b
end

function shadow_table(l,n,s)
  L = [l for i in 1:256]
  N = [n for i in 1:256]
  S = [s for i in 1:256]
  hsl_l = get_hsl(l)
  hsl_n = get_hsl(n)
  hsl_s = get_hsl(s)
  for i in 1:96
    L[i] = apply_shadow(hsl_l, div(96-i,6)+16, 16)
    N[i] = apply_shadow(hsl_n, div(96-i,6)+16, 16)
    S[i] = apply_shadow(hsl_s, div(96-i,6)+16, 16)
  end
  for i in 97:256
    L[i] = apply_shadow(hsl_l, 64, i-32)
    N[i] = apply_shadow(hsl_n, 64, i-32)
    S[i] = apply_shadow(hsl_s, 64, i-32)
  end
  return (L,N,S)
end

NADA = ("nada", shadow_table(0x000000, 0x222222, 0x000000))
VERMELHO = ("vermelho", shadow_table(0xffaaaa, 0xff0000, 0x550000))
VERDE = ("verde", shadow_table(0xccffcc, 0x00ff00, 0x008800))
AZUL = ("azul", shadow_table(0xaaaaff, 0x0000ff, 0x000055))
AMARELO = ("amarelo", shadow_table(0xffffaa, 0xb0ee00, 0x88bb00))
ROXO = ("roxo", shadow_table(0xffaaff, 0xff00ff, 0x770077))

open("stack_shadow_table.asm.h", "w") do file
  for (nome, (L,N,S)) in [NADA, VERMELHO, VERDE, AZUL, AMARELO, ROXO]
    print(file, "cor.pilha.shadow.$nome:")
    print(file, "\n  .word")
    for i in 1:256
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(L[i], base=256, pad=3))...]))")
    end
    print(file, "\n  .word")
    for i in 1:256
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(N[i], base=256, pad=3))...]))")
    end
    print(file, "\n  .word")
    for i in 1:256
      print(file, " 0x$(bytes2hex(UInt8[reverse(digits(S[i], base=256, pad=3))...]))")
    end
    println(file, "\n  .space 1024")
  end
  println(file, "\n")
end


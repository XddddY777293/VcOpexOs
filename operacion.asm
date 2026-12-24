section .text
    global _sumar_asm
    global _restar_asm
    global _multiplicar_asm
    global _dividir_asm
    global _distancia_km_asm
    global _leer_ciclos_cpu_asm
    global _sumar_arreglo_asm

_sumar_asm:
    mov rax, rdi
    add rax, rsi
    ret

_restar_asm:
    mov rax, rdi
    sub rax, rsi
    ret

_multiplicar_asm:
    mov rax, rdi
    imul rax, rsi
    ret

_dividir_asm:
    mov rax, rdi
    cqo
    idiv rsi
    ret

_distancia_km_asm:
    subsd xmm2, xmm0
    mulsd xmm2, xmm4
    subsd xmm3, xmm1
    mulsd xmm3, xmm4
    mulsd xmm2, xmm2
    mulsd xmm3, xmm3
    addsd xmm2, xmm3
    sqrtsd xmm0, xmm2
    ret

_leer_ciclos_cpu_asm:
    rdtsc
    shl rdx, 32
    or rax, rdx
    ret

_sumar_arreglo_asm:
    xor rax, rax
    test rsi, rsi
    jz .fin
.bucle:
    add rax, [rdi]
    add rdi, 8
    dec rsi
    jnz .bucle
.fin:
    ret

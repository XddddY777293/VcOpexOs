section .text
    global _sumar_asm
    global _restar_asm
    global _multiplicar_asm
    global _dividir_asm
    global _distancia_km_asm
    global _leer_ciclos_cpu_asm
    global _sumar_arreglo_asm
    global _obtener_vendor_cpu_asm
    global _cifrar_xor_asm
    global _hash_password_asm
    global _bit_and_asm
    global _bit_or_asm
    global _bit_xor_asm
    global _bit_shl_asm
    global _comprimir_rle_asm
    global _xorshift64_asm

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

_obtener_vendor_cpu_asm:
    push rbx
    xor eax, eax
    cpuid
    mov [rdi], ebx
    mov [rdi + 4], edx
    mov [rdi + 8], ecx
    mov byte [rdi + 12], 0
    pop rbx
    ret

_cifrar_xor_asm:
    test rsi, rsi
    jz .done
.loop_xor:
    xor byte [rdi], dl
    inc rdi
    dec rsi
    jnz .loop_xor
.done:
    ret

_hash_password_asm:
    mov rax, 5381
.hash_loop:
    movzx rcx, byte [rdi]
    test rcx, rcx
    jz .hash_end
    mov rdx, rax
    shl rax, 5
    add rax, rdx
    xor rax, rcx
    inc rdi
    jmp .hash_loop
.hash_end:
    ret

_bit_and_asm:
    mov rax, rdi
    and rax, rsi
    ret

_bit_or_asm:
    mov rax, rdi
    or rax, rsi
    ret

_bit_xor_asm:
    mov rax, rdi
    xor rax, rsi
    ret

_bit_shl_asm:
    mov rax, rdi
    mov rcx, rsi
    shl rax, cl
    ret

_comprimir_rle_asm:
    xor rax, rax
    xor r8, r8
.rle_loop:
    cmp r8, rsi
    jge .rle_end
    mov cl, [rdi + r8]
    mov r9, 1
.rle_count:
    mov r10, r8
    add r10, r9
    cmp r10, rsi
    jge .rle_write
    cmp r9, 255
    jge .rle_write
    cmp [rdi + r10], cl
    jne .rle_write
    inc r9
    jmp .rle_count
.rle_write:
    mov [rdx + rax], r9b
    mov [rdx + rax + 1], cl
    add rax, 2
    add r8, r9
    jmp .rle_loop
.rle_end:
    ret

_xorshift64_asm:
    mov rax, rdi
    mov rdx, rax
    shl rdx, 13
    xor rax, rdx
    mov rdx, rax
    shr rdx, 7
    xor rax, rdx
    mov rdx, rax
    shl rdx, 17
    xor rax, rdx
    ret

option casemap:none

EXTERN __imp_GetModuleHandleA:QWORD
EXTERN __imp_VirtualProtect:QWORD

PUBLIC DllMain

.code

apply_device PROC
    push rbx
    sub rsp, 20h
    lea r9, [rcx+10h]
    xor edx, edx
    mov rcx, [rcx+8]
    mov rbx, [r9]
    mov qword ptr [r9], 0
    lea r8d, [rdx+1]
    mov rax, [rcx]
    call qword ptr [rax+20h]
    test rbx, rbx
    jz done
    mov rax, [rbx]
    mov rcx, rbx
    call qword ptr [rax+10h]
done:
    add rsp, 20h
    pop rbx
    ret
apply_device ENDP

on_default_device_changed PROC
    push rbx
    sub rsp, 20h
    xor r8d, 1
    mov rbx, rcx
    or r8d, edx
    jne done
    mov rcx, [rcx+8]
    call apply_device
    mov rax, [rbx]
    mov rcx, [rbx+8]
    sub rax, 12BBE8h
    call rax
done:
    xor eax, eax
    add rsp, 20h
    pop rbx
    ret
on_default_device_changed ENDP

redirected_prepare PROC
    push rbx
    sub rsp, 20h
    mov rbx, rcx
    xor ecx, ecx
    xchg rcx, [rbx+20h]
    test rcx, rcx
    jz no_client
    mov rax, [rcx]
    call qword ptr [rax+10h]
no_client:
    mov rcx, rbx
    call apply_device
    cmp qword ptr [rbx+78h], 0
    jne prepare
    mov rax, [rbx]
    mov ecx, 20h
    sub rax, 114F64h
    call rax
    mov rcx, [rbx]
    mov rdx, rax
    add rcx, 68h
    mov [rax], rcx
    mov [rax+8], rbx
    mov dword ptr [rax+10h], 1
    mov qword ptr [rax+18h], 0
    mov [rbx+78h], rax
    mov rcx, [rbx+8]
    mov r8, [rcx]
    call qword ptr [r8+30h]
prepare:
    mov rax, [rbx]
    mov rcx, rbx
    sub rax, 12CCE0h
    add rsp, 20h
    pop rbx
    jmp rax
redirected_prepare ENDP

DllMain PROC
    push rbx
    sub rsp, 20h
    cmp edx, 1
    jne done
    lea rcx, CoreAudioToolbox
    call qword ptr [__imp_GetModuleHandleA]
    mov rbx, rax
    lea r9, [rsp+38h]
    mov edx, 12D000h
    mov r8d, 40h
    lea rcx, [rax+5F3000h]
    call qword ptr [__imp_VirtualProtect]
    mov eax, 9090h
    mov word ptr [rbx+5F5160h], 0B848h
    mov word ptr [rbx+5F3B04h], ax
    mov word ptr [rbx+5F3B39h], ax
    mov word ptr [rbx+5F3F7Eh], ax
    lea rax, on_default_device_changed
    mov [rbx+71FA98h], rax
    lea rax, redirected_prepare
    mov [rbx+5F5162h], rax
    mov rax, 0B3894800000AF6E8h
    mov [rbx+5F4665h], rax
    mov word ptr [rbx+5F516Ah], 0E0FFh
done:
    mov eax, 1
    add rsp, 20h
    pop rbx
    ret
DllMain ENDP

CoreAudioToolbox db "CoreAudioToolbox", 0

END
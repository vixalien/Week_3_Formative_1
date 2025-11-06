section .data
    welcome_msg db "ATM System", 0xA, 0
    welcome_len equ $ - welcome_msg

    menu_msg db 0xA, "1. Check Balance", 0xA
             db "2. Deposit", 0xA
             db "3. Withdraw", 0xA
             db "4. Exit", 0xA
             db "Enter choice: ", 0
    menu_len equ $ - menu_msg

    balance_msg db "Current Balance: ", 0
    balance_len equ $ - balance_msg

    deposit_msg db "Enter deposit amount: ", 0
    deposit_len equ $ - deposit_msg

    withdraw_msg db "Enter withdrawal amount: ", 0
    withdraw_len equ $ - withdraw_msg

    success_msg db "Transaction successful!", 0xA, 0
    success_len equ $ - success_msg

    insufficient_msg db "Insufficient funds!", 0xA, 0
    insufficient_len equ $ - insufficient_msg

    invalid_msg db "Invalid choice!", 0xA, 0
    invalid_len equ $ - invalid_msg

    goodbye_msg db "Thank you for using ATM. Goodbye!", 0xA, 0
    goodbye_len equ $ - goodbye_msg

    newline db 0xA, 0
    units_msg db " units", 0xA, 0
    units_len equ $ - units_msg

    balance dd 1000

section .bss
    choice resb 2
    input_buffer resb 10
    display_buffer resb 20

section .text
    global _start

_start:
    call print_welcome

main_loop:
    call print_menu
    call read_choice

    mov al, [choice]
    sub al, '0'

    cmp al, 1
    je option_check_balance

    cmp al, 2
    je option_deposit

    cmp al, 3
    je option_withdraw

    cmp al, 4
    je option_exit

    call print_invalid
    jmp main_loop

option_check_balance:
    call check_balance
    jmp main_loop

option_deposit:
    call deposit
    jmp main_loop

option_withdraw:
    call withdraw
    jmp main_loop

option_exit:
    call print_goodbye
    mov eax, 1
    xor ebx, ebx
    int 0x80

print_welcome:
    mov eax, 4
    mov ebx, 1
    mov ecx, welcome_msg
    mov edx, welcome_len
    int 0x80
    ret

print_menu:
    mov eax, 4
    mov ebx, 1
    mov ecx, menu_msg
    mov edx, menu_len
    int 0x80
    ret

read_choice:
    mov eax, 3
    mov ebx, 0
    mov ecx, choice
    mov edx, 2
    int 0x80
    ret

check_balance:
    mov eax, 4
    mov ebx, 1
    mov ecx, balance_msg
    mov edx, balance_len
    int 0x80

    mov eax, [balance]
    call print_number

    mov eax, 4
    mov ebx, 1
    mov ecx, units_msg
    mov edx, units_len
    int 0x80
    ret

deposit:
    mov eax, 4
    mov ebx, 1
    mov ecx, deposit_msg
    mov edx, deposit_len
    int 0x80

    call read_amount
    mov ebx, eax

    add [balance], ebx

    call print_success
    ret

withdraw:
    mov eax, 4
    mov ebx, 1
    mov ecx, withdraw_msg
    mov edx, withdraw_len
    int 0x80

    call read_amount
    mov ebx, eax

    mov eax, [balance]
    cmp eax, ebx
    jl insufficient_funds

    sub [balance], ebx
    call print_success
    ret

insufficient_funds:
    mov eax, 4
    mov ebx, 1
    mov ecx, insufficient_msg
    mov edx, insufficient_len
    int 0x80
    ret

read_amount:
    mov eax, 3
    mov ebx, 0
    mov ecx, input_buffer
    mov edx, 10
    int 0x80

    xor eax, eax
    xor ecx, ecx
    mov esi, input_buffer

convert_loop:
    movzx ebx, byte [esi + ecx]
    cmp bl, 0xA
    je convert_done
    cmp bl, 0
    je convert_done

    sub bl, '0'
    imul eax, 10
    add eax, ebx
    inc ecx
    jmp convert_loop

convert_done:
    ret

print_number:
    mov ecx, display_buffer
    add ecx, 19
    mov byte [ecx], 0
    dec ecx

    mov ebx, 10

convert_to_string:
    xor edx, edx
    div ebx
    add dl, '0'
    mov [ecx], dl
    dec ecx
    test eax, eax
    jnz convert_to_string

    inc ecx

    mov eax, 4
    mov ebx, 1

    mov edx, display_buffer
    add edx, 20
    sub edx, ecx

    mov eax, 4
    mov ebx, 1
    int 0x80
    ret

print_success:
    mov eax, 4
    mov ebx, 1
    mov ecx, success_msg
    mov edx, success_len
    int 0x80
    ret

print_invalid:
    mov eax, 4
    mov ebx, 1
    mov ecx, invalid_msg
    mov edx, invalid_len
    int 0x80
    ret

print_goodbye:
    mov eax, 4
    mov ebx, 1
    mov ecx, goodbye_msg
    mov edx, goodbye_len
    int 0x80
    ret

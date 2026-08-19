.data
# Define a mensagem terminada em nulo (null-terminated)
hello:  .asciiz "Hello, World!\n"

.text
.globl main

main:
    # Carrega o código da syscall para imprimir string (4) em $v0
    li $v0, 4

    # Carrega o endereço da string em $a0
    la $a0, hello

    # Chama o sistema operacional/simulador para executar a impressão
    syscall

    # Carrega o código da syscall para sair do programa (10) em $v0
    li $v0, 10

    # Finaliza a execução
    syscall

 .word 256 5    # Mem[256] (0x100) = 5  => factorial(5) = 120

  # main - load n and call factorial
    add $sp, $zero, $imm, 2048      # initialize stack pointer to address 2048
    lw  $a0, $zero, $imm, 256       # load n from memory address 256 (0x100)
    jal $ra, $imm, $zero, fact         # call factorial, result will be in $v0
    sw  $v0, $zero, $imm, 257       # store the result at address 257 (0x101)
    halt $zero, $zero, $zero, 0       # halt the program


# factorial function (recursive)
fact:
    add $sp, $sp, $imm, -2          # allocate space for 3 items on the stack
    sw  $ra, $sp, $imm, 1           # save return address ($ra)
    sw  $a0, $sp, $imm, 0           # save argument n ($a0)

    # base case: if (n == 0) return 1
    beq $imm, $a0, $zero, base_case    # if n == 0, jump to base_case

    # recursive case: factorial(n - 1)
    add $a0, $a0, $imm, -1          # a0 = n - 1
    jal $ra, $imm, $zero, fact      # call factorial(n - 1), result in $v0
    lw  $a0, $sp, $imm, 0           # restore original a0 (n)

    # multiply: v0 = n * factorial(n - 1)
    mul $v0, $a0, $v0, 0                         # v0 = a0 * v0
    beq $imm, $zero, $zero, end_fact        # jump to end_fact

# base case return: factorial(0) = 1
base_case:
    add $v0, $zero, $imm, 1         # v0 = 1

# restore registers and return
end_fact:
    lw  $a0, $sp, $imm, 0           # restore a0
    lw  $ra, $sp, $imm, 1           # restore ra
    add $sp, $sp, $imm, 2           # release stack space
    beq $ra, $zero, $zero, 0        # return from function
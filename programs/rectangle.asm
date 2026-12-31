
    .word 0x100 0x200    # A: top-left corner (address 0x200)
    .word 0x101 0x400    # B: bottom-left corner (address 0x400)
    .word 0x102 0x420    # C: bottom-right corner (address 0x600)
    .word 0x103 0x220    # D: top-right corner (address 0x800)

# Load rectangle corners
    lw $s0, $imm, $zero, 0x100      # $s0 = A
    lw $s1, $imm, $zero, 0x101      # $s1 = B
    lw $s2, $imm, $zero, 0x103      # $s2 = D

    # Set white color
    add $a3, $zero, $imm, 255        # $a3 = white

    # Load monitor registers
    add $a0, $zero, $imm, 20         # $a0 = pixel address reg
    add $a1, $zero, $imm, 21         # $a1 = pixel color reg
    add $a2, $zero, $imm, 22         # $a2 = command reg

    # Initialize row = 0
    add $t0, $zero, $zero, 0         # $t0 = row

row_loop:
    # Calculate height: B - A
    sub $t2, $s1, $s0, 0             # $t2 = height*256
    srl $t2, $t2, $imm, 8            # $t4 = height in rows (since 1 row = 256 pixels)
    bgt $imm, $t0, $t2, done         # if row >= height -> done

    # Initialize col = 0
    add $t1, $zero, $zero, 0         # $t1 = col

col_loop:
    # Calculate width: D - A
    sub $t2, $s2, $s0, 0             # $t2 = width
    bge $imm, $t1, $t2, next_row     # if col >= width -> next row

    # Calculate pixel address: A + row * 256 + col
    sll $t2, $t0, $imm, 8            # t2 = row * 256
    add $t2, $t2, $t1, 0             # t2 += col
    add $t2, $t2, $s0, 0             # t2 += A

    # Draw pixel
    out $t2, $a0, $zero, 0           # send pixel address
    out $a3, $zero, $a1, 0           # send color (white)
    add $t2, $zero, $imm, 1          # t2 = draw command
    out $t2, $a2, $imm, 0            # send draw command

    # col++
    add $t1, $t1, $imm, 1
    beq $imm, $zero, $zero, col_loop

next_row:
    # row++
    add $t0, $t0, $imm, 1
    beq $imm, $zero, $zero, row_loop

done:
    halt $zero, $zero, $zero, 0
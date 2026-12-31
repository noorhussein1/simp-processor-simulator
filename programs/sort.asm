.word 0x100 5
.word 0x101 9
.word 0x102 3
.word 0x103 2
.word 0x104 7
.word 0x105 1
.word 0x106 8
.word 0x107 4
.word 0x108 6
.word 0x109 0
.word 0x10A 11
.word 0x10B 13
.word 0x10C 12
.word 0x10D 10
.word 0x10E 14
.word 0x10F 15

    add $s0, $zero, $imm, 0x100    # base address of the array
    add $s1, $zero, $zero, 0       # i = 0 (outer loop)

OuterLoop:
    add $s2, $zero, $zero, 0       # j = 0 (inner loop)

InnerLoop:
    lw  $t0, $s0, $s2, 0           # t0 = arr[j]
    add $t1, $s2, $imm, 1          # t1 = j + 1
    lw  $t2, $s0, $t1, 0           # t2 = arr[j+1]

    ble $imm, $t0, $t2, SkipSwap   # if arr[j] <= arr[j+1], skip swap

    sw  $t2, $s0, $s2, 0           # arr[j] = t2
    sw  $t0, $s0, $t1, 0           # arr[j+1] = t0

SkipSwap:
    add $s2, $s2, $imm, 1          # j++

    add $t0, $zero, $imm, 15       # t0 = 15
    sub $t1, $t0, $s1, 0              # t1 = 15 - i
    blt $imm, $s2, $t1, InnerLoop  # while j < 15 - i

    add $s1, $s1, $imm, 1          # i++
    blt $imm, $s1, $t0, OuterLoop  # while i < 15
    halt $zero, $zero, $zero, 0    # stop

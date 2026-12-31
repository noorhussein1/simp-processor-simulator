.word 0x100 0     # buffer address in memory
.word 0x200 0     # sum buffer address

# Initialize buffer and sum pointers
add $s0, $zero, $imm, 0x100    # $s0 = buffer address
add $s1, $zero, $imm, 0x200    # $s1 = sum buffer address
add $s2, $zero, $zero, 0       # $s2 = sector number (starts at 0)

# Zero the sum buffer
add $t0, $zero, $imm, 128      # loop counter
add $t1, $zero, $zero, 0       # index

InitSum:
sw $zero, $s1, $t1, 0          # sum[i] = 0
add $t1, $t1, $imm, 1
blt $imm, $t1, $t0, InitSum

# Loop over sectors 0 to 3
ReadLoop:
# Wait for disk ready
WaitDiskR:
in $v0, $zero, $imm, 17        # read diskstatus
bne $imm, $v0, $zero, WaitDiskR

out $s2, $zero, $imm, 15       # disksector = $s2
out $s0, $zero, $imm, 16       # diskbuffer = buffer
add $t2, $zero, $imm, 1
out $t2, $zero, $imm, 14       # diskcmd = 1 (read)

# Wait for read to complete
WaitDiskR2:
in $v0, $zero, $imm, 17
bne $imm, $v0, $zero, WaitDiskR2

# Sum buffer[i] += buffer[i]
add $t1, $zero, $zero, 0       # index = 0
add $t0, $zero, $imm, 128      # loop bound

SumLoop:
lw $t2, $s0, $t1, 0            # t2 = buffer[i]
lw $v0, $s1, $t1, 0            # v0 = sum[i]
add $v0, $v0, $t2, 0           # v0 += t2
sw $v0, $s1, $t1, 0            # sum[i] = v0
add $t1, $t1, $imm, 1
blt $imm, $t1, $t0, SumLoop

# Increment sector number
add $s2, $s2, $imm, 1
add $t0, $zero, $imm, 4
blt $imm, $s2, $t0, ReadLoop   # repeat for sectors 0 to 3

# Write to sector 4
WaitDiskW:
in $v0, $zero, $imm, 17
bne $imm, $v0, $zero, WaitDiskW

add $s2, $zero, $imm, 4        # s2 = sector 4
out $s2, $zero, $imm, 15       # disksector = 4
out $s1, $zero, $imm, 16       # diskbuffer = sum buffer
add $t2, $zero, $imm, 2
out $t2, $zero, $imm, 14       # diskcmd = 2 (write)

# Wait for write to complete
WaitDiskW2:
in $v0, $zero, $imm, 17
bne $imm, $v0, $zero, WaitDiskW2

halt $zero, $zero, $zero, 0
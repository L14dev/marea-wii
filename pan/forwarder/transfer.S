/* Position-independent final copy of the bundled Marea DOL.
 * r3 points to the SHA-256 checked file in MEM2. No stack access in MEM1. */
.section .rodata
.balign 32
.global transfer_start, transfer_end
transfer_start:
    li 4,0
1:  add 5,3,4
    lwz 6,144(5)
    cmpwi 6,0
    beq 3f
    lwz 7,0(5)
    add 7,3,7
    lwz 8,72(5)
    mtctr 6
2:  lbz 9,0(7)
    stb 9,0(8)
    addi 7,7,1
    addi 8,8,1
    bdnz 2b
    lwz 8,72(5)
    bl 6f
3:  addi 4,4,4
    cmpwi 4,72
    blt 1b
    lwz 6,220(3)
    cmpwi 6,0
    beq 5f
    lwz 8,216(3)
    li 9,0
    mtctr 6
4:  stb 9,0(8)
    addi 8,8,1
    bdnz 4b
    lwz 8,216(3)
    bl 6f
5:  lwz 9,224(3)
    mtctr 9
    li 3,0
    li 4,0
    isync
    bctr
6:  add 7,8,6
    clrrwi 8,8,5
7:  dcbf 0,8
    sync
    icbi 0,8
    addi 8,8,32
    cmplw 8,7
    blt 7b
    sync
    isync
    blr
transfer_end:

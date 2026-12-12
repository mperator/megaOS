.section .text
.align 2
.global taskStack_initialize
.type taskStack_initialize, @function
taskStack_initialize:

/* When you call that external assembler code the return address
 * will be pushed on the stack.
 * We assume that the stackpointer has been set to the task stack
 * directly before calling this code.
 */

//Store return address.
POP R6  // R21
POP R7  // R22
POP R8  // R23
CLR R20

//Push_exit_handler_to_stack
PUSH R22  // R18
PUSH R23  // R19
PUSH R20

//Push_handler_to_stack
PUSH R24
PUSH R25
PUSH R20

//Clear R19 and R20 to push registers.
clr R19
clr R20

//Push empty registers to stack(0-31 + SREG)
loop: inc r19  //Increment
PUSH R20       //Push empty value to stack
cpi r19, 0x21  //Compare r19 to 33
brne loop      //Branch if not equal

//Restore return address.
PUSH R8  // R23
PUSH R7  // R22
PUSH R6  // R21

// Pop restored return address and jump to it
ret

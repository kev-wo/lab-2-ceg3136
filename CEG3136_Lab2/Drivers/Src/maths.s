// Math routines for Calculator app
.syntax unified
.cpu cortex-m33
.thumb
.section .text
// uint32_t Increment(uint32_t num);
.global Increment
.type Increment, %function
Increment:
	add r0, r0, #1
	bx lr
// uint32_t Decrement(uint32_t num);
.global Decrement
.type Decrement, %function
Decrement:
	sub r0, r0, #1
	bx lr

// uint32_t Arithmetic(uint32_t sel, uint32_t a, uint32_t b);
// sel selects the operation: 0=add, 1=subtract, 2=multiply, 3=divide
.global Arithmetic
.type Arithmetic, %function
Arithmetic:
	CMP R0, #0
	BEQ arith_add
	CMP R0, #1
	BEQ arith_sub
	CMP R0, #2
	BEQ arith_mul
	CMP R2, #0
	BEQ arith_divzero
	UDIV R0, R1, R2
	BX lr
arith_divzero:
	MOV R0, #0
	BX lr
arith_add:
	ADD R0, R1, R2
	BX lr
arith_sub:
	SUB R0, R1, R2
	BX lr
arith_mul:
	MUL R0, R1, R2
	BX lr
.size Arithmetic, .-Arithmetic

// uint32_t Gcd(uint32_t a, uint32_t b); -- Euclid's algorithm, iterative
.global Gcd
.type Gcd, %function
Gcd:
	CMP R1, #0
	BEQ gcd_done
	UDIV R2, R0, R1    
	MUL R2, R2, R1      
	SUB R2, R0, R2      
	MOV R0, R1          
	MOV R1, R2          
	B Gcd
gcd_done:
	BX lr
.size Gcd, .-Gcd

// uint32_t Factorial(uint32_t n); -- iterative -- from slides - TUTORIAL 4: SLIDE 12
.global Factorial
.type Factorial, %function
Factorial:
	MOV R1, #1
	CMP R0, #2
	BLT fact_end        
fact_loop:
	MUL R1, R0, R1
	SUBS R0, R0, #1
	BNE fact_loop       
fact_end:
	MOV R0, R1
	BX lr
.size Factorial, .-Factorial

// uint32_t Fibonacci(uint32_t n); -- recursive, fib(0)=0, fib(1)=1 -- from group 224
.global Fibonacci
.type Fibonacci, %function

Fibonacci:
	CMP	r0, #1
	BLS fibonacci_base

	PUSH {r4, r5, r6, lr}
	MOV r4, r0
	SUB r0, r4, #1
	BL Fibonacci
	MOV r5, r0
	SUB r0, r4, #2
	BL Fibonacci
	ADD r0, r0, r5
	POP {r4, r5, r6, lr}
fibonacci_base:
	BX lr
.size Fibonacci, .-Fibonacci

// void Sort(uint32_t *arr, uint32_t count); -- ascending bubble sort, in place -- AI generated
.global Sort
.type Sort, %function
Sort:
	push {r4, r5, r6, r7}
	mov r4, #0              // r4 = i
.Lsort_outer:
	add r2, r4, #1
	cmp r2, r1               // continue while i + 1 < count
	bge .Lsort_done
	mov r5, #0                // r5 = j
.Lsort_inner:
	add r2, r5, r4
	add r2, r2, #1
	cmp r2, r1               // continue while j + i + 1 < count
	bge .Lsort_inner_done
	lsl r6, r5, #2            // r6 = j * 4
	add r6, r0, r6             // r6 = &arr[j]
	ldr r2, [r6]
	ldr r3, [r6, #4]
	cmp r2, r3
	ble .Lsort_noswap
	str r3, [r6]
	str r2, [r6, #4]
.Lsort_noswap:
	add r5, r5, #1
	b .Lsort_inner
.Lsort_inner_done:
	add r4, r4, #1
	b .Lsort_outer
.Lsort_done:
	pop {r4, r5, r6, r7}
	bx lr

// uint32_t Average(uint32_t *arr, uint32_t count);
.global Average
.type Average, %function
Average:
	PUSH {r4}
	MOV R2, #0         
	MOV R3, #0          
avg_loop:
	CMP R3, R1
	BGE avg_sum_done
	LSL R4, R3, #2
	LDR R4, [R0, R4]    
	ADD R2, R2, R4
	ADD R3, R3, #1
	B avg_loop
avg_sum_done:
	CMP R1, #0
	BEQ avg_zero
	MOV R4, #10
	MUL R2, R2, R4      
	UDIV R0, R2, R1     
	POP {r4}
	BX lr
avg_zero:
	MOV R0, #0
	POP {r4}
	BX lr
.size Average, .-Average
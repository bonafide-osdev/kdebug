extern start_of_bss
extern end_of_bss
extern entry

segment .text

dd 'BFOS'
dd 'KDBG'
dd 0 - 'BFOS' - 'KDBG'
dd start_of_bss
dd end_of_bss
dd start_point

start_point:
	mov [return_point], ebx
	mov [interrupt_context], ecx
	mov [printed_message], edx
	mov [mb_info], esi
	mov eax, cr3
	mov [kernel_cr3], eax
	mov [kernel_esp], esp

	; Reset the BSS
	mov edi, start_of_bss
	mov ecx, end_of_bss
	sub ecx, edi

	mov eax, 0
	shr ecx, 2
	cld
	rep stosd

	mov esp, tos
	and esp, 0xfffffff0

	call init_idt_asm

	; Enable the FPU
	clts
	finit
	wait

	push dword [printed_message]
	call entry
	jmp $

segment .bss
global interrupt_context
global mb_info
global kernel_cr3
global kernel_esp
return_point resd 1
interrupt_context resd 1
printed_message resd 1
mb_info resd 1
kernel_cr3 resd 1
kernel_esp resd 1

; 4KB stack for us
resd 1023
tos resd 1

segment .text

handler_start:
	cli
	mov dx, 0xe9
	mov al, '!'
	out dx,al
	out dx,al
	out dx,al

	mov byte [ss:0xB8000], 'E'
	mov byte [ss:0xB8001], 0x47
	mov byte [ss:0xB8002], 'R'
	mov byte [ss:0xB8003], 0x47
	mov byte [ss:0xB8004], 'R'
	mov byte [ss:0xB8005], 0x47

	hlt

; IDT loading code copied from handlers.s
init_idt_asm:
	; Fill in the IDT
	mov ecx, 0
	mov eax, handler_start
.loop:
	; Fill in the low 16 bits
	mov [idt_table + ecx * 8 + 0], ax
	ror eax, 16
	
	; Fill in the high 16 bits
	mov [idt_table + ecx * 8 + 6], ax
	ror eax, 16

	; After 256 entries this'll wrap around to 0
	inc cl
	jnz .loop

	lidt [idtr]
	ret

idtr:
	dw 0x7FF
	dd idt_table

align 16
; This is the interrupt handler table
idt_table:
%assign i 0
%rep 256
	dw 0
	; Start off as kernel-mode only, with the present bit unset
	dw 0x0008
	dw 0xEE00
	dw 0
%assign i i+1
%endrep

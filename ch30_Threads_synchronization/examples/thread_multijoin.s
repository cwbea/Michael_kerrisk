	.file	"thread_multijoin.c"
	.text
	.local	threadDied
	.comm	threadDied,48,32
	.local	threadMutex
	.comm	threadMutex,40,32
	.local	totThreads
	.comm	totThreads,4,4
	.local	numLive
	.comm	numLive,4,4
	.local	numUnjoined
	.comm	numUnjoined,4,4
	.local	thread
	.comm	thread,8,8
	.section	.rodata
.LC0:
	.string	"Thread %d terminating\n"
.LC1:
	.string	"pthread_mutex_lock"
.LC2:
	.string	"pthread_mutex_unlock"
.LC3:
	.string	"pthread_cond_signal"
	.text
	.type	threadFunc, @function
threadFunc:
.LFB6:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movq	%rdi, -24(%rbp)
	movq	-24(%rbp), %rax
	movl	(%rax), %eax
	movl	%eax, -4(%rbp)
	movq	thread(%rip), %rax
	movl	-4(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movl	12(%rax), %eax
	movl	%eax, %edi
	call	sleep@PLT
	movl	-4(%rbp), %eax
	movl	%eax, %esi
	leaq	.LC0(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
	leaq	threadMutex(%rip), %rax
	movq	%rax, %rdi
	call	pthread_mutex_lock@PLT
	movl	%eax, -8(%rbp)
	cmpl	$0, -8(%rbp)
	je	.L2
	leaq	.LC1(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L2:
	movl	numUnjoined(%rip), %eax
	addl	$1, %eax
	movl	%eax, numUnjoined(%rip)
	movq	thread(%rip), %rax
	movl	-4(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movl	$1, 8(%rax)
	leaq	threadMutex(%rip), %rax
	movq	%rax, %rdi
	call	pthread_mutex_unlock@PLT
	movl	%eax, -8(%rbp)
	cmpl	$0, -8(%rbp)
	je	.L3
	leaq	.LC2(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L3:
	leaq	threadDied(%rip), %rax
	movq	%rax, %rdi
	call	pthread_cond_signal@PLT
	movl	%eax, -8(%rbp)
	cmpl	$0, -8(%rbp)
	je	.L4
	leaq	.LC3(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L4:
	movq	-24(%rbp), %rax
	movq	%rax, %rdi
	call	free@PLT
	movl	$0, %eax
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE6:
	.size	threadFunc, .-threadFunc
	.section	.rodata
.LC4:
	.string	"Invalid number: %s\n"
	.text
	.globl	getInt
	.type	getInt, @function
getInt:
.LFB7:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	subq	$32, %rsp
	movq	%rdi, -24(%rbp)
	leaq	-16(%rbp), %rcx
	movq	-24(%rbp), %rax
	movl	$10, %edx
	movq	%rcx, %rsi
	movq	%rax, %rdi
	call	strtol@PLT
	movq	%rax, -8(%rbp)
	movq	-16(%rbp), %rax
	movzbl	(%rax), %eax
	testb	%al, %al
	jne	.L7
	cmpq	$0, -8(%rbp)
	jns	.L8
.L7:
	movq	stderr(%rip), %rax
	movq	-24(%rbp), %rdx
	leaq	.LC4(%rip), %rcx
	movq	%rcx, %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L8:
	movq	-8(%rbp), %rax
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE7:
	.size	getInt, .-getInt
	.section	.rodata
.LC5:
	.string	"--help"
.LC6:
	.string	"Usage: %s nsecs...\n"
.LC7:
	.string	"calloc"
.LC8:
	.string	"pthread_create: %s\n"
.LC9:
	.string	"pthread_cond_wait"
.LC10:
	.string	"pthread_join"
	.align 8
.LC11:
	.string	"Reaped thread %d (numLive=%d)\n"
	.text
	.globl	main
	.type	main, @function
main:
.LFB8:
	.cfi_startproc
	pushq	%rbp
	.cfi_def_cfa_offset 16
	.cfi_offset 6, -16
	movq	%rsp, %rbp
	.cfi_def_cfa_register 6
	pushq	%rbx
	subq	$40, %rsp
	.cfi_offset 3, -24
	movl	%edi, -36(%rbp)
	movq	%rsi, -48(%rbp)
	cmpl	$1, -36(%rbp)
	jle	.L11
	movq	-48(%rbp), %rax
	addq	$8, %rax
	movq	(%rax), %rax
	leaq	.LC5(%rip), %rdx
	movq	%rdx, %rsi
	movq	%rax, %rdi
	call	strcmp@PLT
	testl	%eax, %eax
	jne	.L12
.L11:
	movq	-48(%rbp), %rax
	movq	(%rax), %rdx
	movq	stderr(%rip), %rax
	leaq	.LC6(%rip), %rcx
	movq	%rcx, %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L12:
	movl	-36(%rbp), %eax
	subl	$1, %eax
	cltq
	movl	$16, %esi
	movq	%rax, %rdi
	call	calloc@PLT
	movq	%rax, thread(%rip)
	movq	thread(%rip), %rax
	testq	%rax, %rax
	jne	.L13
	leaq	.LC7(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L13:
	movl	$0, -20(%rbp)
	jmp	.L14
.L16:
	movl	-20(%rbp), %eax
	cltq
	addq	$1, %rax
	leaq	0(,%rax,8), %rdx
	movq	-48(%rbp), %rax
	addq	%rdx, %rax
	movq	(%rax), %rax
	movq	thread(%rip), %rdx
	movl	-20(%rbp), %ecx
	movslq	%ecx, %rcx
	salq	$4, %rcx
	leaq	(%rdx,%rcx), %rbx
	movq	%rax, %rdi
	call	getInt
	movl	%eax, 12(%rbx)
	movq	thread(%rip), %rax
	movl	-20(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movl	$0, 8(%rax)
	movl	$4, %edi
	call	malloc@PLT
	movq	%rax, -32(%rbp)
	movq	-32(%rbp), %rax
	movl	-20(%rbp), %edx
	movl	%edx, (%rax)
	movq	thread(%rip), %rax
	movl	-20(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movq	%rax, %rdi
	movq	-32(%rbp), %rax
	movq	%rax, %rcx
	leaq	threadFunc(%rip), %rax
	movq	%rax, %rdx
	movl	$0, %esi
	call	pthread_create@PLT
	movl	%eax, -24(%rbp)
	cmpl	$0, -24(%rbp)
	je	.L15
	movl	-24(%rbp), %eax
	movl	%eax, %edi
	call	strerror@PLT
	movq	%rax, %rdx
	movq	stderr(%rip), %rax
	leaq	.LC8(%rip), %rcx
	movq	%rcx, %rsi
	movq	%rax, %rdi
	movl	$0, %eax
	call	fprintf@PLT
	movl	$1, %edi
	call	exit@PLT
.L15:
	addl	$1, -20(%rbp)
.L14:
	movl	-36(%rbp), %eax
	subl	$1, %eax
	cmpl	%eax, -20(%rbp)
	jl	.L16
	movl	-36(%rbp), %eax
	subl	$1, %eax
	movl	%eax, totThreads(%rip)
	movl	totThreads(%rip), %eax
	movl	%eax, numLive(%rip)
	jmp	.L17
.L25:
	leaq	threadMutex(%rip), %rax
	movq	%rax, %rdi
	call	pthread_mutex_lock@PLT
	movl	%eax, -24(%rbp)
	cmpl	$0, -24(%rbp)
	je	.L19
	leaq	.LC1(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L20:
	leaq	threadMutex(%rip), %rax
	movq	%rax, %rsi
	leaq	threadDied(%rip), %rax
	movq	%rax, %rdi
	call	pthread_cond_wait@PLT
	movl	%eax, -24(%rbp)
	cmpl	$0, -24(%rbp)
	je	.L19
	leaq	.LC9(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L19:
	movl	numUnjoined(%rip), %eax
	testl	%eax, %eax
	je	.L20
	movl	$0, -20(%rbp)
	jmp	.L21
.L24:
	movq	thread(%rip), %rax
	movl	-20(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movl	8(%rax), %eax
	cmpl	$1, %eax
	jne	.L22
	movq	thread(%rip), %rax
	movl	-20(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movq	(%rax), %rax
	movl	$0, %esi
	movq	%rax, %rdi
	call	pthread_join@PLT
	movl	%eax, -24(%rbp)
	cmpl	$0, -24(%rbp)
	je	.L23
	leaq	.LC10(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L23:
	movq	thread(%rip), %rax
	movl	-20(%rbp), %edx
	movslq	%edx, %rdx
	salq	$4, %rdx
	addq	%rdx, %rax
	movl	$2, 8(%rax)
	movl	numLive(%rip), %eax
	subl	$1, %eax
	movl	%eax, numLive(%rip)
	movl	numUnjoined(%rip), %eax
	subl	$1, %eax
	movl	%eax, numUnjoined(%rip)
	movl	numLive(%rip), %edx
	movl	-20(%rbp), %eax
	movl	%eax, %esi
	leaq	.LC11(%rip), %rax
	movq	%rax, %rdi
	movl	$0, %eax
	call	printf@PLT
.L22:
	addl	$1, -20(%rbp)
.L21:
	movl	totThreads(%rip), %eax
	cmpl	%eax, -20(%rbp)
	jl	.L24
	leaq	threadMutex(%rip), %rax
	movq	%rax, %rdi
	call	pthread_mutex_unlock@PLT
	movl	%eax, -24(%rbp)
	cmpl	$0, -24(%rbp)
	je	.L17
	leaq	.LC2(%rip), %rax
	movq	%rax, %rdi
	call	perror@PLT
	movl	$1, %edi
	call	exit@PLT
.L17:
	movl	numLive(%rip), %eax
	testl	%eax, %eax
	jg	.L25
	movl	$0, %eax
	movq	-8(%rbp), %rbx
	leave
	.cfi_def_cfa 7, 8
	ret
	.cfi_endproc
.LFE8:
	.size	main, .-main
	.ident	"GCC: (Debian 14.3.0-5) 14.3.0"
	.section	.note.GNU-stack,"",@progbits

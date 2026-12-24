	.INCLUDE "asm/macro.inc"
	.include "asm/gba.inc"
	.SYNTAX UNIFIED

	thumb_func_start ArcTan2
ArcTan2:
	svc #SVC_ARCTAN2
	bx lr

	thumb_func_start CpuFastSet
CpuFastSet:
	svc #SVC_CPUFASTSET
	bx lr

	thumb_func_start CpuSet
CpuSet:
	svc #SVC_CPUSET
	bx lr

	thumb_func_start IntrWait
IntrWait:
	movs r2, #0
	svc #SVC_INTRWAIT
	bx lr
	.align 2, 0

	thumb_func_start SoftReset
SoftReset:
	ldr r3, .LSoftResetImeAddress
	movs r2, #0
	strb r2, [r3]
	ldr r1, .LSoftResetStackTop
	mov sp, r1
	svc #SVC_REGISTERRAMRESET
	svc #SVC_SOFTRESET
	movs r0, r0
	.align 2, 0
.LSoftResetImeAddress: .word REG_IME
.LSoftResetStackTop: .word IWRAM_END - 0x100

	thumb_func_start Sqrt
Sqrt:
	svc #SVC_SQRT
	bx lr

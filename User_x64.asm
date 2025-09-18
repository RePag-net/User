;******************************************************************************
;MIT License

;Copyright(c) 2025 René Pagel

;Filename: User_x64.asm
;For more information see https://github.com/RePag-net/User

;Permission is hereby granted, free of charge, to any person obtaining a copy
;of this software and associated documentation files(the "Software"), to deal
;in the Software without restriction, including without limitation the rights
;to use, copy, modify, merge, publish, distribute, sublicense, and /or sell
;copies of the Software, and to permit persons to whom the Software is
;furnished to do so, subject to the following conditions :

;The above copyright notice and this permission notice shall be included in all
;copies or substantial portions of the Software.

;THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
;IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
;FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
;AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
;LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
;OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
;SOFTWARE.
;******************************************************************************
INCLUDE listing.inc

INCLUDE ..\..\Include\CompSys_x64.inc
INCLUDE ..\..\Include\ADT_x64.inc
INCLUDELIB OLDNAMES

CS_CPUID SEGMENT EXECUTE
;----------------------------------------------------------------------------
_stBefehlssatze = 8
_c13Prozessor = 12

_stBefehlssatze_x87 = 0
_stBefehlssatze_MMX = 1
_stBefehlssatze_SSE = 2
_stBefehlssatze_SSE_2 = 3
_stBefehlssatze_SSE_3 = 4
_stBefehlssatze_SSSE_3 = 5
_stBefehlssatze_SSE_41 = 6
_stBefehlssatze_SSE_42 = 7
_stBefehlssatze_FMA = 8
_stBefehlssatze_CLMUL = 9
_stBefehlssatze_AVX = 10
_stBefehlssatze_AVX2 = 11
_stBefehlssatze_SHA = 12
_stBefehlssatze_AES = 13
_stBefehlssatze_RDRAND = 14
_stBefehlssatze_RDSEED = 15
;_FastString = 11
?CPUID@@YQXPEAX0@Z PROC PUBLIC
	push rbx

  lea r8, [rcx]
  lea r9, [rdx]
	xor rax, rax
	cpuid
	mov qword ptr [r9], rcx

	mov rax, 01h
  cpuid
  bt rdx, 0
	setc byte ptr _stBefehlssatze_x87[r8]
  bt rdx, 23
	setc byte ptr _stBefehlssatze_MMX[r8]
	bt rdx, 25
	setc byte ptr _stBefehlssatze_SSE[r8]
	bt rdx, 26
	setc byte ptr _stBefehlssatze_SSE_2[r8]
	bt rcx, 0
	setc byte ptr _stBefehlssatze_SSE_3[r8]
	bt rcx, 9
	setc byte ptr _stBefehlssatze_SSSE_3[r8]
	bt rcx, 19
	setc byte ptr _stBefehlssatze_SSE_41[r8]
	bt rcx, 20
	setc byte ptr _stBefehlssatze_SSE_42[r8]
	bt rcx, 12
	setc byte ptr _stBefehlssatze_FMA[r8]
	bt rcx, 1
	setc byte ptr _stBefehlssatze_CLMUL[r8]
	bt rcx, 28
	setc byte ptr _stBefehlssatze_AVX[r8]
	bt rcx, 25
	setc byte ptr _stBefehlssatze_AES[r8]
	bt rcx, 30
	setc byte ptr _stBefehlssatze_RDRAND[r8]

	mov rax, 07h
	xor rcx, rcx
  cpuid
	bt rbx, 18
	setc byte ptr _stBefehlssatze_RDSEED[r8]
  bt rbx, 5
	setc byte ptr _stBefehlssatze_AVX2[r8]
  bt rbx, 29
	setc byte ptr _stBefehlssatze_SHA[r8]

;	mov rax, 7
;	mov rcx, 0
;	cpuid
;	bt rbx, 9
;	setc byte ptr _FastString[r8]
Ende:
	pop	rbx
	ret
?CPUID@@YQXPEAX0@Z ENDP
;----------------------------------------------------------------------------
CS_CPUID ENDS
END
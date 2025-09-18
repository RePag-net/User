;******************************************************************************
;MIT License

;Copyright(c) 2025 René Pagel

;Filename: User_x86.asm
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
.686P
.XMM
INCLUDE listing.inc
.MODEL FLAT
INCLUDELIB LIBCMTD
INCLUDELIB OLDNAMES

CS_CPUID SEGMENT PARA PRIVATE FLAT EXECUTE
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
?CPUID@@YQXPAX0@Z PROC PUBLIC
	push ebp
	mov	ebp, esp
	push ebx
	push esi
	push edi

  lea esi, dword ptr [ecx]
  lea edi, dword ptr [edx]
	xor eax, eax
	cpuid
	mov dword ptr [edi], ecx

	mov eax, 01h
  cpuid
  bt edx, 0
	setc byte ptr _stBefehlssatze_x87[esi]
  bt edx, 23
	setc byte ptr _stBefehlssatze_MMX[esi]
	bt edx, 25
	setc byte ptr _stBefehlssatze_SSE[esi]
	bt edx, 26
	setc byte ptr _stBefehlssatze_SSE_2[esi]
	bt ecx, 0
	setc byte ptr _stBefehlssatze_SSE_3[esi]
	bt ecx, 9
	setc byte ptr _stBefehlssatze_SSSE_3[esi]
	bt ecx, 19
	setc byte ptr _stBefehlssatze_SSE_41[esi]
	bt ecx, 20
	setc byte ptr _stBefehlssatze_SSE_42[esi]
	bt ecx, 12
	setc byte ptr _stBefehlssatze_FMA[esi]
	bt ecx, 1
	setc byte ptr _stBefehlssatze_CLMUL[esi]
	bt ecx, 28
	setc byte ptr _stBefehlssatze_AVX[esi]
	bt ecx, 25
	setc byte ptr _stBefehlssatze_AES[esi]
	bt ecx, 30
	setc byte ptr _stBefehlssatze_RDRAND[esi]

	mov eax, 07h
	xor ecx, ecx
  cpuid
	bt ebx, 18
	setc byte ptr _stBefehlssatze_RDSEED[esi]
  bt ebx, 5
	setc byte ptr _stBefehlssatze_AVX2[esi]
  bt ebx, 29
	setc byte ptr _stBefehlssatze_SHA[esi]

;	mov eax, 7
;	mov ecx, 0
;	cpuid
;	bt ebx, 9
;	setc byte ptr _FastString[esi]
Ende:
	pop edi
	pop esi
	pop	ebx
	pop	ebp
	ret	0
?CPUID@@YQXPAX0@Z ENDP
;----------------------------------------------------------------------------
CS_CPUID ENDS
END
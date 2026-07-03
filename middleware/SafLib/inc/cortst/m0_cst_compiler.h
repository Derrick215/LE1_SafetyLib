/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * YUNTU Confidential. This software is owned or controlled by YUNTU and may
 * only be used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or otherwise
 * using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms. If you do not agree to be
 * bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software. The production use license in
 * Section 2.3 is expressly granted for this software.
 */

#ifndef M0_CST_COMPILER_H
#define M0_CST_COMPILER_H

#if defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6100100)

#define CST_THUMB .thumb
#define CST_TYPE(name, ident) .type name, %ident
#define CST_WORD .word
#define CST_SHORT .hword
#define CST_EXPORT .global
#define CST_EXTERN .global
/* The ABI for the Arm Architecture suggests that code maintains
 * eight-byte stack alignment at its interfaces. A warning may occur:
 * Warning: L6306W: '~PRES8' section foo.o(.text) should not use the address
 * of 'REQ8' function foobar. So try to omit this warning. */
#define CST_PRES8 .eabi_attribute Tag_ABI_align_preserved, 1
#define label object
#define CST_ALIGN_POWER_OF_TWO(POWER) .balign (1 << POWER)
#define CST_LTORG .ltorg
#define CST_ALLOC_BYTES(N) .space N
/* has to be at the beginning of a line */
#define CST_SET(NAME,VALUE) .equ NAME, VALUE
/* has to be at the beginning of a line */
#define CST_DEFINE(NAME,VALUE) .equ NAME, VALUE
#define CST_SECTION_EXEC(SECTION_NAME) .section .SECTION_NAME,"ax"
#define CST_SECTION_DATA(SECTION_NAME) .section .SECTION_NAME,"aw"
#define CST_SECTION_CONST(SECTION_NAME) .section .SECTION_NAME,"a"
#define CST_SECTION_EXEC_W(SECTION_NAME) .section .SECTION_NAME,"awx"
#define CST_SECTION_DATA_UNINIT(SECTION_NAME) .section .SECTION_NAME,"aw"
#define CST_SECTION_EXEC_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_DATA_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_CONST_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_CONST(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_EXEC_W_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC_W(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_DATA_UNINIT_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA_UNINIT(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_BYTES_2   1
#define CST_BYTES_4   2
#define CST_BYTES_8   3
#define CST_BYTES_16  4
#define CST_BYTES_32  5
#define CST_BYTES_64  6
#define CST_BYTES_128 7
#define CST_BYTES_256 8
#define CST_ALIGN_BYTES_2 CST_ALIGN_POWER_OF_TWO(1)
#define CST_ALIGN_BYTES_4 CST_ALIGN_POWER_OF_TWO(2)
#define CST_ALIGN_BYTES_8 CST_ALIGN_POWER_OF_TWO(3)
#define CST_ALIGN_BYTES_16 CST_ALIGN_POWER_OF_TWO(4)
#define CST_ALIGN_BYTES_32 CST_ALIGN_POWER_OF_TWO(5)
#define CST_ALIGN_BYTES_64 CST_ALIGN_POWER_OF_TWO(6)
#define CST_ALIGN_BYTES_128 CST_ALIGN_POWER_OF_TWO(7)
#define CST_ALIGN_BYTES_256 CST_ALIGN_POWER_OF_TWO(8)
#define CST_OPCODE_START /*opcode start*/
#define CST_OPCODE_END /*opcode end*/
#define CST_OPCODE16(OPCODE) CST_SHORT OPCODE
#define CST_OPCODE32(OPCODE) CST_WORD OPCODE
#define MOV_S MOVS
#define MVN_S MVNS
#define AND_S ANDS
#define EOR_S EORS
#define ORR_S ORRS
#define BIC_S BICS
#define ROR_S RORS
#define LSL_S LSLS
#define LSR_S LSRS
#define ASR_S ASRS
#define ADD_S ADDS
#define ADC_S ADCS
#define SUB_S SUBS
#define SBC_S SBCS
#define NEG_S NEGS
#define MUL_S MULS
#define APSR_nzcvq APSR_nzcvq
#define CST_FILE_END
/* C/C++ compiler macros for placing a variable in an assembly defined section */
#define CST_PLACE_IN_SECTION_HELPER(SECTION_NAME) __attribute__ (( section(#SECTION_NAME) ))
#define CST_PLACE_IN_SECTION(SECTION_NAME) CST_PLACE_IN_SECTION_HELPER(.SECTION_NAME)

#elif defined (__IAR_SYSTEMS_ASM__) || defined (__IAR_SYSTEMS_ICC__)

#define CST_THUMB THUMB
/* Labels within a Thumb area have bit 0 set to 1 */
#define CST_TYPE(name, ident) /* not needed */
#define CST_WORD DC32
#define CST_SHORT DC16
#define CST_EXPORT PUBLIC
#define CST_EXTERN EXTERN
/* The ABI for the Arm Architecture suggests that code maintains
 * eight-byte stack alignment at its interfaces. A warning may occur:
 * Warning: L6306W: '~PRES8' section foo.o(.text) should not use the address
 * of 'REQ8' function foobar. So try to omit this warning. */
#define CST_PRES8
#define CST_LTORG LTORG
/* reserves block of data initialized to zero in bytes */
#define CST_ALLOC_BYTES(N) DS8 N
#define CST_DEFINE(NAME,VALUE) NAME: DEFINE VALUE
#define CST_SET(NAME,VALUE) NAME: SET VALUE
#define CST_SECTION_EXEC(SECTION_NAME) section .SECTION_NAME :CODE
#define CST_SECTION_DATA(SECTION_NAME) section .SECTION_NAME :DATA
#define CST_SECTION_CONST(SECTION_NAME) section .SECTION_NAME :CONST
#define CST_SECTION_EXEC_W(SECTION_NAME) section .SECTION_NAME :DATA
#define CST_SECTION_DATA_UNINIT(SECTION_NAME) section .SECTION_NAME :DATA
#define CST_SECTION_EXEC_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC(SECTION_NAME) (ALIGNMENT)
#define CST_SECTION_DATA_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA(SECTION_NAME) (ALIGNMENT)
#define CST_SECTION_CONST_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_CONST(SECTION_NAME) (ALIGNMENT)
#define CST_SECTION_EXEC_W_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC_W(SECTION_NAME) (ALIGNMENT)
#define CST_SECTION_DATA_UNINIT_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA_UNINIT(SECTION_NAME) (ALIGNMENT)
#define CST_BYTES_2   1
#define CST_BYTES_4   2
#define CST_BYTES_8   3
#define CST_BYTES_16  4
#define CST_BYTES_32  5
#define CST_BYTES_64  6
#define CST_BYTES_128 7
#define CST_BYTES_256 8
#define CST_ALIGN_BYTES_2 DATA ALIGNROM 1
#define CST_ALIGN_BYTES_4 DATA ALIGNROM 2
#define CST_ALIGN_BYTES_8 DATA ALIGNROM 3
#define CST_ALIGN_BYTES_16 DATA ALIGNROM 4
#define CST_ALIGN_BYTES_32 DATA ALIGNROM 5
#define CST_ALIGN_BYTES_64 DATA ALIGNROM 6
#define CST_ALIGN_BYTES_128 DATA ALIGNROM 7
#define CST_ALIGN_BYTES_256 DATA ALIGNROM 8
#define CST_OPCODE_START DATA
#define CST_OPCODE_END THUMB
#define CST_OPCODE16(OPCODE) CST_SHORT OPCODE
#define CST_OPCODE32(OPCODE) CST_WORD OPCODE
#define MOV_S MOVS
#define MVN_S MVNS
#define AND_S ANDS
#define EOR_S EORS
#define ORR_S ORRS
#define BIC_S BICS
#define ROR_S RORS
#define LSL_S LSLS
#define LSR_S LSRS
#define ASR_S ASRS
#define ADD_S ADDS
#define ADC_S ADCS
#define SUB_S SUBS
#define SBC_S SBCS
#define NEG_S NEGS
#define MUL_S MULS
#define CST_FILE_END END
/* C/C++ compiler macros for placing a variable in an assembly defined section */
#define CST_PLACE_IN_SECTION_HELPER_0(X) #X
#define CST_PLACE_IN_SECTION_HELPER_1(SECTION_NAME) CST_PLACE_IN_SECTION_HELPER_0(location = #SECTION_NAME)
#define CST_PLACE_IN_SECTION_HELPER_2(SECTION_NAME) CST_PLACE_IN_SECTION_HELPER_1(.SECTION_NAME)
#define CST_PLACE_IN_SECTION(SECTION_NAME) _Pragma(CST_PLACE_IN_SECTION_HELPER_2(SECTION_NAME))

#elif defined (__ghs__)

#define function $function
#define label $object
#define CST_THUMB .thumb
#define CST_TYPE(name, ident) .type name, ident
#define CST_WORD .long
#define CST_SHORT .short
#define CST_EXPORT .global
#define CST_EXTERN .global
/* The ABI for the Arm Architecture suggests that code maintains
 * eight-byte stack alignment at its interfaces. A warning may occur:
 * Warning: L6306W: '~PRES8' section foo.o(.text) should not use the address
 * of 'REQ8' function foobar. So try to omit this warning. */
#define CST_PRES8
#define CST_ALIGN_POWER_OF_TWO(POWER) .align (1 << POWER)
#define CST_LTORG .ltorg
#define CST_ALLOC_BYTES(N) .space N
/* has to be at the beginning of a line */
#define CST_SET(NAME,VALUE) .set NAME, VALUE
/* has to be at the beginning of a line */
#define CST_DEFINE(NAME,VALUE) .set NAME, VALUE
#define CST_SECTION_EXEC(SECTION_NAME) .section .SECTION_NAME,"ax"
#define CST_SECTION_DATA(SECTION_NAME) .section .SECTION_NAME,"aw"
#define CST_SECTION_CONST(SECTION_NAME) .section .SECTION_NAME,"a"
#define CST_SECTION_EXEC_W(SECTION_NAME) .section .SECTION_NAME,"awx"
#define CST_SECTION_DATA_UNINIT(SECTION_NAME) .section .SECTION_NAME,"awb"
#define CST_SECTION_EXEC_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC(SECTION_NAME)
#define CST_SECTION_DATA_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA(SECTION_NAME)
#define CST_SECTION_CONST_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_CONST(SECTION_NAME)
#define CST_SECTION_EXEC_W_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC_W(SECTION_NAME)
#define CST_SECTION_DATA_UNINIT_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA_UNINIT(SECTION_NAME)
#define CST_BYTES_2   1
#define CST_BYTES_4   2
#define CST_BYTES_8   3
#define CST_BYTES_16  4
#define CST_BYTES_32  5
#define CST_BYTES_64  6
#define CST_BYTES_128 7
#define CST_BYTES_256 8
#define CST_ALIGN_BYTES_2 CST_ALIGN_POWER_OF_TWO(1)
#define CST_ALIGN_BYTES_4 CST_ALIGN_POWER_OF_TWO(2)
#define CST_ALIGN_BYTES_8 CST_ALIGN_POWER_OF_TWO(3)
#define CST_ALIGN_BYTES_16 CST_ALIGN_POWER_OF_TWO(4)
#define CST_ALIGN_BYTES_32 CST_ALIGN_POWER_OF_TWO(5)
#define CST_ALIGN_BYTES_64 CST_ALIGN_POWER_OF_TWO(6)
#define CST_ALIGN_BYTES_128 CST_ALIGN_POWER_OF_TWO(7)
#define CST_ALIGN_BYTES_256 CST_ALIGN_POWER_OF_TWO(8)
#define CST_OPCODE_START /*opcode start*/
#define CST_OPCODE_END /*opcode end*/
#define CST_OPCODE16(OPCODE) CST_SHORT OPCODE
#define CST_OPCODE32(OPCODE) CST_WORD OPCODE
#define MOV_S MOV
#define MVN_S MVN
#define AND_S AND
#define EOR_S EOR
#define ORR_S ORR
#define BIC_S BIC
#define ROR_S ROR
#define LSL_S LSL
#define LSR_S LSR
#define ASR_S ASR
#define ADD_S ADD
#define ADC_S ADC
#define SUB_S SUB
#define SBC_S SBC
#define NEG_S NEG
#define MUL_S MUL
#define APSR_nzcvq APSR
#define CST_FILE_END
/* C/C++ compiler macros for placing a variable in an assembly defined section */
#define CST_PLACE_IN_SECTION_HELPER(SECTION_NAME) __attribute__ (( section(#SECTION_NAME) ))
#define CST_PLACE_IN_SECTION(SECTION_NAME) CST_PLACE_IN_SECTION_HELPER(.SECTION_NAME)

#elif defined (__GNUC__)

#define CST_THUMB .thumb
#define CST_TYPE(name, ident) .type name, %ident
#define CST_WORD .long
#define CST_SHORT .short
#define CST_EXPORT .global
#define CST_EXTERN .global
/* The ABI for the Arm Architecture suggests that code maintains
 * eight-byte stack alignment at its interfaces. A warning may occur:
 * Warning: L6306W: '~PRES8' section foo.o(.text) should not use the address
 * of 'REQ8' function foobar. So try to omit this warning. */
#define CST_PRES8 .eabi_attribute Tag_ABI_align_preserved, 1
#define label object
#define CST_ALIGN_POWER_OF_TWO(POWER) .align POWER
#define CST_LTORG .ltorg
#define CST_ALLOC_BYTES(N) .space N
/* has to be at the beginning of a line */
#define CST_SET(NAME,VALUE) .set NAME, VALUE
/* has to be at the beginning of a line */
#define CST_DEFINE(NAME,VALUE) .set NAME, VALUE
#define CST_SECTION_EXEC(SECTION_NAME) .section .SECTION_NAME,"ax"
#define CST_SECTION_DATA(SECTION_NAME) .section .SECTION_NAME,"aw"
#define CST_SECTION_CONST(SECTION_NAME) .section .SECTION_NAME,"a"
#define CST_SECTION_EXEC_W(SECTION_NAME) .section .SECTION_NAME,"awx"
#define CST_SECTION_DATA_UNINIT(SECTION_NAME) .section .SECTION_NAME,"aw"
#define CST_SECTION_EXEC_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_DATA_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_CONST_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_CONST(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_EXEC_W_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_EXEC_W(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_SECTION_DATA_UNINIT_ALIGN(SECTION_NAME, ALIGNMENT) CST_SECTION_DATA_UNINIT(SECTION_NAME) ; CST_ALIGN_POWER_OF_TWO(ALIGNMENT)
#define CST_BYTES_2   1
#define CST_BYTES_4   2
#define CST_BYTES_8   3
#define CST_BYTES_16  4
#define CST_BYTES_32  5
#define CST_BYTES_64  6
#define CST_BYTES_128 7
#define CST_BYTES_256 8
#define CST_ALIGN_BYTES_2 CST_ALIGN_POWER_OF_TWO(1)
#define CST_ALIGN_BYTES_4 CST_ALIGN_POWER_OF_TWO(2)
#define CST_ALIGN_BYTES_8 CST_ALIGN_POWER_OF_TWO(3)
#define CST_ALIGN_BYTES_16 CST_ALIGN_POWER_OF_TWO(4)
#define CST_ALIGN_BYTES_32 CST_ALIGN_POWER_OF_TWO(5)
#define CST_ALIGN_BYTES_64 CST_ALIGN_POWER_OF_TWO(6)
#define CST_ALIGN_BYTES_128 CST_ALIGN_POWER_OF_TWO(7)
#define CST_ALIGN_BYTES_256 CST_ALIGN_POWER_OF_TWO(8)
#define CST_OPCODE_START /*opcode start*/
#define CST_OPCODE_END /*opcode end*/
#define CST_OPCODE16(OPCODE) CST_SHORT OPCODE
#define CST_OPCODE32(OPCODE) CST_WORD OPCODE
#define MOV_S MOV
#define MVN_S MVN
#define AND_S AND
#define EOR_S EOR
#define ORR_S ORR
#define BIC_S BIC
#define ROR_S ROR
#define LSL_S LSL
#define LSR_S LSR
#define ASR_S ASR
#define ADD_S ADD
#define ADC_S ADC
#define SUB_S SUB
#define SBC_S SBC
#define NEG_S NEG
#define MUL_S MUL
#define APSR_nzcvq APSR_nzcvq
#define CST_FILE_END
/* C/C++ compiler macros for placing a variable in an assembly defined section */
#define CST_PLACE_IN_SECTION_HELPER(SECTION_NAME) __attribute__ (( section(#SECTION_NAME) ))
#define CST_PLACE_IN_SECTION(SECTION_NAME) CST_PLACE_IN_SECTION_HELPER(.SECTION_NAME)

#else
#error "Unknown compiler!"
#endif


#endif /* #ifndef M0_CST_COMPILER_H */

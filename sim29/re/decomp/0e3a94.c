// can2_obj_init @ 0e3a94  (78 bytes)

/* CAN2 msg-object table init: clears 15 TX slot ptrs 0xD50C[15], maps 5 CCP descriptors at 0x902EA
   (MO1..MO5: 0x7E8 rx, 0x7EA..0x7ED tx) into v_can2_obj_ptrs 0xE51A and v_can2_obj_mask 0xE518,
   state 0xE516=0 */

void can2_obj_init(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  
  uVar2 = 0;
  do {
    *(undefined2 *)((int3)&v_can2_tx_q + (uint3)(uVar2 << 1)) = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0xf);
  sVar3 = 0x42ea;
  uVar4 = 0;
  uVar2 = 0;
  do {
    uVar1 = (*(short *)((uint3)(sVar3 + 4U & 0x3fff) + 0xf0000) + 0x11f0U & 0xf0) >> 4;
    *(short *)((int3)&DAT_00e51a + (uint3)(uVar1 << 1)) = sVar3;
    sVar3 = sVar3 + 10;
    uVar4 = uVar4 | 1 << uVar1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 5);
  DAT_00e518 = uVar4;
  v_can2_hw_state = 0;
  return;
}


/* ---- disassembly ----
0e3a94  mov r12,#0x0
0e3a96  LAB_0e3a96: mov r4,#0x0
0e3a98  mov r5,r12
0e3a9a  shl r5,#0x1
0e3a9c  mov [r5+#0xd50c],r4
0e3aa0  add r12,#0x1
0e3aa2  cmp r12,#0xf
0e3aa6  jmpr cc_C,0x0e3a96
0e3aa8  mov r14,#0x42ea
0e3aac  mov r15,#0x0
0e3aae  mov r12,#0x0
0e3ab0  LAB_0e3ab0: mov r13,[r14+#0x4]
0e3ab4  mov r2,#0xee10
0e3ab8  sub r13,r2
0e3aba  and r13,#0xf0
0e3abe  shr r13,#0x4
0e3ac0  mov r4,r13
0e3ac2  shl r4,#0x1
0e3ac4  mov [r4+#0xe51a],r14
0e3ac8  add r14,#0xa
0e3acc  mov r4,#0x1
0e3ace  shl r4,r13
0e3ad0  or r15,r4
0e3ad2  add r12,#0x1
0e3ad4  cmp r12,#0x5
0e3ad6  jmpr cc_C,0x0e3ab0
0e3ad8  mov 0xe518,r15
0e3adc  mov 0xe516,0xff1c
0e3ae0  rets
*/

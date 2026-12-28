// can2_msgtab_init @ 09bf00  (78 bytes)

/* Builds the pointer list 0xFBB4[] and the mask 0xFBB2 of used CAN2 objects from the 7-entry
   program table 0x9347C (identifiers 0x705, 0x706, 0x707, 0x140, 0x280, 0x383, 0x290), empties the
   15 send queues 0xE78E[], state 0xFBB0 = 0 (09bf00) */

void can2_msgtab_init(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  
  uVar2 = 0;
  do {
    *(undefined2 *)((int3)&DAT_00e78e + (uint3)(uVar2 << 1)) = 0;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0xf);
  sVar3 = -0x4b84;
  DAT_00fbb2 = 0;
  uVar2 = 0;
  do {
    uVar1 = (*(short *)((uint3)(sVar3 + 4U & 0x3fff) + 0x70000) + 0x11f0U & 0xf0) >> 4;
    *(short *)((uint3)(uVar1 << 1) + 0xfbb4) = sVar3;
    sVar3 = sVar3 + 10;
    DAT_00fbb2 = DAT_00fbb2 | 1 << uVar1;
    uVar2 = uVar2 + 1;
  } while (uVar2 < 7);
  v_can2_hw_state = 0;
  return;
}


/* ---- disassembly ----
09bf00  mov r12,#0x0
09bf02  LAB_09bf02: mov r13,#0x0
09bf04  mov r14,r12
09bf06  shl r14,#0x1
09bf08  mov [r14+#0xe78e],r13
09bf0c  add r12,#0x1
09bf0e  cmp r12,#0xf
09bf12  jmpr cc_C,0x09bf02
09bf14  mov r14,#0xb47c
09bf18  mov r15,#0x0
09bf1a  mov r12,#0x0
09bf1c  LAB_09bf1c: mov r13,[r14+#0x4]
09bf20  mov r1,#0xee10
09bf24  sub r13,r1
09bf26  and r13,#0xf0
09bf2a  shr r13,#0x4
09bf2c  mov r1,r13
09bf2e  shl r1,#0x1
09bf30  mov [r1+#0xfbb4],r14
09bf34  add r14,#0xa
09bf38  mov r1,#0x1
09bf3a  shl r1,r13
09bf3c  or r15,r1
09bf3e  add r12,#0x1
09bf40  cmp r12,#0x7
09bf42  jmpr cc_C,0x09bf1c
09bf44  mov 0xfbb2,r15
09bf48  mov 0xfbb0,0xff1c
09bf4c  rets
*/

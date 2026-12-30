// obd_m06_mask_40 @ 0c0102  (112 bytes)

/* OBD-II Mode $06 MID $40 supported-MID bitmask builder (0xF1C5D&0xC0: 0x00 Focus/Morgan, 0xC0
   Caterham) */

void obd_m06_mask_40(ushort param_1,ushort param_2,char param_3)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  
  cVar1 = DAT_00e1b6;
  if (cVar1 == '\0') {
    uVar2 = param_1 + 1;
    *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0x46;
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 1;
    DAT_00e1b6 = 1;
    DAT_00e1b5 = 1;
  }
  else {
    *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0;
    uVar2 = param_1;
  }
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0x40;
  if (param_3 == '\0') {
    *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x05';
    uVar3 = uVar2 + 1;
  }
  else {
    uVar3 = uVar2 + 2;
    *(char *)((uint3)(uVar2 + 1 & 0x3fff) + 0xf0000) = param_3;
    *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
         *(char *)((uint3)(param_2 & 0x3fff) + 0xf0000) + '\x06';
  }
  *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_40_hi & 0xc0;
  *(undefined1 *)((uint3)(uVar3 + 1 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(uVar3 + 3 & 0x3fff) + 0xf0000) = 0;
  return;
}


/* ---- disassembly ----
0c0102  movb RL4,0xe1b6
0c0106  cmpb RL4,#0x0
0c0108  jmpr cc_NE,0x0c0124
0c010a  movb RL5,#0x46
0c010e  mov r4,r12
0c0110  add r12,#0x1
0c0112  movb [r4],RL5
0c0114  movb RL4,#0x1
0c0116  movb [r13],RL4
0c0118  movb 0xe1b6,RL4
0c011c  movb RL3,#0x1
0c011e  movb 0xe1b5,RL3
0c0122  jmpr cc_UC,0x0c0128
0c0124  LAB_0c0124: movb RL4,#0x0
0c0126  movb [r13],RL4
0c0128  LAB_0c0128: movb RL4,#0x40
0c012c  mov r5,r12
0c012e  add r12,#0x1
0c0130  movb [r5],RL4
0c0132  mov r4,r14
0c0134  cmpb RL4,#0x0
0c0136  jmpr cc_EQ,0x0c0148
0c0138  mov r4,r14
0c013a  mov r5,r12
0c013c  add r12,#0x1
0c013e  movb [r5],RL4
0c0140  movb RL4,[r13]
0c0142  addb RL4,#0x6
0c0144  movb [r13],RL4
0c0146  jmpr cc_UC,0x0c014e
0c0148  LAB_0c0148: movb RL4,[r13]
0c014a  addb RL4,#0x5
0c014c  movb [r13],RL4
0c014e  LAB_0c014e: movb RL4,0x1c5d
0c0152  andb RL4,#0xc0
0c0156  mov r5,r12
0c0158  add r12,#0x1
0c015a  movb [r5],RL4
0c015c  movb RL4,#0x0
0c015e  mov r5,r12
0c0160  add r12,#0x1
0c0162  movb [r5],RL4
0c0164  mov r5,r12
0c0166  add r12,#0x1
0c0168  movb [r5],RL4
0c016a  mov r5,r12
0c016c  add r12,#0x1
0c016e  movb [r5],RL4
0c0170  rets
*/

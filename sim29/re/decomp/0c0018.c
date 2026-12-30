// obd_m06_mask_00 @ 0c0018  (116 bytes)

/* OBD-II Mode $06 MID $00 supported-MID bitmask builder (0xF1C4C&0xC0 .. 0xF1C58&0x01) */

void obd_m06_mask_00(ushort param_1,ushort param_2,char param_3)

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
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0;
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
  *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_00_hi & 0xc0;
  *(undefined1 *)((uint3)(uVar3 + 1 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) = 0;
  *(byte *)((uint3)(uVar3 + 3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_00_lo & 1;
  return;
}


/* ---- disassembly ----
0c0018  movb RL4,0xe1b6
0c001c  cmpb RL4,#0x0
0c001e  jmpr cc_NE,0x0c003a
0c0020  movb RL5,#0x46
0c0024  mov r4,r12
0c0026  add r12,#0x1
0c0028  movb [r4],RL5
0c002a  movb RL4,#0x1
0c002c  movb [r13],RL4
0c002e  movb 0xe1b6,RL4
0c0032  movb RL3,#0x1
0c0034  movb 0xe1b5,RL3
0c0038  jmpr cc_UC,0x0c003e
0c003a  LAB_0c003a: movb RL4,#0x0
0c003c  movb [r13],RL4
0c003e  LAB_0c003e: movb RL4,#0x0
0c0040  mov r5,r12
0c0042  add r12,#0x1
0c0044  movb [r5],RL4
0c0046  mov r4,r14
0c0048  cmpb RL4,#0x0
0c004a  jmpr cc_EQ,0x0c005c
0c004c  mov r4,r14
0c004e  mov r5,r12
0c0050  add r12,#0x1
0c0052  movb [r5],RL4
0c0054  movb RL4,[r13]
0c0056  addb RL4,#0x6
0c0058  movb [r13],RL4
0c005a  jmpr cc_UC,0x0c0062
0c005c  LAB_0c005c: movb RL4,[r13]
0c005e  addb RL4,#0x5
0c0060  movb [r13],RL4
0c0062  LAB_0c0062: movb RL4,0x1c4c
0c0066  andb RL4,#0xc0
0c006a  mov r5,r12
0c006c  add r12,#0x1
0c006e  movb [r5],RL4
0c0070  movb RL4,#0x0
0c0072  mov r5,r12
0c0074  add r12,#0x1
0c0076  movb [r5],RL4
0c0078  mov r5,r12
0c007a  add r12,#0x1
0c007c  movb [r5],RL4
0c007e  movb RL4,0x1c58
0c0082  andb RL4,#0x1
0c0084  mov r5,r12
0c0086  add r12,#0x1
0c0088  movb [r5],RL4
0c008a  rets
*/

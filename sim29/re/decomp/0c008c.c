// obd_m06_mask_20 @ 0c008c  (62 bytes)

/* OBD-II Mode $06 MID $20 supported-MID bitmask builder (0xF1C59&0x80 .. 0xF1C5C&0x01) */

void obd_m06_mask_20(ushort param_1,ushort param_2,char param_3)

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
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0x20;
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
  *(byte *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_20_hi & 0x80;
  *(undefined1 *)((uint3)(uVar3 + 1 & 0x3fff) + 0xf0000) = 0;
  *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) = 0;
  *(byte *)((uint3)(uVar3 + 3 & 0x3fff) + 0xf0000) = c_obd_m06_mask_20_lo & 1;
  return;
}


/* ---- disassembly ----
0c008c  movb RL4,0xe1b6
0c0090  cmpb RL4,#0x0
0c0092  jmpr cc_NE,0x0c00ae
0c0094  movb RL5,#0x46
0c0098  mov r4,r12
0c009a  add r12,#0x1
0c009c  movb [r4],RL5
0c009e  movb RL4,#0x1
0c00a0  movb [r13],RL4
0c00a2  movb 0xe1b6,RL4
0c00a6  movb RL3,#0x1
0c00a8  movb 0xe1b5,RL3
0c00ac  jmpr cc_UC,0x0c00b2
0c00ae  LAB_0c00ae: movb RL4,#0x0
0c00b0  movb [r13],RL4
0c00b2  LAB_0c00b2: movb RL4,#0x20
0c00b6  mov r5,r12
0c00b8  add r12,#0x1
0c00ba  movb [r5],RL4
0c00bc  mov r4,r14
0c00be  cmpb RL4,#0x0
0c00c0  jmpr cc_EQ,0x0c00d2
0c00c2  mov r4,r14
0c00c4  mov r5,r12
0c00c6  add r12,#0x1
0c00c8  movb [r5],RL4
*/

// FUN_0ac876 @ 0ac876  (38 bytes)

void FUN_0ac876(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00e113;
  if (4 < bVar1) {
    DAT_00e113 = 2;
    uVar2 = DAT_00fd2e;
    DAT_00fd2e = uVar2 & 0xf7ff;
    uVar2 = DAT_00fd2e;
    DAT_00fd2e = uVar2 & 0xbfff;
    FUN_0ac9f6();
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0ac888 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x5fc2 & 0x3fff) | 0xa0000))();
  return;
}


/* ---- disassembly ----
0ac876  movb RL4,0xe113
0ac87a  cmpb RL4,#0x4
0ac87c  jmpa cc_UGT,0x0ac97a
0ac880  movbz r4,RL4
0ac882  shl r4,#0x1
0ac884  add r4,#0x5fc2
0ac888  mov r4,[r4]
0ac88a  jmpi cc_UC,[r4]
0ac97a  LAB_0ac97a: movb RL4,#0x2
0ac97c  movb 0xe113,RL4
0ac980  bclr 0xfd2e.0xb
0ac982  bclr 0xfd2e.0xe
0ac984  calla cc_UC,0x0ac9f6
0ac988  rets
*/

// FUN_0aad98 @ 0aad98  (48 bytes)

void FUN_0aad98(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00e0f0;
  if (5 < bVar1) {
    DAT_00e0f0 = 0;
    DAT_00ca34 = 0;
    DAT_00ca32 = 0;
    DAT_00ca30 = 0;
    DAT_00ca2e = 0;
    uVar2 = DAT_00fd2a;
    DAT_00fd2a = uVar2 & 0xbfff;
    uVar2 = DAT_00fd2a;
    DAT_00fd2a = uVar2 & 0x7fff;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0aadaa */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x5ece & 0x3fff) | 0xa0000))();
  return;
}


/* ---- disassembly ----
0aad98  movb RL4,0xe0f0
0aad9c  cmpb RL4,#0x5
0aad9e  jmpa cc_UGT,0x0aaf3c
0aada2  movbz r4,RL4
0aada4  shl r4,#0x1
0aada6  add r4,#0x5ece
0aadaa  mov r4,[r4]
0aadac  jmpi cc_UC,[r4]
0aaf3c  LAB_0aaf3c: movb 0xe0f0,0xff1c
0aaf40  mov 0xca34,0xff1c
0aaf44  mov 0xca32,0xff1c
0aaf48  mov 0xca30,0xff1c
0aaf4c  mov 0xca2e,0xff1c
0aaf50  bclr 0xfd2a.0xe
0aaf52  bclr 0xfd2a.0xf
0aaf54  rets
*/

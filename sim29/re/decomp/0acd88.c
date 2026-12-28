// FUN_0acd88 @ 0acd88  (56 bytes)

void FUN_0acd88(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00e118;
  if (5 < bVar1) {
    DAT_00e118 = 0;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 | 0x100;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xfdff;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xfbff;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xf7ff;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xefff;
    uVar2 = DAT_00fd30;
    DAT_00fd30 = uVar2 & 0xdfff;
    uVar2 = DAT_00fd32;
    DAT_00fd32 = uVar2 & 0xfff7;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x0acda2 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x6028 & 0x3fff) | 0xa0000))();
  return;
}


/* ---- disassembly ----
0acd88  mov [-r0],r9
0acd8a  mov [-r0],r7
0acd8c  mov [-r0],r6
0acd8e  movb RL7,#0x0
0acd90  movb RL4,0xe118
0acd94  cmpb RL4,#0x5
0acd96  jmpa cc_UGT,0x0ad0e0
0acd9a  movbz r4,RL4
0acd9c  shl r4,#0x1
0acd9e  add r4,#0x6028
0acda2  mov r4,[r4]
0acda4  jmpi cc_UC,[r4]
0ad0e0  LAB_0ad0e0: movb 0xe118,0xff1c
0ad0e4  bset 0xfd30.0x8
0ad0e6  bclr 0xfd30.0x9
0ad0e8  bclr 0xfd30.0xa
0ad0ea  bclr 0xfd30.0xb
0ad0ec  bclr 0xfd30.0xc
0ad0ee  bclr 0xfd30.0xd
0ad0f0  bclr 0xfd32.0x3
0ad0f2  mov r6,[r0+]
0ad0f4  mov r7,[r0+]
0ad0f6  mov r9,[r0+]
0ad0f8  rets
*/

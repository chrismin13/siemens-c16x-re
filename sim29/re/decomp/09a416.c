// FUN_09a416 @ 09a416  (58 bytes)

void FUN_09a416(void)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = DAT_00c04d;
  if (5 < bVar1) {
    FUN_0e5ebc();
    FUN_0e5dcc();
    FUN_0e6634();
    FUN_0e621e();
    FUN_0e61d6();
    FUN_0e68ac();
    FUN_0e6698();
    DAT_00c04d = 0;
    uVar2 = DAT_00fd92;
    DAT_00fd92 = uVar2 & 0xffbf;
    return;
  }
                    /* WARNING: Could not emulate address calculation at 0x09a428 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x49e8 & 0x3fff) | 0x90000))();
  return;
}


/* ---- disassembly ----
09a416  movb RL4,0xc04d
09a41a  cmpb RL4,#0x5
09a41c  jmpa cc_UGT,0x09a63a
09a420  movbz r4,RL4
09a422  shl r4,#0x1
09a424  add r4,#0x49e8
09a428  mov r4,[r4]
09a42a  jmpi cc_UC,[r4]
09a63a  LAB_09a63a: calls 0x0e5ebc
09a63e  calls 0x0e5dcc
09a642  calls 0x0e6634
09a646  calls 0x0e621e
09a64a  calls 0x0e61d6
09a64e  calls 0x0e68ac
09a652  calls 0x0e6698
09a656  movb 0xc04d,0xff1c
09a65a  bclr 0xfd92.0x6
09a65c  rets
*/

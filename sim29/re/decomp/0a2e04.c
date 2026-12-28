// FUN_0a2e04 @ 0a2e04  (32 bytes)

undefined2 FUN_0a2e04(void)

{
  byte bVar1;
  undefined2 uVar2;
  
  bVar1 = DAT_00e062;
  if (5 < bVar1) {
    return 0xff;
  }
                    /* WARNING: Could not emulate address calculation at 0x0a2e1a */
                    /* WARNING: Treating indirect jump as call */
  uVar2 = (*(code *)((uint3)*(ushort *)((ushort)bVar1 * 2 + 0x5992 & 0x3fff) | 0xa0000))();
  return uVar2;
}


/* ---- disassembly ----
0a2e04  mov [-r0],r6
0a2e06  movb RL6,#0xff
0a2e0a  movb RL4,0xe062
0a2e0e  cmpb RL4,#0x5
0a2e10  jmpr cc_UGT,0x0a2e54
0a2e12  movbz r4,RL4
0a2e14  shl r4,#0x1
0a2e16  add r4,#0x5992
0a2e1a  mov r4,[r4]
0a2e1c  jmpi cc_UC,[r4]
0a2e54  LAB_0a2e54: movb RL4,RL6
0a2e56  mov r6,[r0+]
0a2e58  rets
*/

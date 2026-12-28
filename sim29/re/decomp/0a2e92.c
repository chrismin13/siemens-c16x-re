// FUN_0a2e92 @ 0a2e92  (32 bytes)

byte FUN_0a2e92(void)

{
  byte bVar1;
  ushort uVar2;
  byte bVar3;
  
  bVar3 = 0;
  bVar1 = DAT_00e0c6;
  if (0x18 < bVar1) {
    bVar3 = 4;
  }
  uVar2 = DAT_00fd36;
  return bVar3 | (byte)(((uVar2 & 0x10) >> 4) << 5);
}


/* ---- disassembly ----
0a2e92  mov [-r0],r6
0a2e94  movb RL6,#0x0
0a2e96  movb RL4,0xe0c6
0a2e9a  cmpb RL4,#0x19
0a2e9e  jmpr cc_C,0x0a2ea2
0a2ea0  movb RL6,#0x4
0a2ea2  LAB_0a2ea2: mov r4,#0x0
0a2ea4  bmov r4.0x0,0xfd36.0x4
0a2ea8  shl r4,#0x5
0a2eaa  orb RL6,RL4
0a2eac  movb RL4,RL6
0a2eae  mov r6,[r0+]
0a2eb0  rets
*/

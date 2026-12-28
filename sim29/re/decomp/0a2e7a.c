// FUN_0a2e7a @ 0a2e7a  (24 bytes)

short FUN_0a2e7a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fd88;
  return ((uVar1 & 0x40) >> 6) << 3;
}


/* ---- disassembly ----
0a2e7a  mov [-r0],r6
0a2e7c  movb RL6,#0x0
0a2e7e  movb RL4,#0x0
0a2e80  bmov r4.0x0,0xfd88.0x6
0a2e84  orb RL4,RL6
0a2e86  movbz r4,RL4
0a2e88  shl r4,#0x3
0a2e8a  movb RL6,RL4
0a2e8c  movb RL4,RL6
0a2e8e  mov r6,[r0+]
0a2e90  rets
*/

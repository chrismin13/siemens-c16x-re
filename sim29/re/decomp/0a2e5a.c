// FUN_0a2e5a @ 0a2e5a  (32 bytes)

byte FUN_0a2e5a(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd1e;
  uVar1 = DAT_00fd18;
  return (byte)(((uVar2 & 0x10) >> 4) << 1) | (byte)((uVar1 & 0x20) >> 5);
}


/* ---- disassembly ----
0a2e5a  mov [-r0],r6
0a2e5c  movb RL6,#0x0
0a2e5e  movb RL4,#0x0
0a2e60  bmov r4.0x0,0xfd1e.0x4
0a2e64  orb RL4,RL6
0a2e66  movbz r4,RL4
0a2e68  shl r4,#0x1
0a2e6a  movb RL6,RL4
0a2e6c  movb RL4,#0x0
0a2e6e  bmov r4.0x0,0xfd18.0x5
0a2e72  orb RL6,RL4
0a2e74  movb RL4,RL6
0a2e76  mov r6,[r0+]
0a2e78  rets
*/

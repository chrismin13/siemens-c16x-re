// cam_diag_override_snap @ 0bbf72  (46 bytes)

/* 100ms snapshots actuator-test override enable & duty from 0xCAA8/0xCADC (in) and 0xCAAA/0xCADE
   (ex) into phaser structs */

void cam_diag_override_snap(void)

{
  ushort uVar1;
  short sVar2;
  
  uVar1 = DAT_00caa8;
  DAT_00cc67 = (byte)(uVar1 >> 7) & 1;
  sVar2 = DAT_00cadc;
  DAT_00cc68 = sVar2 << 8;
  uVar1 = DAT_00caaa;
  DAT_00cd7d = (byte)(uVar1 >> 7) & 1;
  sVar2 = DAT_00cade;
  DAT_00cd7e = sVar2 << 8;
  return;
}


/* ---- disassembly ----
0bbf72  mov r4,0xcaa8
0bbf76  shr r4,#0x7
0bbf78  and r4,#0x1
0bbf7a  movb 0xcc67,RL4
0bbf7e  mov r4,0xcadc
0bbf82  shl r4,#0x8
0bbf84  mov 0xcc68,r4
0bbf88  mov r5,0xcaaa
0bbf8c  shr r5,#0x7
0bbf8e  and r5,#0x1
0bbf90  movb 0xcd7d,RL5
0bbf94  mov r5,0xcade
0bbf98  shl r5,#0x8
0bbf9a  mov 0xcd7e,r5
0bbf9e  rets
*/

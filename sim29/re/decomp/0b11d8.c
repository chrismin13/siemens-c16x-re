// obd_slot_snapshot_del @ 0b11d8  (80 bytes)

/* Saves deleted slot's fault_id (0xE45C), occurrence count (0xE143) & timestamp bytes (0xE144/45
   from 0xC2B8:BA) (called by 0afeb2) */

ushort obd_slot_snapshot_del(ushort param_1)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  
  sVar1 = (param_1 & 0xff) * 10;
  DAT_00e45c = *(undefined2 *)((uint3)(sVar1 + 0xc3ecU & 0x3fff) + 0xf0000);
  DAT_00e143 = *(undefined1 *)((uint3)(sVar1 + 0xc3f0U & 0x3fff) + 0xf0000);
  uVar2 = v_odo_total_lo;
  DAT_00e145 = (char)(uVar2 >> 6);
  uVar3 = v_odo_total_lo;
  uVar2 = v_odo_total_hi;
  DAT_00e144 = (byte)((ushort)uVar3 >> 0xe) | (byte)(uVar2 << 2);
  return uVar2 >> 0xe;
}


/* ---- disassembly ----
0b11d8  mov r13,#0xc3ea
0b11dc  mov r4,r12
0b11de  movbz r4,RL4
0b11e0  mov r5,r4
0b11e2  shl r5,#0x2
0b11e4  add r5,r4
0b11e6  shl r5,#0x1
0b11e8  add r13,r5
0b11ea  mov r4,[r13+#0x2]
0b11ee  mov 0xe45c,r4
0b11f2  movb RL4,[r13+#0x6]
0b11f6  movb 0xe143,RL4
0b11fa  mov r4,0xc2b8
0b11fe  mov r5,0xc2ba
0b1202  mov r2,r5
0b1204  shr r4,#0x6
0b1206  shr r5,#0x6
0b1208  shl r2,#0xa
0b120a  or r4,r2
0b120c  movb 0xe145,RL4
0b1210  mov r4,0xc2b8
0b1214  mov r5,0xc2ba
0b1218  mov r2,r5
0b121a  shr r4,#0xe
0b121c  shr r5,#0xe
0b121e  shl r2,#0x2
0b1220  or r4,r2
0b1222  movb 0xe144,RL4
0b1226  rets
*/

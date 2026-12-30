// kwp_did_1101_sw_bits1 @ 0a2e5a  (32 bytes)

/* KWP $22 DID 0x1101 getter (table 0x91444[99]): packs brake-switch bit 0xFD1E.4 (<<1) and 0xFD18.5
   (bit0) */

byte kwp_did_1101_sw_bits1(void)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = v_eng_thst_flags;
  uVar1 = v_mon_flags_fd18;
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

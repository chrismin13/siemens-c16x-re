// kwp_did_0200_dtc_cnt @ 0a2d56  (54 bytes)

/* KWP $22 DID 0x0200 & 0x0202 getter (table 0x91444[0/1]): counts stored/pending/confirmed DTCs
   across status masks 0x220/0x240/0x280 via 0af596 */

short kwp_did_0200_dtc_cnt(void)

{
  ushort uVar1;
  ushort uVar2;
  
  obd_dtc_count_filtered(0x220,2);
  uVar1 = (ushort)v_obd_dtc_cnt_last;
  obd_dtc_count_filtered(0x240,2);
  uVar2 = (ushort)v_obd_dtc_cnt_last;
  obd_dtc_count_filtered(0x280,2);
  return uVar1 + uVar2 + (ushort)v_obd_dtc_cnt_last;
}


/* ---- disassembly ----
0a2d56  mov [-r0],r9
0a2d58  mov r12,#0x220
0a2d5c  mov r13,#0x2
0a2d5e  calls 0x0af596
0a2d62  movbz r9,0xf3ea
0a2d66  mov r12,#0x240
0a2d6a  mov r13,#0x2
0a2d6c  calls 0x0af596
0a2d70  movbz r4,0xf3ea
0a2d74  add r9,r4
0a2d76  mov r12,#0x280
0a2d7a  mov r13,#0x2
0a2d7c  calls 0x0af596
0a2d80  movbz r4,0xf3ea
0a2d84  add r9,r4
0a2d86  mov r4,r9
0a2d88  mov r9,[r0+]
0a2d8a  rets
*/

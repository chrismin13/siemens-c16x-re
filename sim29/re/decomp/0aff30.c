// obd_hist_clr_all @ 0aff30  (48 bytes)

/* WARNING: Removing unreachable block (ram,0x0aff48) */
/* WARNING: Removing unreachable block (ram,0x0aff5a) */
/* Clears deleted-DTC history index 0xC3D2, status 0xC3D1 & code 0xC7B6 (called by 0aff10/0b0304) */

void obd_hist_clr_all(void)

{
  v_obd_hist_idx = 0;
  DAT_0f03d1 = 0;
  DAT_00c7b6 = 0;
  return;
}


/* ---- disassembly ----
0aff30  mov [-r0],r6
0aff32  movb 0xc3d2,0xff1c
0aff36  mov r12,#0xc3d1
0aff3a  movb RL6,#0x0
0aff3c  LAB_0aff3c: movb RL4,#0x0
0aff3e  mov r5,r12
0aff40  add r12,#0x1
0aff42  movb [r5],RL4
0aff44  addb RL6,#0x1
0aff46  cmpb RL6,#0x1
0aff48  jmpr cc_C,0x0aff3c
0aff4a  movb RL6,RL4
0aff4c  LAB_0aff4c: mov r4,#0x0
0aff4e  movbz r5,RL6
0aff50  shl r5,#0x1
0aff52  mov [r5+#0xc7b6],r4
0aff56  addb RL6,#0x1
0aff58  cmpb RL6,#0x1
0aff5a  jmpr cc_C,0x0aff4c
0aff5c  mov r6,[r0+]
0aff5e  rets
*/

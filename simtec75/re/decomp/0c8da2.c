// obd_readiness_clear_all @ 0c8da2  (130 bytes)

/* called by obd_dtc_clear (0b75cc) & 0cb6ce: resets all readiness bits 0xE1D0 (0c9024), freeze
   frame 0xE1E0 (0c96e2), similar-cond records 0xE1FA..E24D, and v_flt_id_state 0xE24E[119] */

void obd_readiness_clear_all(void)

{
  byte bVar1;
  ushort uVar2;
  
  obd_not_complete_set_all();
  obd_freeze_frame_clear();
  uVar2 = 0xe1fa;
  bVar1 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    uVar2 = uVar2 + 1;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x18);
  uVar2 = 0xe212;
  bVar1 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    uVar2 = uVar2 + 1;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x18);
  uVar2 = 0xe22a;
  bVar1 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    uVar2 = uVar2 + 1;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x18);
  uVar2 = 0xe242;
  bVar1 = 0;
  do {
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
    uVar2 = uVar2 + 1;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0xc);
  bVar1 = 0;
  do {
    (&v_flt_id_state)[(uint3)bVar1 * 2] = 0;
    (&DAT_00e24f)[(uint3)bVar1 * 2] = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0x77);
  bVar1 = 0;
  do {
    bVar1 = bVar1 + 1;
  } while (bVar1 < 4);
  return;
}


/* ---- disassembly ----
0c8da2  calls 0x0c9024
0c8da6  calla cc_UC,0x0c96e2
0c8daa  mov r12,#0xe1fa
0c8dae  movb RL1,#0x0
0c8db0  LAB_0c8db0: movb RL2,#0x0
0c8db2  movb [r12],RL2
0c8db4  add r12,#0x1
0c8db6  addb RL1,#0x1
0c8db8  movbz r13,RL1
0c8dba  cmp r13,#0x18
0c8dbe  jmpr cc_C,0x0c8db0
0c8dc0  mov r12,#0xe212
0c8dc4  movb RL1,RL2
0c8dc6  LAB_0c8dc6: movb RL2,#0x0
0c8dc8  movb [r12],RL2
0c8dca  add r12,#0x1
0c8dcc  addb RL1,#0x1
0c8dce  movbz r13,RL1
0c8dd0  cmp r13,#0x18
0c8dd4  jmpr cc_C,0x0c8dc6
0c8dd6  mov r12,#0xe22a
0c8dda  movb RL1,RL2
0c8ddc  LAB_0c8ddc: movb RL2,#0x0
0c8dde  movb [r12],RL2
0c8de0  add r12,#0x1
0c8de2  addb RL1,#0x1
0c8de4  movbz r13,RL1
0c8de6  cmp r13,#0x18
0c8dea  jmpr cc_C,0x0c8ddc
0c8dec  mov r12,#0xe242
0c8df0  movb RL1,RL2
0c8df2  LAB_0c8df2: movb RL2,#0x0
0c8df4  movb [r12],RL2
0c8df6  add r12,#0x1
0c8df8  addb RL1,#0x1
0c8dfa  movbz r13,RL1
0c8dfc  cmp r13,#0xc
0c8e00  jmpr cc_C,0x0c8df2
0c8e02  movb RL1,RL2
0c8e04  LAB_0c8e04: movb RL2,#0x0
0c8e06  movbz r12,RL1
0c8e08  shl r12,#0x1
0c8e0a  movb [r12+#0xe24e],RL2
0c8e0e  movb [r12+#0xe24f],RL2
0c8e12  addb RL1,#0x1
0c8e14  cmpb RL1,#0x77
0c8e18  jmpr cc_C,0x0c8e04
0c8e1a  movb RL1,RL2
0c8e1c  LAB_0c8e1c: addb RL1,#0x1
0c8e1e  cmpb RL1,#0x4
0c8e20  jmpr cc_C,0x0c8e1c
0c8e22  rets
*/

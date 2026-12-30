// sys_wdm_init @ 0e787e  (108 bytes)

/* Boot init for external watchdog monitor & L2 flow check: sets PEC/SSC pointers 0xFCF6/0xFCF0,
   arms 0xFD9A.0/.2, sets flow-check pattern 0xFDBE=0xA5A5, 8 slot counters 0xE3C3..0xE3CA=3, calls
   sys_l2_romtest_init 0e7f64 */

void sys_wdm_init(void)

{
  undefined2 uVar1;
  byte bVar2;
  ushort uVar3;
  
  DAT_00fcf6 = 0xf0b0;
  DAT_00fcf0 = 0xf0b2;
  uVar3 = v_mon_wdm_flags;
  v_mon_wdm_flags = uVar3 | 1;
  uVar3 = v_mon_wdm_flags;
  v_mon_wdm_flags = uVar3 | 4;
  DAT_00d4da._0_1_ = 0xa5;
  DAT_00d4da._1_1_ = 0xa5;
  uVar1 = DAT_00d4da;
  v_mon_alive_bits = uVar1;
  v_mon_flow_main = 3;
  v_mon_flow_slot0 = 3;
  v_mon_flow_slot1 = 3;
  v_mon_flow_slot2 = 3;
  v_mon_flow_slot3 = 3;
  DAT_00e3c8 = 3;
  v_mon_flow_aux6 = 3;
  v_mon_flow_aux7 = 3;
  bVar2 = DAT_00e3ce;
  DAT_00e3cf = ~bVar2;
  sys_l2_romtest_init();
  return;
}


/* ---- disassembly ----
0e787e  mov r4,#0xf0b0
0e7882  mov 0xfcf6,r4
0e7886  mov r4,#0xf0b2
0e788a  mov 0xfcf0,r4
0e788e  bset 0xfd9a.0x0
0e7890  bset 0xfd9a.0x2
0e7892  movb RL4,#0xa5
0e7896  movb 0xd4da,RL4
0e789a  movb RL5,#0xa5
0e789e  movb 0xd4db,RL5
0e78a2  mov r4,0xd4da
0e78a6  mov 0xfdbe,r4
0e78aa  movb RL4,#0x3
0e78ac  movb 0xe3c3,RL4
0e78b0  movb RL3,#0x3
0e78b2  movb 0xe3c4,RL3
0e78b6  movb RL2,#0x3
0e78b8  movb 0xe3c5,RL2
0e78bc  movb RL1,#0x3
0e78be  movb 0xe3c6,RL1
0e78c2  movb RL4,#0x3
0e78c4  movb 0xe3c7,RL4
0e78c8  movb RL4,#0x3
0e78ca  movb 0xe3c8,RL4
0e78ce  movb RL4,#0x3
0e78d0  movb 0xe3c9,RL4
0e78d4  movb RL4,#0x3
0e78d6  movb 0xe3ca,RL4
0e78da  movb RL4,0xe3ce
0e78de  cplb RL4
0e78e0  movb 0xe3cf,RL4
0e78e4  calls 0x0e7f64
0e78e8  rets
*/

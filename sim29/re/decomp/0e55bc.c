// can_isotp_send_fc @ 0e55bc  (90 bytes)

/* Send ISO-TP Flow Control on 0x7E8: 0x30 0x03 0x02 0x00.. (BS=3, STmin=2 ms, pad 0x00, DLC from
   0x9068D=8), arms 10 ms soft-timer N_Cr (0xF7E4=101 -> 1.01 s) (S75 099376) */

void can_isotp_send_fc(void)

{
  byte bVar1;
  
  DAT_00fb27 = 0x30;
  DAT_00fb28 = 3;
  DAT_00fb29 = 2;
  for (bVar1 = 3; bVar1 < DAT_09068d; bVar1 = bVar1 + 1) {
    (&DAT_00fb27)[bVar1] = 0;
  }
  DAT_00fb26 = DAT_09068d;
  DAT_00fb22 = 0x2a;
  DAT_00fb24 = prog_can1_mo_ptrs;
  v_sys_tick_1ms_b = 0;
  DAT_00f7e4 = 0x65;
  can_drv_process(0xfb22);
  return;
}


/* ---- disassembly ----
0e55bc  mov [-r0],r6
0e55be  movb RL4,#0x30
0e55c2  movb 0xfb27,RL4
0e55c6  movb RL5,#0x3
0e55c8  movb 0xfb28,RL5
0e55cc  movb RL3,#0x2
0e55ce  movb 0xfb29,RL3
0e55d2  movb RL6,#0x3
0e55d4  jmpr cc_UC,0x0e55e0
0e55d6  LAB_0e55d6: movb RL4,#0x0
0e55d8  movbz r5,RL6
0e55da  movb [r5+#0xfb27],RL4
0e55de  addb RL6,#0x1
0e55e0  LAB_0e55e0: cmpb RL6,0x468d
0e55e4  jmpr cc_C,0x0e55d6
0e55e6  movb RL4,0x468d
0e55ea  movb 0xfb26,RL4
0e55ee  movb RL5,#0x2a
0e55f2  movb 0xfb22,RL5
0e55f6  mov r4,0x4698
0e55fa  mov 0xfb24,r4
0e55fe  mov 0xc100,0xff1c
0e5602  mov r5,#0x65
0e5606  mov 0xf7e4,r5
0e560a  mov r12,#0xfb22
0e560e  calls 0x0e4e46
0e5612  mov r6,[r0+]
0e5614  rets
*/

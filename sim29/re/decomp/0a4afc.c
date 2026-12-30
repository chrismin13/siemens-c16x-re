// ccp_task_24_100ms_daq @ 0a4afc  (78 bytes)

/* Task 0x24 (100 ms Q2 CCP DAQ, dev mode): sends 1 ODT per tick for DAQ list 5 (DPP2 0xBF60, desc
   0x91C88 -> 0xBB78) via can2_daq_queue_send 0e3f5c, wrapping next_odt */

void ccp_task_24_100ms_daq(void)

{
  if (c_mon_ped_blend_vss_lo == '\x01') {
    can2_daq_queue_send(DAT_091c88 + (ushort)c_mon_cal_end * 0x10,5,1);
    if ((ushort)c_mon_pad_f3f61 < c_mon_cal_end + 1) {
      c_mon_cal_end = 0;
    }
    else {
      c_mon_cal_end = c_mon_cal_end + 1;
    }
  }
  return;
}


/* ---- disassembly ----
0a4afc  mov [-r0],r9
0a4afe  mov [-r0],r8
0a4b00  mov [-r0],r6
0a4b02  mov r9,#0xbf60
0a4b06  movb RL4,[r9]
0a4b08  cmpb RL4,#0x1
0a4b0a  jmpr cc_NE,0x0a4b42
0a4b0c  mov r8,0x5c88
0a4b10  mov r6,r9
0a4b12  add r6,#0x2
0a4b14  movb RL4,[r6]
0a4b16  movbz r4,RL4
0a4b18  shl r4,#0x4
0a4b1a  add r8,r4
0a4b1c  mov r12,r8
0a4b1e  mov r13,#0x5
0a4b20  mov r14,#0x1
0a4b22  calls 0x0e3f5c
0a4b26  movb RL4,[r9+#0x1]
0a4b2a  movbz r4,RL4
0a4b2c  movb RL5,[r6]
0a4b2e  movbz r5,RL5
0a4b30  add r5,#0x1
0a4b32  cmp r4,r5
0a4b34  jmpr cc_SGE,0x0a4b3c
0a4b36  movb RL4,#0x0
0a4b38  movb [r6],RL4
0a4b3a  jmpr cc_UC,0x0a4b42
0a4b3c  LAB_0a4b3c: movb RL4,[r6]
0a4b3e  addb RL4,#0x1
0a4b40  movb [r6],RL4
0a4b42  LAB_0a4b42: mov r6,[r0+]
0a4b44  mov r8,[r0+]
0a4b46  mov r9,[r0+]
0a4b48  rets
*/

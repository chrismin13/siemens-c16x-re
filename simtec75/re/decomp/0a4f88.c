// mon_ped2_compare @ 0a4f88  (122 bytes)

/* WARNING: Removing unreachable block (ram,0x0a4fe4) */
/* Every 40 ms: compares the second pedal sensor as read by the ECU (0xCF13) with the value the
   monitoring chip sends (0xCF11). More than 0x73A52 (12 = 0.24 V) apart for 12 passes sets
   0xFD20.0, which makes the light limp mode. The questions and answers of the monitoring chip are
   checked in 099b88 */

void mon_ped2_compare(void)

{
  ushort uVar1;
  byte bVar2;
  
  v_mon_flow_cnt0 = v_mon_flow_cnt0 + '\x05';
  uVar1 = v_mon_faults_cpl & 1 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if ((bool)((byte)v_mon_faults_a & 1 ^ (byte)uVar1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((byte)~DAT_00cf12 != v_wdm_rx_byte) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  bVar2 = lib_absdiff_u8(DAT_00cf13,v_wdm_rx_byte);
  if (c_mon_ped2_tol < bVar2) {
    mon_cnt_inc(0xc1a2,0xc1a3,c_mon_qa_seq_step,c_mon_qa_seq_limit);
    if ((PSW & 0x40) != 0) {
      v_mon_faults_a = v_mon_faults_a | 1;
      v_mon_faults_cpl = v_mon_faults_cpl & 0xfffe;
    }
  }
  else {
    mon_cnt_dec(0xc1a2,0xc1a3);
  }
  v_mon_flow_cnt0 = v_mon_flow_cnt0 << 1;
  return;
}


/* ---- disassembly ----
0a4f88  movb RL1,#0x5
0a4f8a  addb 0xcf05,RL1
0a4f8e  bmovn 0xff10.0x6,0xfdfa.0x0
0a4f92  bcmp 0xfd20.0x0,0xff10.0x6
0a4f96  jmpr cc_NN,0x0a4f9c
0a4f98  bset 0xfd94.0x7
0a4f9a  bclr 0xfdfe.0xb
0a4f9c  LAB_0a4f9c: movb RL1,0xcf11
0a4fa0  movb RL2,0xcf12
0a4fa4  cplb RL2
0a4fa6  cmpb RL2,0xcf11
0a4faa  jmpr cc_EQ,0x0a4fb0
0a4fac  bset 0xfd94.0x7
0a4fae  bclr 0xfdfe.0xb
0a4fb0  LAB_0a4fb0: mov [-r0],r1
0a4fb2  movbz r12,0xcf13
0a4fb6  mov r1,[r0+]
0a4fb8  movbz r13,RL1
0a4fba  calls 0x0a4e82
0a4fbe  cmpb RL4,0x3a52
0a4fc2  jmpr cc_ULE,0x0a4fea
0a4fc4  mov r12,#0xc1a2
0a4fc8  mov r13,#0xc1a3
0a4fcc  movbz r14,0x3a03
0a4fd0  movbz r15,0x3a12
0a4fd4  calls 0x0a4f16
0a4fd8  jnb 0xff10.0x6,0x0a4ff6
0a4fdc  bset 0xfd20.0x0
0a4fde  bclr 0xfdfa.0x0
0a4fe0  jb 0xfd20.0x0,0x0a4ff6
0a4fe4  bset 0xfd94.0x7
0a4fe6  bclr 0xfdfe.0xb
0a4fe8  jmpr cc_UC,0x0a4ff6
0a4fea  LAB_0a4fea: mov r12,#0xc1a2
0a4fee  mov r13,#0xc1a3
0a4ff2  calls 0x0a4f50
0a4ff6  LAB_0a4ff6: movbz r1,0xcf05
0a4ffa  shl r1,#0x1
0a4ffc  movb 0xcf05,RL1
0a5000  rets
*/

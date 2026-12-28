// mon_limp_rpm_check @ 0a5460  (106 bytes)

/* WARNING: Removing unreachable block (ram,0x0a54ac) */
/* slot 2 (40 ms): if 0xFD5C.5 (limp rpm required) and mon rpm 0xC1E6 > 0x73A2F (55 = 1760 rpm) and
   any injector active (0xFDDE & 0xF), debounce step 0x73A11 (1) limit 0x73A20 (12) -> fault
   0xFD22.6 -> heavy reaction (sub-code 10) */

void mon_limp_rpm_check(void)

{
  ushort uVar1;
  
  v_mon_flow_cnt2 = v_mon_flow_cnt2 + '\x05';
  uVar1 = (v_mon_faults_cpl & 0x100) >> 8 ^ 1;
  PSW = PSW & 0xffbf | uVar1 << 6;
  if ((bool)((byte)((v_mon_faults_b & 0x40) >> 6) ^ (byte)uVar1)) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((((v_mon_enable & 0x20) == 0) || (v_mon_rpm <= c_mon_injcut_rpm_min)) ||
     ((v_inj_evt_flags & 0xf) == 0)) {
    mon_cnt_dec(0xc1c9,0xc1ca);
  }
  else {
    mon_cnt_inc(0xc1c9,0xc1ca,c_mon_limp_rpm_step,c_mon_limp_rpm_limit_deb);
    if ((PSW & 0x40) != 0) {
      v_mon_faults_b = v_mon_faults_b | 0x40;
      v_mon_faults_cpl = v_mon_faults_cpl & 0xfeff;
    }
  }
  v_mon_flow_cnt2 = v_mon_flow_cnt2 << 1;
  return;
}


/* ---- disassembly ----
0a5460  movb RL1,#0x5
0a5462  addb 0xcf07,RL1
0a5466  bmovn 0xff10.0x6,0xfdfa.0x8
0a546a  bcmp 0xfd22.0x6,0xff10.0x6
0a546e  jmpr cc_NN,0x0a5474
0a5470  bset 0xfd94.0x7
0a5472  bclr 0xfdfe.0xb
0a5474  LAB_0a5474: jnb 0xfd5c.0x5,0x0a54b2
0a5478  movb RL1,0xc1e6
0a547c  cmpb RL1,0x3a2f
0a5480  jmpr cc_ULE,0x0a54b2
0a5482  mov r12,0xfdde
0a5486  and r12,#0xf
0a548a  jmpr cc_EQ,0x0a54b2
0a548c  mov r12,#0xc1c9
0a5490  mov r13,#0xc1ca
0a5494  movbz r14,0x3a11
0a5498  movbz r15,0x3a20
0a549c  calls 0x0a4f16
0a54a0  jnb 0xff10.0x6,0x0a54be
0a54a4  bset 0xfd22.0x6
0a54a6  bclr 0xfdfa.0x8
0a54a8  jb 0xfd22.0x6,0x0a54be
0a54ac  bset 0xfd94.0x7
0a54ae  bclr 0xfdfe.0xb
0a54b0  jmpr cc_UC,0x0a54be
0a54b2  LAB_0a54b2: mov r12,#0xc1c9
0a54b6  mov r13,#0xc1ca
0a54ba  calls 0x0a4f50
0a54be  LAB_0a54be: movbz r1,0xcf07
0a54c2  shl r1,#0x1
0a54c4  movb 0xcf07,RL1
0a54c8  rets
*/

// sys_wdm_qa_cut_chk @ 0c78d2  (62 bytes)

/* checks synthetic overrun/cut condition (0xFD5A.0, rpm > 0x70279, cut mask 0xCAA6); debounces
   0xCAB6 (0x700CC/700D2) -> sets v_mon_enable.3 */

void sys_wdm_qa_cut_chk(void)

{
  if ((((v_wdm_qa_flags & 1) == 0) || (v_wdm_qa_rpm <= c_wdm_qa_limp_rpm)) ||
     ((v_wdm_qa_inj_mask & 0xf) == 0)) {
    sys_wdm_qa_deb_dec(0xcab6,0);
  }
  else {
    sys_wdm_qa_deb_inc(0xcab6,0,c_wdm_qa_tq_step._1_1_,c_wdm_qa_tq_limit._1_1_);
    if ((PSW & 0x40) != 0) {
      v_mon_enable = v_mon_enable | 8;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0c78d2  jnb 0xfd5a.0x0,0x0c7904
0c78d6  movb RL1,0xcaa5
0c78da  cmpb RL1,0x279
0c78de  jmpr cc_ULE,0x0c7904
0c78e0  movb RL2,0xcaa6
0c78e4  andb RL2,#0xf
0c78e8  jmpr cc_EQ,0x0c7904
0c78ea  mov r12,#0xcab6
0c78ee  mov r13,#0x0
0c78f0  movbz r14,0xcc
0c78f4  movbz r15,0xd2
0c78f8  calls 0x0c7362
0c78fc  jnb 0xff10.0x6,0x0c790e
0c7900  bset 0xfd5c.0x3
0c7902  rets
0c7904  LAB_0c7904: mov r12,#0xcab6
0c7908  mov r13,#0x0
0c790a  calls 0x0c7380
0c790e  LAB_0c790e: rets
*/

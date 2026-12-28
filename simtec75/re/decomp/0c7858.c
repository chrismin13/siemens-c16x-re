// sys_wdm_qa_tq_cmp @ 0c7858  (122 bytes)

/* compares synthetic actual 0xCAAB vs permitted 0xE132.hi against 2D tolerance 0x7810A; debounces
   0xCAB5 (0x700CB/700D1) -> sets v_mon_enable.2 */

void sys_wdm_qa_tq_cmp(void)

{
  byte bVar1;
  
  if ((v_misf_map_flags & 0x8000) != 0) {
    bVar1 = lib_sub_sat_u8(v_wdm_qa_act_tq,v_wdm_qa_perm_f._1_1_);
    DAT_00cab3 = bVar1;
    lib_axis_set_a_u8(0x11e,0x1d,v_wdm_qa_rpm);
    lib_axis_set_b_u8(0x123,0x1d,v_wdm_qa_perm_f._1_1_);
    DAT_00cab4 = lib_split2d_u8(0x10a,0x1e);
    if (DAT_00cab4 < bVar1) {
      sys_wdm_qa_deb_inc(0xcab5,0,(undefined1)c_wdm_qa_tq_step,(undefined1)c_wdm_qa_tq_limit);
      if ((PSW & 0x40) != 0) {
        v_mon_enable = v_mon_enable | 4;
      }
    }
    else {
      sys_wdm_qa_deb_dec(0xcab5,0);
    }
  }
  return;
}


/* ---- disassembly ----
0c7858  mov [-r0],r7
0c785a  mov [-r0],r6
0c785c  jnb 0xfd58.0xf,0x0c78cc
0c7860  movbz r12,0xcaab
0c7864  movbz r13,0xe133
0c7868  calls 0x0a4e94
0c786c  movb RL6,RL4
0c786e  movb 0xcab3,RL6
0c7872  mov r12,#0x11e
0c7876  mov r13,#0x1d
0c787a  movbz r14,0xcaa5
0c787e  calls 0x0a3002
0c7882  mov r12,#0x123
0c7886  mov r13,#0x1d
0c788a  movbz r14,0xe133
0c788e  calls 0x0a3058
0c7892  mov r12,#0x10a
0c7896  mov r13,#0x1e
0c789a  calls 0x0a31d8
0c789e  movb RL7,RL4
0c78a0  movb 0xcab4,RL7
0c78a4  cmpb RL6,RL7
0c78a6  jmpr cc_ULE,0x0c78c2
0c78a8  mov r12,#0xcab5
0c78ac  mov r13,#0x0
0c78ae  movbz r14,0xcb
0c78b2  movbz r15,0xd1
0c78b6  calls 0x0c7362
0c78ba  jnb 0xff10.0x6,0x0c78cc
0c78be  bset 0xfd5c.0x2
0c78c0  jmpr cc_UC,0x0c78cc
0c78c2  LAB_0c78c2: mov r12,#0xcab5
0c78c6  mov r13,#0x0
0c78c8  calls 0x0c7380
0c78cc  LAB_0c78cc: mov r6,[r0+]
0c78ce  mov r7,[r0+]
0c78d0  rets
*/

// lam_enrich_hold @ 0da5be  (98 bytes)

/* CORRECTS lam_enrich_hold in 12_0d6.tsv: task 0x8A (100 ms): maximum open-loop timeout (NOT a
   post-enrichment hold); while upstream O2 is lean (+0x68.2==1), rear O2 < 0x70864 (703 mV), and
   any of 0xFDC2.10/.14 or 0xFD7A.11 is set, counts 0xCC0C down from 100 (10.0 s) to 0, at which
   point 0da456 forces closed loop 0xFD80.8 = 1 */

void lam_enrich_hold(void)

{
  if ((((*(ushort *)((uint3)(v_lam_obj_ptr + 0x68U & 0x3fff) + 0x70000) & 4) == 0) ||
      (c_lam_ol_timeout_o2dn_max <= *(ushort *)((uint3)(v_lam_obj_ptr + 0x98U & 0x3fff) + 0x70000)))
     || (((DAT_00fd7a & 0x800) == 0 &&
         (((v_eng_flags2 & 0x4000) == 0 && ((v_eng_flags2 & 0x400) == 0)))))) {
    v_lam_hold_cnt = -1;
    v_eng_fc_flags = v_eng_fc_flags & 0xf7ff;
  }
  else {
    if ((v_eng_fc_flags & 0x800) == 0) {
      if ((v_eng_flags2 & 0x400) != 0) {
        v_lam_hold_cnt = c_lam_ol_timeout_fl;
      }
      if ((v_eng_flags2 & 0x4000) != 0) {
        v_lam_hold_cnt = c_lam_ol_timeout_comp;
      }
      if ((DAT_00fd7a & 0x800) != 0) {
        v_lam_hold_cnt = c_lam_ol_timeout_cathot;
      }
      v_eng_fc_flags = v_eng_fc_flags | 0x800;
      return;
    }
    if (v_lam_hold_cnt != '\0') {
      v_lam_hold_cnt = v_lam_hold_cnt + -1;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0da5be  mov r12,0xf5ec
0da5c2  mov r13,[r12+#0x68]
0da5c6  jnb r13.0x2,0x0da618
0da5ca  mov r13,[r12+#0x98]
0da5ce  cmp r13,0x864
0da5d2  jmpr cc_NC,0x0da618
0da5d4  jb 0xfd7a.0xb,0x0da5e0
0da5d8  jb 0xfdc2.0xe,0x0da5e0
0da5dc  jnb 0xfdc2.0xa,0x0da618
0da5e0  LAB_0da5e0: jnb 0xfd80.0xb,0x0da5f0
0da5e4  movb RL1,0xcc0c
0da5e8  jmpr cc_EQ,0x0da61e
0da5ea  addb 0xcc0c,0xff1e
0da5ee  rets
0da5f0  LAB_0da5f0: jnb 0xfdc2.0xa,0x0da5fc
0da5f4  movb RL1,0x325
0da5f8  movb 0xcc0c,RL1
0da5fc  LAB_0da5fc: jnb 0xfdc2.0xe,0x0da608
0da600  movb RL1,0x323
0da604  movb 0xcc0c,RL1
0da608  LAB_0da608: jnb 0xfd7a.0xb,0x0da614
0da60c  movb RL1,0x324
0da610  movb 0xcc0c,RL1
0da614  LAB_0da614: bset 0xfd80.0xb
0da616  rets
0da618  LAB_0da618: movb 0xcc0c,0xff1e
0da61c  bclr 0xfd80.0xb
0da61e  LAB_0da61e: rets
*/

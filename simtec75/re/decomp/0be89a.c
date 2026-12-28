// cam_fault_flags_merge @ 0be89a  (112 bytes)

/* merge solenoid and mechanical cam fault flags into v_cam_flags (FD50.1/.2/.3) */

void cam_fault_flags_merge(void)

{
  if ((v_flt_active_50 & 0x4000) == 0) {
    v_cam_flags = v_cam_flags & 0xfff7;
  }
  else {
    v_cam_flags = v_cam_flags | 8;
  }
  if ((v_flt_active_50 & 0x8000) == 0) {
    v_cam_flags = v_cam_flags & 0xfffb;
  }
  else {
    v_cam_flags = v_cam_flags | 4;
  }
  if ((((((((v_flt_present_bits & 2) == 0) && ((v_cam_flags & 0x100) == 0)) && (DAT_00d4de == '\0'))
        && (((DAT_00d612 == '\0' && (DAT_00d4df == '\0')) &&
            ((DAT_00d614 == '\0' || (c_cam_ex_flt_merge_en_a != '\0')))))) &&
       ((DAT_00d615 == '\0' || (c_cam_ex_flt_merge_en_b != '\0')))) &&
      ((DAT_00d4f7 == '\0' &&
       (((DAT_00d62b == '\0' && ((v_flt_active_50 & 0x8000) == 0)) &&
        ((v_flt_active_50 & 0x4000) == 0)))))) && ((DAT_00fd82 & 8) == 0)) {
    v_cam_flags = v_cam_flags & 0xfffd;
    return;
  }
  v_cam_flags = v_cam_flags | 2;
  return;
}


/* ---- disassembly ----
0be89a  jnb 0xfda8.0xe,0x0be8a2
0be89e  bset 0xfd50.0x3
0be8a0  jmpr cc_UC,0x0be8a4
0be8a2  LAB_0be8a2: bclr 0xfd50.0x3
0be8a4  LAB_0be8a4: jnb 0xfda8.0xf,0x0be8ac
0be8a8  bset 0xfd50.0x2
0be8aa  jmpr cc_UC,0x0be8ae
0be8ac  LAB_0be8ac: bclr 0xfd50.0x2
0be8ae  LAB_0be8ae: jb 0xfd9e.0x1,0x0be902
0be8b2  jb 0xfd50.0x8,0x0be902
0be8b6  movb RL1,0xd4de
0be8ba  cmpb RL1,#0x0
0be8bc  jmpr cc_NE,0x0be902
0be8be  movb RL2,0xd612
0be8c2  cmpb RL2,#0x0
0be8c4  jmpr cc_NE,0x0be902
0be8c6  movb RL3,0xd4df
0be8ca  cmpb RL3,#0x0
0be8cc  jmpr cc_NE,0x0be902
0be8ce  movb RL4,0xd614
0be8d2  cmpb RL4,#0x0
0be8d4  jmpr cc_EQ,0x0be8dc
0be8d6  movb RL5,0x46a
0be8da  jmpr cc_EQ,0x0be902
0be8dc  LAB_0be8dc: movb RL1,0xd615
0be8e0  cmpb RL1,#0x0
0be8e2  jmpr cc_EQ,0x0be8ea
0be8e4  movb RL2,0x46e
0be8e8  jmpr cc_EQ,0x0be902
0be8ea  LAB_0be8ea: movb RL1,0xd4f7
0be8ee  jmpr cc_NE,0x0be902
0be8f0  movb RL2,0xd62b
0be8f4  jmpr cc_NE,0x0be902
0be8f6  jb 0xfda8.0xf,0x0be902
0be8fa  jb 0xfda8.0xe,0x0be902
0be8fe  jnb 0xfd82.0x3,0x0be906
0be902  LAB_0be902: bset 0xfd50.0x1
0be904  rets
0be906  LAB_0be906: bclr 0xfd50.0x1
0be908  rets
*/

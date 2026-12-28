// tq_antijerk_enable @ 0d2758  (332 bytes)

/* anti-jerk permission (800 < rpm < 6500, not idle CL) and trigger thresholds; see notes/20 */

void tq_antijerk_enable(void)

{
  bool bVar1;
  ushort uVar2;
  short sVar3;
  short sVar4;
  
  if ((v_eng_flags & 1) == 0) {
    uVar2 = v_tq_flags & 0x2000;
    if (((((c_antijerk_dis_eng == '\0') && ((v_drv_flags & 0x2000) == 0)) ||
         ((v_tq_interv_flags & 2) != 0)) ||
        (((v_tq_interv_flags & 0x100) != 0 || ((v_cyl_cut_flags & 2) != 0)))) ||
       ((c_antijerk_easytronic == '\0' && ((v_start_gear_flags & 0x80) != 0)))) {
      v_tq_flags = v_tq_flags | 0x2000;
    }
    else {
      v_tq_flags = v_tq_flags & 0xdfff;
    }
    if (((v_trans_mode == '\x02') && ((DAT_00fd2e & 0x2000) != 0)) &&
       (c_antijerk_inhibit_m2 != '\0')) {
      v_tq_flags = v_tq_flags | 0x4000;
    }
    else {
      v_tq_flags = v_tq_flags & 0xbfff;
    }
    if ((uVar2 == 0) || ((v_tq_flags & 0x2000) != 0)) {
      v_tq_flags = v_tq_flags & 0xf7ff;
    }
    else {
      DAT_00cba4 = c_antijerk_restart_cnt;
      v_tq_flags = v_tq_flags | 0x800;
    }
    if (DAT_00cba4 == '\0') {
      if (((c_antijerk_variant == '\x01') || (c_antijerk_variant == '\x03')) ||
         (c_antijerk_variant == '\x04')) {
        bVar1 = true;
      }
      else {
        bVar1 = false;
      }
      if (((((v_tq_flags & 0x4000) == 0) && ((v_tq_flags & 0x2000) == 0)) &&
          (((v_idle_cl_flags & 4) == 0 &&
           ((v_rpm < c_antijerk_rpm_max && (c_antijerk_rpm_min < v_rpm)))))) && (bVar1)) {
        v_tq_flags = v_tq_flags | 0x1000;
      }
      else {
        v_tq_flags = v_tq_flags & 0xefff;
      }
    }
    else {
      DAT_00cba4 = DAT_00cba4 + -1;
    }
    if (((v_tq_flags & 0x8000) == 0) && ((v_tq_flags & 0x1000) != 0)) {
      if ((v_tq_flags & 0x400) == 0) {
        if ((v_start_gear_flags & 0x80) == 0) {
          lib_axis_set_a_u8(0x317,0x1d,v_gear_copy_a);
          sVar3 = lib_split1d_step_u16(0x2546,0x1f);
          sVar4 = lib_split1d_step_u16(0x2566,0x1f);
        }
        else {
          lib_axis_set_a_u8(0x30e,0x1d,v_gear_copy_b);
          sVar3 = lib_split1d_step_u16(0x2536,0x1f);
          sVar4 = lib_split1d_step_u16(0x2556,0x1f);
        }
        if ((v_antijerk_osc < sVar3) || (sVar4 < v_antijerk_osc)) {
          DAT_00f626 = (ushort)c_antijerk_hold_100ms;
          v_tq_flags = v_tq_flags | 0x400;
        }
      }
    }
    else {
      DAT_00f626 = 0;
      v_tq_flags = v_tq_flags & 0x7bff;
    }
  }
  else {
    v_tq_flags = v_tq_flags | 0x2000;
    DAT_00cba4 = c_antijerk_restart_cnt;
  }
  return;
}


/* ---- disassembly ----
0d2758  mov [-r0],r9
0d275a  mov [-r0],r8
0d275c  jnb 0xfdbe.0x0,0x0d2764
0d2760  jmpa cc_UC,0x0d2894
0d2764  LAB_0d2764: movb RL1,#0x0
0d2766  bmov r1.0x0,0xfd70.0xd
0d276a  movb RL2,0x460
0d276e  jmpr cc_NE,0x0d2774
0d2770  jnb 0xfd40.0xd,0x0d278a
0d2774  LAB_0d2774: jb 0xfd72.0x1,0x0d278a
0d2778  jb 0xfd72.0x8,0x0d278a
0d277c  jb 0xfd4c.0x1,0x0d278a
0d2780  movb RL2,0x45f
0d2784  jmpr cc_NE,0x0d278e
0d2786  jnb 0xfdc4.0x7,0x0d278e
0d278a  LAB_0d278a: bset 0xfd70.0xd
0d278c  jmpr cc_UC,0x0d2790
0d278e  LAB_0d278e: bclr 0xfd70.0xd
0d2790  LAB_0d2790: movb RL2,0xcbba
0d2794  cmpb RL2,#0x2
0d2796  jmpr cc_NE,0x0d27a6
0d2798  jnb 0xfd2e.0xd,0x0d27a6
0d279c  movb RL3,0x461
0d27a0  jmpr cc_EQ,0x0d27a6
0d27a2  bset 0xfd70.0xe
0d27a4  jmpr cc_UC,0x0d27a8
0d27a6  LAB_0d27a6: bclr 0xfd70.0xe
0d27a8  LAB_0d27a8: cmpb RL1,#0x0
0d27aa  jmpr cc_EQ,0x0d27bc
0d27ac  jb 0xfd70.0xd,0x0d27bc
0d27b0  movb RL1,0x337
0d27b4  movb 0xcba4,RL1
0d27b8  bset 0xfd70.0xb
0d27ba  jmpr cc_UC,0x0d27be
0d27bc  LAB_0d27bc: bclr 0xfd70.0xb
0d27be  LAB_0d27be: movb RL1,0xcba4
0d27c2  jmpr cc_EQ,0x0d27ca
0d27c4  addb 0xcba4,0xff1e
0d27c8  jmpr cc_UC,0x0d2806
0d27ca  LAB_0d27ca: movb RL1,0x243
0d27ce  cmpb RL1,#0x1
0d27d0  jmpr cc_EQ,0x0d27da
0d27d2  cmpb RL1,#0x3
0d27d4  jmpr cc_EQ,0x0d27da
0d27d6  cmpb RL1,#0x4
0d27d8  jmpr cc_NE,0x0d27de
0d27da  LAB_0d27da: movb RL1,#0x1
0d27dc  jmpr cc_UC,0x0d27e0
0d27de  LAB_0d27de: movb RL1,#0x0
0d27e0  LAB_0d27e0: jb 0xfd70.0xe,0x0d2804
0d27e4  jb 0xfd70.0xd,0x0d2804
0d27e8  jb 0xfd4e.0x2,0x0d2804
0d27ec  mov r8,0xe15a
0d27f0  cmp r8,0x69a
0d27f4  jmpr cc_NC,0x0d2804
0d27f6  cmp r8,0x69c
0d27fa  jmpr cc_ULE,0x0d2804
0d27fc  cmpb RL1,#0x0
0d27fe  jmpr cc_EQ,0x0d2804
0d2800  bset 0xfd70.0xc
0d2802  jmpr cc_UC,0x0d2806
0d2804  LAB_0d2804: bclr 0xfd70.0xc
0d2806  LAB_0d2806: jb 0xfd70.0xf,0x0d280e
0d280a  jb 0xfd70.0xc,0x0d281a
0d280e  LAB_0d280e: bclr 0xfd70.0xa
0d2810  mov 0xf626,0xff1c
0d2814  bclr 0xfd70.0xf
0d2816  jmpa cc_UC,0x0d289e
0d281a  LAB_0d281a: jb 0xfd70.0xa,0x0d289e
0d281e  jnb 0xfdc4.0x7,0x0d2850
0d2822  mov r12,#0x30e
0d2826  mov r13,#0x1d
0d282a  movbz r14,0xcbc3
0d282e  calls 0x0a3002
0d2832  mov r12,#0x2536
0d2836  mov r13,#0x1f
0d283a  calls 0x0a3364
0d283e  mov r9,r4
0d2840  mov r12,#0x2556
0d2844  mov r13,#0x1f
0d2848  calls 0x0a3364
0d284c  mov r8,r4
0d284e  jmpr cc_UC,0x0d287c
0d2850  LAB_0d2850: mov r12,#0x317
0d2854  mov r13,#0x1d
0d2858  movbz r14,0xcbc2
0d285c  calls 0x0a3002
0d2860  mov r12,#0x2546
0d2864  mov r13,#0x1f
0d2868  calls 0x0a3364
0d286c  mov r9,r4
0d286e  mov r12,#0x2566
0d2872  mov r13,#0x1f
0d2876  calls 0x0a3364
0d287a  mov r8,r4
0d287c  LAB_0d287c: cmp r9,0xe5fc
0d2880  jmpr cc_SGT,0x0d2888
0d2882  cmp r8,0xe5fc
0d2886  jmpr cc_SGE,0x0d289e
0d2888  LAB_0d2888: movbz r8,0x2d6
0d288c  mov 0xf626,r8
0d2890  bset 0xfd70.0xa
0d2892  jmpr cc_UC,0x0d289e
0d2894  LAB_0d2894: bset 0xfd70.0xd
0d2896  movb RL1,0x337
0d289a  movb 0xcba4,RL1
0d289e  LAB_0d289e: mov r8,[r0+]
0d28a0  mov r9,[r0+]
0d28a2  rets
*/

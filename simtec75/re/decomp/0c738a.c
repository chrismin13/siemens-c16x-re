// sys_wdm_qa_load_vec @ 0c738a  (396 bytes)

/* unpacks Level-3 watchdog Q/A test vector indexed by 0xCF0E from cal arrays (0x74AEC..0x7E5DA)
   into working vars 0xCA9F..CAB6, 0xE118..E132, 0xFD5A, v_mon_enable */

void sys_wdm_qa_load_vec(void)

{
  bool bVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar3 = (ushort)v_wdm_qa_group;
  DAT_00caa9 = 0;
  v_wdm_qa_perm_raw = 0;
  v_wdm_qa_act_tq = 0;
  v_wdm_qa_tq_deb = *(undefined1 *)((uint3)(uVar3 + 0xaec) + 0x74000);
  v_wdm_qa_cut_deb = *(undefined1 *)((uint3)(uVar3 + 0xaf6) + 0x74000);
  v_wdm_qa_cruise = *(undefined1 *)((uint3)(uVar3 + 0xd70) + 0x74000);
  uVar4 = 0;
  do {
    (&v_wdm_qa_spark)[uVar4] = *(undefined1 *)((uint3)(uVar3 + 0xe0f) + 0x74000);
    bVar1 = (short)uVar4 < 3;
    uVar4 = uVar4 + 1;
  } while (bVar1);
  v_wdm_qa_ign_corr = *(undefined1 *)((uint3)(uVar3 + 0x250c & 0x3fff) + 0x7c000);
  sVar2 = uVar3 * 2;
  v_wdm_qa_cut_mask_a = *(undefined2 *)((uint3)(sVar2 + 0x2fa) + 0x78000);
  v_wdm_qa_cut_mask_b = *(undefined2 *)((uint3)(sVar2 + 0x30e) + 0x78000);
  v_wdm_qa_load = *(undefined1 *)((uint3)(uVar3 + 0x1077) + 0x74000);
  v_wdm_qa_rpm = *(undefined1 *)((uint3)(uVar3 + 0x108e) + 0x74000);
  v_wdm_qa_pedal = *(undefined1 *)((uint3)(uVar3 + 0x1125) + 0x74000);
  v_wdm_qa_hold = *(undefined1 *)((uint3)(uVar3 + 0x1167) + 0x74000);
  v_wdm_qa_idle_tq =
       *(undefined2 *)((uint3)((short)&c_flt_rec_p0704_2576 + sVar2 & 0x3fff) + 0x7c000);
  v_wdm_qa_loss_tq = *(undefined2 *)((uint3)(sVar2 + 0x258aU & 0x3fff) + 0x7c000);
  v_wdm_qa_max_tq =
       *(undefined2 *)((uint3)((short)&c_flt_rec_p0443_259e + sVar2 & 0x3fff) + 0x7c000);
  v_wdm_qa_min_tq = *(undefined2 *)((uint3)(sVar2 + 0x25b2U & 0x3fff) + 0x7c000);
  v_wdm_qa_ext_tq =
       *(undefined2 *)((uint3)((short)&c_flt_rec_p0335_25c6 + sVar2 & 0x3fff) + 0x7c000);
  v_wdm_qa_perm_f._1_1_ = *(undefined1 *)((uint3)(uVar3 + 0x11bd) + 0x74000);
  v_wdm_qa_perm_f._0_1_ = 0;
  v_wdm_qa_floor_tq = *(undefined2 *)((uint3)(sVar2 + 0x25daU & 0x3fff) + 0x7c000);
  v_wdm_qa_segs_a = *(undefined2 *)((uint3)(sVar2 + 0x262) + 0x78000);
  v_wdm_qa_segs_b = *(undefined2 *)((uint3)(sVar2 + 0x276) + 0x78000);
  v_wdm_qa_inj_mask = *(undefined1 *)((uint3)(uVar3 + 0x111b) + 0x74000);
  v_wdm_qa_flag_word = *(ushort *)((uint3)(sVar2 + 0x32e) + 0x78000);
  v_wdm_qa_status = *(ushort *)((uint3)(sVar2 + 0x342) + 0x78000);
  v_misf_map_flags = v_misf_map_flags & 0x7fff | v_wdm_qa_flag_word << 0xf;
  v_wdm_qa_flags =
       (v_wdm_qa_flag_word & 2) >> 1 | ((v_wdm_qa_flag_word & 4) >> 2) << 1 |
       ((v_wdm_qa_flag_word & 8) >> 3) << 2 | ((v_wdm_qa_flag_word & 0x10) >> 4) << 3 |
       ((v_wdm_qa_flag_word & 0x20) >> 5) << 4 | ((v_wdm_qa_flag_word & 0x40) >> 6) << 5 |
       ((v_wdm_qa_flag_word & 0x80) >> 7) << 6 | ((v_wdm_qa_flag_word & 0x100) >> 8) << 7 |
       ((v_wdm_qa_flag_word & 0x200) >> 9) << 8 | ((v_wdm_qa_flag_word & 0x400) >> 10) << 9 |
       ((v_wdm_qa_flag_word & 0x800) >> 0xb) << 10 | ((v_wdm_qa_status & 0x20) >> 5) << 0xb |
       ((v_wdm_qa_status & 0x40) >> 6) << 0xc | ((v_wdm_qa_status & 0x80) >> 7) << 0xd |
       ((v_wdm_qa_status & 0x400) >> 10) << 0xe | ((v_wdm_qa_status & 0x800) >> 0xb) << 0xf;
  v_mon_enable = v_mon_enable & 0xfff0 | (v_wdm_qa_status & 0x1000) >> 0xc |
                 ((v_wdm_qa_status & 0x2000) >> 0xd) << 1 | ((v_wdm_qa_status & 0x4000) >> 0xe) << 2
                 | (v_wdm_qa_status >> 0xf) << 3;
  return;
}


/* ---- disassembly ----
0c738a  movbz r12,0xcf0e
0c738e  movb 0xcaa9,0xff1c
0c7392  movb 0xcaa8,0xff1c
0c7396  movb 0xcaab,0xff1c
0c739a  extp 0x1d, #0x1
0c739e  movb RL1,[r12+#0xaec]
0c73a2  movb 0xcab5,RL1
0c73a6  extp 0x1d, #0x1
0c73aa  movb RL2,[r12+#0xaf6]
0c73ae  movb 0xcab6,RL2
0c73b2  extp 0x1d, #0x1
0c73b6  movb RL3,[r12+#0xd70]
0c73ba  movb 0xca9f,RL3
0c73be  mov r13,#0x0
0c73c0  LAB_0c73c0: extp 0x1d, #0x1
0c73c4  movb RL1,[r12+#0xe0f]
0c73c8  movb [r13+#0xcaa0],RL1
0c73cc  cmpi1 r13,#0x3
0c73ce  jmpr cc_SLT,0x0c73c0
0c73d0  extp 0x1f, #0x1
0c73d4  movb RL1,[r12+#0x250c]
0c73d8  movb 0xcaa4,RL1
0c73dc  mov r14,r12
0c73de  shl r14,#0x1
0c73e0  extp 0x1e, #0x1
0c73e4  mov r13,[r14+#0x2fa]
0c73e8  mov 0xe118,r13
0c73ec  extp 0x1e, #0x1
0c73f0  mov r15,[r14+#0x30e]
0c73f4  mov 0xe11a,r15
0c73f8  extp 0x1d, #0x1
0c73fc  movb RL2,[r12+#0x1077]
0c7400  movb 0xe11c,RL2
0c7404  extp 0x1d, #0x1
0c7408  movb RL3,[r12+#0x108e]
0c740c  movb 0xcaa5,RL3
0c7410  extp 0x1d, #0x1
0c7414  movb RL4,[r12+#0x1125]
0c7418  movb 0xcaa7,RL4
0c741c  extp 0x1d, #0x1
0c7420  movb RL5,[r12+#0x1167]
0c7424  movb 0xcaaa,RL5
0c7428  extp 0x1f, #0x1
0c742c  mov r10,[r14+#0x2576]
0c7430  mov 0xe124,r10
0c7434  extp 0x1f, #0x1
0c7438  mov r11,[r14+#0x258a]
0c743c  mov 0xe11e,r11
0c7440  extp 0x1f, #0x1
0c7444  mov r13,[r14+#0x259e]
0c7448  mov 0xe122,r13
0c744c  extp 0x1f, #0x1
0c7450  mov r13,[r14+#0x25b2]
0c7454  mov 0xe120,r13
0c7458  extp 0x1f, #0x1
0c745c  mov r13,[r14+#0x25c6]
0c7460  mov 0xe126,r13
0c7464  extp 0x1d, #0x1
0c7468  movb RL1,[r12+#0x11bd]
0c746c  movb 0xe133,RL1
0c7470  movb 0xe132,0xff1c
0c7474  extp 0x1f, #0x1
0c7478  mov r13,[r14+#0x25da]
0c747c  mov 0xe128,r13
0c7480  extp 0x1e, #0x1
0c7484  mov r13,[r14+#0x262]
0c7488  mov 0xe12a,r13
0c748c  extp 0x1e, #0x1
0c7490  mov r13,[r14+#0x276]
0c7494  mov 0xe12c,r13
0c7498  extp 0x1d, #0x1
0c749c  movb RL1,[r12+#0x111b]
0c74a0  movb 0xcaa6,RL1
0c74a4  extp 0x1e, #0x1
0c74a8  mov r12,[r14+#0x32e]
0c74ac  mov r13,r12
0c74ae  mov 0xe12e,r13
0c74b2  extp 0x1e, #0x1
0c74b6  mov r15,[r14+#0x342]
0c74ba  mov r12,r15
0c74bc  mov 0xe130,r12
0c74c0  bmov 0xfd58.0xf,r13.0x0
0c74c4  bmov 0xfd5a.0x0,r13.0x1
0c74c8  bmov 0xfd5a.0x1,r13.0x2
0c74cc  bmov 0xfd5a.0x2,r13.0x3
0c74d0  bmov 0xfd5a.0x3,r13.0x4
0c74d4  bmov 0xfd5a.0x4,r13.0x5
0c74d8  bmov 0xfd5a.0x5,r13.0x6
0c74dc  bmov 0xfd5a.0x6,r13.0x7
0c74e0  bmov 0xfd5a.0x7,r13.0x8
0c74e4  bmov 0xfd5a.0x8,r13.0x9
0c74e8  bmov 0xfd5a.0x9,r13.0xa
0c74ec  bmov 0xfd5a.0xa,r13.0xb
0c74f0  bmov 0xfd5a.0xb,r12.0x5
0c74f4  bmov 0xfd5a.0xc,r12.0x6
0c74f8  bmov 0xfd5a.0xd,r12.0x7
0c74fc  bmov 0xfd5a.0xe,r12.0xa
0c7500  bmov 0xfd5a.0xf,r12.0xb
0c7504  bmov 0xfd5c.0x0,r12.0xc
0c7508  bmov 0xfd5c.0x1,r12.0xd
0c750c  bmov 0xfd5c.0x2,r12.0xe
0c7510  bmov 0xfd5c.0x3,r12.0xf
0c7514  rets
*/

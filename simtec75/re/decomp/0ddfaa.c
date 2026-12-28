// nvm_load_grp_e3d8 @ 0ddfaa  (416 bytes)

/* loads from the learned-values block at ECU start (and as reset to defaults when the group bit is
   set): misfire statistics (peaks 0xE10A..0xE110, per cylinder 0xE3D8[4] peak and 0xE3E0[4] total),
   overspeed record (0xE1A0 highest revs, 0xCAE5 events, 0xE1A2 time) and highest O2-sensor and
   catalyst monitor counts (0xCAF7, 0xCAF9..FC); all 0 if 0xE778.9 */

void nvm_load_grp_e3d8(void)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  
  if ((v_nvm_reset_mask_b & 0x200) != 0) {
    sVar3 = 0;
    do {
      *(undefined2 *)((int3)&v_misf_cyl_peak + (uint3)(ushort)(sVar3 << 1)) = 0;
      *(undefined2 *)((int3)&v_misf_cyl_total + (uint3)(ushort)(sVar3 << 1)) = 0;
      bVar1 = sVar3 < 3;
      sVar3 = sVar3 + 1;
    } while (bVar1);
    v_misf_cat_peak_dc = 0;
    v_misf_cat_peak_nvm = 0;
    v_misf_emiss_peak_dc = 0;
    v_misf_emiss_peak_nvm = 0;
    v_revlim_peak_rpm = 0;
    v_revlim_ovr_events = 0;
    v_revlim_ovr_ticks = 0;
    v_lam_mon_peak_f5a2 = 0;
    v_lam_mon_peak_f5a3 = 0;
    v_lam_mon_peak_f58a = 0;
    v_lam_mon_peak_f58b = 0;
    v_lam_mon_peak_f5cc = 0;
    return;
  }
  sVar3 = 0;
  do {
    sVar2 = v_nvm_blk_base + sVar3 * 2;
    *(undefined2 *)((int3)&v_misf_cyl_peak + (uint3)(ushort)(sVar3 << 1)) =
         *(undefined2 *)(sVar2 + 0x4ce);
    *(undefined2 *)((int3)&v_misf_cyl_total + (uint3)(ushort)(sVar3 << 1)) =
         *(undefined2 *)(sVar2 + 0x4d6);
    bVar1 = sVar3 < 3;
    sVar3 = sVar3 + 1;
  } while (bVar1);
  v_misf_cat_peak_dc = *(undefined2 *)(v_nvm_blk_base + 0x4c6);
  v_misf_cat_peak_nvm = *(undefined2 *)(v_nvm_blk_base + 0x4c8);
  v_misf_emiss_peak_dc = *(undefined2 *)(v_nvm_blk_base + 0x4ca);
  v_misf_emiss_peak_nvm = *(undefined2 *)(v_nvm_blk_base + 0x4cc);
  v_revlim_peak_rpm = *(undefined2 *)(v_nvm_blk_base + 0x4de);
  v_revlim_ovr_events =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4e0) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb1f < v_nvm_blk_base)) * 0x10000);
  v_revlim_ovr_ticks = *(undefined2 *)(v_nvm_blk_base + 0x4e2);
  v_lam_mon_peak_f5a2 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4e8) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb17 < v_nvm_blk_base)) * 0x10000);
  v_lam_mon_peak_f5a3 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4e9) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb16 < v_nvm_blk_base)) * 0x10000);
  v_lam_mon_peak_f58a =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4ea) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb15 < v_nvm_blk_base)) * 0x10000);
  v_lam_mon_peak_f58b =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4eb) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb14 < v_nvm_blk_base)) * 0x10000);
  v_lam_mon_peak_f5cc =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x4ec) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb13 < v_nvm_blk_base)) * 0x10000);
  return;
}


/* ---- disassembly ----
0ddfaa  mov r12,0xe778
0ddfae  jnb r12.0x9,0x0ddfb6
0ddfb2  jmpa cc_UC,0x0de104
0ddfb6  LAB_0ddfb6: mov r12,#0x0
0ddfb8  LAB_0ddfb8: mov r13,r12
0ddfba  mov r14,r13
0ddfbc  ashr r14,#0xf
0ddfbe  add r13,r13
0ddfc0  addc r14,r14
0ddfc2  mov r1,r13
0ddfc4  mov r2,r14
0ddfc6  mov r13,0xe76e
0ddfca  mov r14,0xe770
0ddfce  add r13,r1
0ddfd0  addc r14,r2
0ddfd2  mov r1,r13
0ddfd4  mov r2,r14
0ddfd6  add r1,#0x4ce
0ddfda  addc r2,#0x0
0ddfdc  exts r2, #0x1
0ddfde  mov r1,[r1]
0ddfe0  mov r15,r12
0ddfe2  shl r15,#0x1
0ddfe4  mov [r15+#0xe3d8],r1
0ddfe8  add r13,#0x4d6
0ddfec  addc r14,#0x0
0ddfee  exts r14, #0x1
0ddff0  mov r13,[r13]
0ddff2  mov [r15+#0xe3e0],r13
0ddff6  cmpi1 r12,#0x3
0ddff8  jmpr cc_SLT,0x0ddfb8
0ddffa  mov r12,0xe76e
0ddffe  mov r13,0xe770
0de002  add r12,#0x4c6
0de006  addc r13,#0x0
0de008  exts r13, #0x1
0de00a  mov r12,[r12]
0de00c  mov 0xe10a,r12
0de010  mov r13,0xe76e
0de014  mov r14,0xe770
0de018  add r13,#0x4c8
0de01c  addc r14,#0x0
0de01e  exts r14, #0x1
0de020  mov r13,[r13]
0de022  mov 0xe10e,r13
0de026  mov r14,0xe76e
0de02a  mov r15,0xe770
0de02e  add r14,#0x4ca
0de032  addc r15,#0x0
0de034  exts r15, #0x1
0de036  mov r14,[r14]
0de038  mov 0xe10c,r14
0de03c  mov r15,0xe76e
0de040  mov r1,0xe770
0de044  add r15,#0x4cc
0de048  addc r1,#0x0
0de04a  exts r1, #0x1
0de04c  mov r15,[r15]
0de04e  mov 0xe110,r15
0de052  mov r1,0xe76e
0de056  mov r2,0xe770
0de05a  add r1,#0x4de
0de05e  addc r2,#0x0
0de060  exts r2, #0x1
0de062  mov r1,[r1]
0de064  mov 0xe1a0,r1
0de068  mov r2,0xe76e
0de06c  mov r3,0xe770
0de070  add r2,#0x4e0
0de074  addc r3,#0x0
0de076  exts r3, #0x1
0de078  movb RL2,[r2]
0de07a  movb 0xcae5,RL2
0de07e  mov r3,0xe76e
0de082  mov r4,0xe770
0de086  add r3,#0x4e2
0de08a  addc r4,#0x0
0de08c  exts r4, #0x1
0de08e  mov r3,[r3]
0de090  mov 0xe1a2,r3
0de094  mov r4,0xe76e
0de098  mov r5,0xe770
0de09c  add r4,#0x4e8
0de0a0  addc r5,#0x0
0de0a2  exts r5, #0x1
0de0a4  movb RL4,[r4]
0de0a6  movb 0xcaf9,RL4
0de0aa  mov r5,0xe76e
0de0ae  mov r10,0xe770
0de0b2  add r5,#0x4e9
0de0b6  addc r10,#0x0
0de0b8  exts r10, #0x1
0de0ba  movb RL5,[r5]
0de0bc  movb 0xcafa,RL5
0de0c0  mov r10,0xe76e
0de0c4  mov r11,0xe770
0de0c8  add r10,#0x4ea
0de0cc  addc r11,#0x0
0de0ce  exts r11, #0x1
0de0d0  movb RL1,[r10]
0de0d2  movb 0xcafb,RL1
0de0d6  mov r10,0xe76e
0de0da  mov r11,0xe770
0de0de  add r10,#0x4eb
0de0e2  addc r11,#0x0
0de0e4  exts r11, #0x1
0de0e6  movb RL1,[r10]
0de0e8  movb 0xcafc,RL1
0de0ec  mov r10,0xe76e
0de0f0  mov r11,0xe770
0de0f4  add r10,#0x4ec
0de0f8  addc r11,#0x0
0de0fa  exts r11, #0x1
0de0fc  movb RL1,[r10]
0de0fe  movb 0xcaf7,RL1
0de102  rets
0de104  LAB_0de104: mov r12,#0x0
0de106  LAB_0de106: mov r14,#0x0
0de108  mov r13,r12
0de10a  shl r13,#0x1
0de10c  mov [r13+#0xe3d8],r14
0de110  mov [r13+#0xe3e0],r14
0de114  cmpi1 r12,#0x3
0de116  jmpr cc_SLT,0x0de106
0de118  mov 0xe10a,0xff1c
0de11c  mov 0xe10e,0xff1c
0de120  mov 0xe10c,0xff1c
0de124  mov 0xe110,0xff1c
0de128  mov 0xe1a0,0xff1c
0de12c  movb 0xcae5,0xff1c
0de130  mov 0xe1a2,0xff1c
0de134  movb 0xcaf9,0xff1c
0de138  movb 0xcafa,0xff1c
0de13c  movb 0xcafb,0xff1c
0de140  movb 0xcafc,0xff1c
0de144  movb 0xcaf7,0xff1c
0de148  rets
*/

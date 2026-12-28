// nvm_load_lam_ltft @ 0dd670  (374 bytes)

/* restore the long-term fuel trims from adaptive +0x212..+0x221: idle additive 0xF47A (+0x212,
   range-checked against cal 0x7095C..0x7095A), 4-cell + blended multiplicative
   0xF470/0xF472/0xF474/0xF476/0xF478 (via 0xE77C/0xE77E, each checked against cal
   0x70960..0x7095E), 0xF4AA (+0x21E), 0xF5CC (+0x220), 0xCAF8 (+0x221). Out-of-range or reset bit
   0xE776.2 -> 0. Called from nvm_app_restore_all (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_lam_ltft(void)

{
  if ((v_nvm_reset_mask_a & 4) == 0) {
    v_lam_ltft_add =
         *(short *)((uint3)(v_nvm_blk_base + 0x212) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(0xfded < v_nvm_blk_base)) * 0x10000);
    v_lam_ltft_mul =
         *(short *)((uint3)(v_nvm_blk_base + 0x214) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdeb < v_nvm_blk_base)) * 0x10000);
    v_lam_ltft_cell0 =
         *(short *)((uint3)(v_nvm_blk_base + 0x216) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(0xfde9 < v_nvm_blk_base)) * 0x10000);
    v_lam_ltft_cell1 =
         *(short *)((uint3)(v_nvm_blk_base + 0x218) +
                   (uint3)(v_nvm_blk_base_hi + (ushort)(64999 < v_nvm_blk_base)) * 0x10000);
    v_lam_ltft_cell2 = *(short *)(v_nvm_blk_base + 0x21a);
    DAT_00e77c = v_lam_ltft_cell2;
    v_lam_ltft_cell3 = *(short *)(v_nvm_blk_base + 0x21c);
    DAT_00e77e = v_lam_ltft_cell3;
    if ((v_lam_ltft_add < c_lam_ltft_add_min) || (c_lam_ltft_add_max < v_lam_ltft_add)) {
      v_lam_ltft_add = 0;
    }
    if ((v_lam_ltft_mul < c_lam_ltft_mul_min) || (c_lam_ltft_mul_max < v_lam_ltft_mul)) {
      v_lam_ltft_mul = 0;
    }
    if ((v_lam_ltft_cell0 < c_lam_ltft_mul_min) || (c_lam_ltft_mul_max < v_lam_ltft_cell0)) {
      v_lam_ltft_cell0 = 0;
    }
    if ((v_lam_ltft_cell1 < c_lam_ltft_mul_min) || (c_lam_ltft_mul_max < v_lam_ltft_cell1)) {
      v_lam_ltft_cell1 = 0;
    }
    if ((v_lam_ltft_cell2 < c_lam_ltft_mul_min) || (c_lam_ltft_mul_max < v_lam_ltft_cell2)) {
      v_lam_ltft_cell2 = 0;
    }
    if ((v_lam_ltft_cell3 < c_lam_ltft_mul_min) || (c_lam_ltft_mul_max < v_lam_ltft_cell3)) {
      v_lam_ltft_cell3 = 0;
    }
    v_cat_age_metric =
         *(undefined1 *)
          ((uint3)(v_nvm_blk_base + 0x220) +
          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfddf < v_nvm_blk_base)) * 0x10000);
    DAT_00f4aa = *(undefined2 *)(v_nvm_blk_base + 0x21e);
    v_lam_trim_inhibit_cnt =
         *(undefined1 *)
          ((uint3)(v_nvm_blk_base + 0x221) +
          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfdde < v_nvm_blk_base)) * 0x10000);
    return;
  }
  v_lam_ltft_add = 0;
  v_lam_ltft_mul = 0;
  v_lam_ltft_cell0 = 0;
  v_lam_ltft_cell1 = 0;
  v_lam_ltft_cell2 = 0;
  v_lam_ltft_cell3 = 0;
  v_cat_age_metric = 0;
  DAT_00f4aa = 0;
  v_lam_trim_inhibit_cnt = 0;
  return;
}


/* ---- disassembly ----
0dd670  mov r12,0xe776
0dd674  jnb r12.0x2,0x0dd67c
0dd678  jmpa cc_UC,0x0dd7c0
0dd67c  LAB_0dd67c: mov r13,0xe76e
0dd680  mov r15,0xe770
0dd684  add r13,#0x212
0dd688  addc r15,#0x0
0dd68a  exts r15, #0x1
0dd68c  mov r14,[r13]
0dd68e  mov r13,0xe76e
0dd692  mov r15,0xe770
0dd696  add r13,#0x214
0dd69a  addc r15,#0x0
0dd69c  exts r15, #0x1
0dd69e  mov r12,[r13]
0dd6a0  mov r13,0xe76e
0dd6a4  mov r1,0xe770
0dd6a8  add r13,#0x216
0dd6ac  addc r1,#0x0
0dd6ae  exts r1, #0x1
0dd6b0  mov r15,[r13]
0dd6b2  mov r1,0xe76e
0dd6b6  mov r2,0xe770
0dd6ba  add r1,#0x218
0dd6be  addc r2,#0x0
0dd6c0  exts r2, #0x1
0dd6c2  mov r13,[r1]
0dd6c4  mov r1,0xe76e
0dd6c8  mov r2,0xe770
0dd6cc  add r1,#0x21a
0dd6d0  addc r2,#0x0
0dd6d2  exts r2, #0x1
0dd6d4  mov r1,[r1]
0dd6d6  mov 0xe77c,r1
0dd6da  mov r2,0xe76e
0dd6de  mov r3,0xe770
0dd6e2  add r2,#0x21c
0dd6e6  addc r3,#0x0
0dd6e8  exts r3, #0x1
0dd6ea  mov r2,[r2]
0dd6ec  mov 0xe77e,r2
0dd6f0  cmp r14,0x95c
0dd6f4  jmpr cc_SLT,0x0dd702
0dd6f6  cmp r14,0x95a
0dd6fa  jmpr cc_SGT,0x0dd702
0dd6fc  mov 0xf47a,r14
0dd700  jmpr cc_UC,0x0dd706
0dd702  LAB_0dd702: mov 0xf47a,0xff1c
0dd706  LAB_0dd706: cmp r12,0x960
0dd70a  jmpr cc_SLT,0x0dd718
0dd70c  cmp r12,0x95e
0dd710  jmpr cc_SGT,0x0dd718
0dd712  mov 0xf470,r12
0dd716  jmpr cc_UC,0x0dd71c
0dd718  LAB_0dd718: mov 0xf470,0xff1c
0dd71c  LAB_0dd71c: cmp r15,0x960
0dd720  jmpr cc_SLT,0x0dd72e
0dd722  cmp r15,0x95e
0dd726  jmpr cc_SGT,0x0dd72e
0dd728  mov 0xf472,r15
0dd72c  jmpr cc_UC,0x0dd732
0dd72e  LAB_0dd72e: mov 0xf472,0xff1c
0dd732  LAB_0dd732: cmp r13,0x960
0dd736  jmpr cc_SLT,0x0dd744
0dd738  cmp r13,0x95e
0dd73c  jmpr cc_SGT,0x0dd744
0dd73e  mov 0xf474,r13
0dd742  jmpr cc_UC,0x0dd748
0dd744  LAB_0dd744: mov 0xf474,0xff1c
0dd748  LAB_0dd748: mov r12,0xe77c
0dd74c  cmp r12,0x960
0dd750  jmpr cc_SLT,0x0dd75e
0dd752  cmp r12,0x95e
0dd756  jmpr cc_SGT,0x0dd75e
0dd758  mov 0xf476,r12
0dd75c  jmpr cc_UC,0x0dd762
0dd75e  LAB_0dd75e: mov 0xf476,0xff1c
0dd762  LAB_0dd762: mov r12,0xe77e
0dd766  cmp r12,0x960
0dd76a  jmpr cc_SLT,0x0dd778
0dd76c  cmp r12,0x95e
0dd770  jmpr cc_SGT,0x0dd778
0dd772  mov 0xf478,r12
0dd776  jmpr cc_UC,0x0dd77c
0dd778  LAB_0dd778: mov 0xf478,0xff1c
0dd77c  LAB_0dd77c: mov r12,0xe76e
0dd780  mov r13,0xe770
0dd784  add r12,#0x220
0dd788  addc r13,#0x0
0dd78a  exts r13, #0x1
0dd78c  movb RL1,[r12]
0dd78e  movb 0xf5cc,RL1
0dd792  mov r12,0xe76e
0dd796  mov r13,0xe770
0dd79a  add r12,#0x21e
0dd79e  addc r13,#0x0
0dd7a0  exts r13, #0x1
0dd7a2  mov r12,[r12]
0dd7a4  mov 0xf4aa,r12
0dd7a8  mov r13,0xe76e
0dd7ac  mov r14,0xe770
0dd7b0  add r13,#0x221
0dd7b4  addc r14,#0x0
0dd7b6  exts r14, #0x1
0dd7b8  movb RL2,[r13]
0dd7ba  movb 0xcaf8,RL2
0dd7be  rets
0dd7c0  LAB_0dd7c0: mov 0xf47a,0xff1c
0dd7c4  mov 0xf470,0xff1c
0dd7c8  mov 0xf472,0xff1c
0dd7cc  mov 0xf474,0xff1c
0dd7d0  mov 0xf476,0xff1c
0dd7d4  mov 0xf478,0xff1c
0dd7d8  movb 0xf5cc,0xff1c
0dd7dc  mov 0xf4aa,0xff1c
0dd7e0  movb 0xcaf8,0xff1c
0dd7e4  rets
*/

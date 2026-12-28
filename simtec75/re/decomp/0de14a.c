// nvm_load_grp_f5a2 @ 0de14a  (116 bytes)

/* loads from the learned-values block at ECU start (and as reset to defaults when the group bit is
   set): the O2-sensor monitor counters 0xF5A2/A3 and the carried-over copies 0xCAFD/CAFE of
   0xF58A/8B, +0x4E4..+0x4E7; 0 if 0xE778.9 */

void nvm_load_grp_f5a2(void)

{
  if ((v_nvm_reset_mask_b & 0x200) != 0) {
    DAT_00f5a2 = 0;
    DAT_00f5a3 = 0;
    DAT_00cafd = 0;
    DAT_00cafe = 0;
    return;
  }
  DAT_00f5a2 = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4e4) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb1b < v_nvm_blk_base)) * 0x10000);
  DAT_00f5a3 = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4e5) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb1a < v_nvm_blk_base)) * 0x10000);
  DAT_00cafd = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4e6) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb19 < v_nvm_blk_base)) * 0x10000);
  DAT_00cafe = *(undefined1 *)
                ((uint3)(v_nvm_blk_base + 0x4e7) +
                (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb18 < v_nvm_blk_base)) * 0x10000);
  return;
}


/* ---- disassembly ----
0de14a  mov r12,0xe778
0de14e  jb r12.0x9,0x0de1ac
0de152  mov r13,0xe76e
0de156  mov r14,0xe770
0de15a  add r13,#0x4e4
0de15e  addc r14,#0x0
0de160  exts r14, #0x1
0de162  movb RL1,[r13]
0de164  movb 0xf5a2,RL1
0de168  mov r13,0xe76e
0de16c  mov r14,0xe770
0de170  add r13,#0x4e5
0de174  addc r14,#0x0
0de176  exts r14, #0x1
0de178  movb RL2,[r13]
0de17a  movb 0xf5a3,RL2
0de17e  mov r13,0xe76e
0de182  mov r14,0xe770
0de186  add r13,#0x4e6
0de18a  addc r14,#0x0
0de18c  exts r14, #0x1
0de18e  movb RL3,[r13]
0de190  movb 0xcafd,RL3
0de194  mov r13,0xe76e
0de198  mov r14,0xe770
0de19c  add r13,#0x4e7
0de1a0  addc r14,#0x0
0de1a2  exts r14, #0x1
0de1a4  movb RL4,[r13]
0de1a6  movb 0xcafe,RL4
0de1aa  rets
0de1ac  LAB_0de1ac: movb 0xf5a2,0xff1c
0de1b0  movb 0xf5a3,0xff1c
0de1b4  movb 0xcafd,0xff1c
0de1b8  movb 0xcafe,0xff1c
0de1bc  rets
*/

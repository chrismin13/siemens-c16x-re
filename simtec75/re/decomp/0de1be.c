// nvm_load_cam_adapt @ 0de1be  (356 bytes)

/* cam phaser adaptation (NOT fuel trims, those are 0dd670): v_cam_in/ex_hold_adapt (16 words each,
   +0x4EE/+0x50E), 0xD3EE..0xD3FA (+0x52E..+0x538), cam diag counters 0xC948..0xC94D
   (+0x53A..+0x53F); 0xE778.10 -> 0c0b46 (cam_nvm_adapt_clear) */

void nvm_load_cam_adapt(void)

{
  ushort uVar1;
  byte bVar2;
  
  if ((v_nvm_reset_mask_b & 0x400) != 0) {
    cam_nvm_adapt_clear();
    return;
  }
  bVar2 = 0;
  do {
    uVar1 = (ushort)bVar2 * 2;
    (&v_cam_in_hold_adapt)[bVar2] = *(undefined2 *)(v_nvm_blk_base + 0x4ee + uVar1);
    (&v_cam_ex_hold_adapt)[bVar2] =
         *(undefined2 *)
          ((uint3)(v_nvm_blk_base + 0x50e + uVar1) +
          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfaf1 < v_nvm_blk_base) +
                 (ushort)CARRY2(v_nvm_blk_base + 0x50e,uVar1)) * 0x10000);
    bVar2 = bVar2 + 1;
  } while (bVar2 < 0x10);
  DAT_00d3f0 = *(undefined2 *)(v_nvm_blk_base + 0x532);
  DAT_00d3f4 = *(undefined2 *)(v_nvm_blk_base + 0x534);
  DAT_00d3ee = *(undefined2 *)(v_nvm_blk_base + 0x52e);
  DAT_00d3f2 = *(undefined2 *)(v_nvm_blk_base + 0x530);
  DAT_00d3f8 = *(undefined2 *)(v_nvm_blk_base + 0x536);
  DAT_00d3fa = *(undefined2 *)(v_nvm_blk_base + 0x538);
  v_cam_in_diag_cnt0 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53a) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac5 < v_nvm_blk_base)) * 0x10000);
  v_cam_ex_diag_cnt0 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53b) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac4 < v_nvm_blk_base)) * 0x10000);
  v_cam_in_diag_cnt1 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53c) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac3 < v_nvm_blk_base)) * 0x10000);
  v_cam_ex_diag_cnt1 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53d) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac2 < v_nvm_blk_base)) * 0x10000);
  v_cam_in_diag_cnt2 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53e) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac1 < v_nvm_blk_base)) * 0x10000);
  v_cam_ex_diag_cnt2 =
       *(undefined1 *)
        ((uint3)(v_nvm_blk_base + 0x53f) +
        (uint3)(v_nvm_blk_base_hi + (ushort)(0xfac0 < v_nvm_blk_base)) * 0x10000);
  return;
}


/* ---- disassembly ----
0de1be  mov r12,0xe778
0de1c2  jnb r12.0xa,0x0de1ca
0de1c6  jmpa cc_UC,0x0de31c
0de1ca  LAB_0de1ca: movb RL1,#0x0
0de1cc  LAB_0de1cc: mov r15,0xe76e
0de1d0  mov r2,0xe770
0de1d4  add r15,#0x4ee
0de1d8  addc r2,#0x0
0de1da  movbz r12,RL1
0de1dc  shl r12,#0x1
0de1de  mov r13,r12
0de1e0  mov r14,r13
0de1e2  ashr r14,#0xf
0de1e4  add r15,r13
0de1e6  addc r2,r14
0de1e8  exts r2, #0x1
0de1ea  mov r15,[r15]
0de1ec  mov [r12+#0xcf96],r15
0de1f0  mov r15,0xe76e
0de1f4  mov r2,0xe770
0de1f8  add r15,#0x50e
0de1fc  addc r2,#0x0
0de1fe  add r15,r13
0de200  addc r2,r14
0de202  exts r2, #0x1
0de204  mov r13,[r15]
0de206  mov [r12+#0xcfb6],r13
0de20a  addb RL1,#0x1
0de20c  cmpb RL1,#0x10
0de210  jmpr cc_C,0x0de1cc
0de212  mov r12,0xe76e
0de216  mov r13,0xe770
0de21a  add r12,#0x532
0de21e  addc r13,#0x0
0de220  exts r13, #0x1
0de222  mov r12,[r12]
0de224  mov 0xd3f0,r12
0de228  mov r12,0xe76e
0de22c  mov r13,0xe770
0de230  add r12,#0x534
0de234  addc r13,#0x0
0de236  exts r13, #0x1
0de238  mov r12,[r12]
0de23a  mov 0xd3f4,r12
0de23e  mov r12,0xe76e
0de242  mov r13,0xe770
0de246  add r12,#0x52e
0de24a  addc r13,#0x0
0de24c  exts r13, #0x1
0de24e  mov r12,[r12]
0de250  mov 0xd3ee,r12
0de254  mov r12,0xe76e
0de258  mov r13,0xe770
0de25c  add r12,#0x530
0de260  addc r13,#0x0
0de262  exts r13, #0x1
0de264  mov r12,[r12]
0de266  mov 0xd3f2,r12
0de26a  mov r12,0xe76e
0de26e  mov r13,0xe770
0de272  add r12,#0x536
0de276  addc r13,#0x0
0de278  exts r13, #0x1
0de27a  mov r12,[r12]
0de27c  mov 0xd3f8,r12
0de280  mov r13,0xe76e
0de284  mov r14,0xe770
0de288  add r13,#0x538
0de28c  addc r14,#0x0
0de28e  exts r14, #0x1
0de290  mov r13,[r13]
0de292  mov 0xd3fa,r13
0de296  mov r14,0xe76e
0de29a  mov r15,0xe770
0de29e  add r14,#0x53a
0de2a2  addc r15,#0x0
0de2a4  exts r15, #0x1
0de2a6  movb RL1,[r14]
0de2a8  movb 0xc948,RL1
0de2ac  mov r14,0xe76e
0de2b0  mov r15,0xe770
0de2b4  add r14,#0x53b
0de2b8  addc r15,#0x0
0de2ba  exts r15, #0x1
0de2bc  movb RL2,[r14]
0de2be  movb 0xc94b,RL2
0de2c2  mov r14,0xe76e
0de2c6  mov r15,0xe770
0de2ca  add r14,#0x53c
0de2ce  addc r15,#0x0
0de2d0  exts r15, #0x1
0de2d2  movb RL3,[r14]
0de2d4  movb 0xc949,RL3
0de2d8  mov r14,0xe76e
0de2dc  mov r15,0xe770
0de2e0  add r14,#0x53d
0de2e4  addc r15,#0x0
0de2e6  exts r15, #0x1
0de2e8  movb RL4,[r14]
0de2ea  movb 0xc94c,RL4
0de2ee  mov r14,0xe76e
0de2f2  mov r15,0xe770
0de2f6  add r14,#0x53e
0de2fa  addc r15,#0x0
0de2fc  exts r15, #0x1
0de2fe  movb RL5,[r14]
0de300  movb 0xc94a,RL5
0de304  mov r14,0xe76e
0de308  mov r15,0xe770
0de30c  add r14,#0x53f
0de310  addc r15,#0x0
0de312  exts r15, #0x1
0de314  movb RL1,[r14]
0de316  movb 0xc94d,RL1
0de31a  rets
0de31c  LAB_0de31c: calls 0x0c0b46
0de320  rets
*/

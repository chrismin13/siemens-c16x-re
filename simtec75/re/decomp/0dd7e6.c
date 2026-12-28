// nvm_load_e09c_grp @ 0dd7e6  (116 bytes)

/* loads from the learned-values block at ECU start (and as reset to defaults when the group bit is
   set): learned outside air pressure and its ratio (0xD74E, 0xE09C) and the learned throttle-area
   corrections (0xD752 additive, 0xD754 multiplicative), +0x20A..+0x210; defaults if 0xE776.1 */

void nvm_load_e09c_grp(void)

{
  if ((v_nvm_reset_mask_a & 2) != 0) {
    v_air_baro_ratio_nvm = 0x8000;
    air_adapt_nvm_default();
    return;
  }
  v_air_baro_ratio_nvm = *(undefined2 *)(v_nvm_blk_base + 0x20a);
  v_air_baro_nvm = *(undefined2 *)(v_nvm_blk_base + 0x20c);
  v_air_adapt_add_nvm = *(undefined2 *)(v_nvm_blk_base + 0x20e);
  v_air_adapt_mul_nvm = *(undefined2 *)(v_nvm_blk_base + 0x210);
  air_adapt_nvm_postload();
  return;
}


/* ---- disassembly ----
0dd7e6  mov r12,0xe776
0dd7ea  jb r12.0x1,0x0dd84c
0dd7ee  mov r13,0xe76e
0dd7f2  mov r14,0xe770
0dd7f6  add r13,#0x20a
0dd7fa  addc r14,#0x0
0dd7fc  exts r14, #0x1
0dd7fe  mov r13,[r13]
0dd800  mov 0xe09c,r13
0dd804  mov r14,0xe76e
0dd808  mov r15,0xe770
0dd80c  add r14,#0x20c
0dd810  addc r15,#0x0
0dd812  exts r15, #0x1
0dd814  mov r14,[r14]
0dd816  mov 0xd74e,r14
0dd81a  mov r15,0xe76e
0dd81e  mov r1,0xe770
0dd822  add r15,#0x20e
0dd826  addc r1,#0x0
0dd828  exts r1, #0x1
0dd82a  mov r15,[r15]
0dd82c  mov 0xd752,r15
0dd830  mov r1,0xe76e
0dd834  mov r2,0xe770
0dd838  add r1,#0x210
0dd83c  addc r2,#0x0
0dd83e  exts r2, #0x1
0dd840  mov r1,[r1]
0dd842  mov 0xd754,r1
0dd846  calls 0x0c49fa
0dd84a  rets
0dd84c  LAB_0dd84c: mov r12,#0x8000
0dd850  mov 0xe09c,r12
0dd854  calls 0x0c491c
0dd858  rets
*/

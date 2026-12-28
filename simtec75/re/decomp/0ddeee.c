// nvm_load_ccp_resume @ 0ddeee  (188 bytes)

/* restore CCP/DAQ resume from adaptive +0x4C2..+0x4C4: active flag 0xC1A4 (+0x4C2), 0xC1A5
   (+0x4C3), 0xCC41 count (+0x4C4); sets 0xFD84.3 and enables calibration-RAM access 0xF449 = 0xAA
   when program dev byte 0x9004C == 0xA8 or 0xCC41 != 0 (0x0ddf3c). Reset bit 0xE776.12 -> cleared.
   CORRECTS 13_0dc.tsv which mapped +0x4C2 to 0xC1A5; it is 0xC1A4. From nvm_app_restore_all
   (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_ccp_resume(void)

{
  v_nvm_flags = v_nvm_flags & 0xfff7;
  if ((v_nvm_reset_mask_a & 0x1000) == 0) {
    v_ccp_daq_resume =
         *(char *)((uint3)(v_nvm_blk_base + 0x4c2) +
                  (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb3d < v_nvm_blk_base)) * 0x10000);
    DAT_00c1a5 = *(char *)((uint3)(v_nvm_blk_base + 0x4c3) +
                          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb3c < v_nvm_blk_base)) * 0x10000);
    if (v_ccp_daq_resume != '\0') {
      v_nvm_flags = v_nvm_flags | 8;
      if (DAT_00c1a5 == '\x03') {
        v_ccp_daq_resume = '\0';
        DAT_00c1a5 = '\0';
      }
      else {
        DAT_00c1a5 = DAT_00c1a5 + '\x01';
      }
    }
    if (DAT_09004c == -0x58) {
      DAT_00f449 = 0xaa;
      DAT_00cc41 = *(undefined1 *)
                    ((uint3)(v_nvm_blk_base + 0x4c4) +
                    (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb3b < v_nvm_blk_base)) * 0x10000);
      return;
    }
    DAT_00cc41 = *(char *)((uint3)(v_nvm_blk_base + 0x4c4) +
                          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb3b < v_nvm_blk_base)) * 0x10000);
    if (DAT_00cc41 != '\0') {
      DAT_00f449 = 0xaa;
      return;
    }
    DAT_00cc41 = 0;
  }
  else {
    v_ccp_daq_resume = '\0';
    DAT_00c1a5 = '\0';
    if (DAT_09004c == -0x58) {
      DAT_00f449 = 0xaa;
      DAT_00cc41 = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0ddeee  bclr 0xfd84.0x3
0ddef0  mov r12,0xe776
0ddef4  jb r12.0xc,0x0ddf8a
0ddef8  mov r13,0xe76e
0ddefc  mov r14,0xe770
0ddf00  add r13,#0x4c2
0ddf04  addc r14,#0x0
0ddf06  exts r14, #0x1
0ddf08  movb RL1,[r13]
0ddf0a  movb 0xc1a4,RL1
0ddf0e  mov r13,0xe76e
0ddf12  mov r14,0xe770
0ddf16  add r13,#0x4c3
0ddf1a  addc r14,#0x0
0ddf1c  exts r14, #0x1
0ddf1e  movb RL2,[r13]
0ddf20  movb 0xc1a5,RL2
0ddf24  cmpb RL1,#0x0
0ddf26  jmpr cc_EQ,0x0ddf3c
0ddf28  bset 0xfd84.0x3
0ddf2a  cmpb RL2,#0x3
0ddf2c  jmpr cc_NE,0x0ddf38
0ddf2e  movb 0xc1a4,0xff1c
0ddf32  movb 0xc1a5,0xff1c
0ddf36  jmpr cc_UC,0x0ddf3c
0ddf38  LAB_0ddf38: subb 0xc1a5,0xff1e
0ddf3c  LAB_0ddf3c: movb RL1,0x804c
0ddf40  cmpb RL1,#0xa8
0ddf44  jmpr cc_NE,0x0ddf66
0ddf46  movb RL2,#0xaa
0ddf4a  movb 0xf449,RL2
0ddf4e  mov r12,0xe76e
0ddf52  mov r13,0xe770
0ddf56  add r12,#0x4c4
0ddf5a  addc r13,#0x0
0ddf5c  exts r13, #0x1
0ddf5e  movb RL3,[r12]
0ddf60  movb 0xcc41,RL3
0ddf64  rets
0ddf66  LAB_0ddf66: mov r12,0xe76e
0ddf6a  mov r13,0xe770
0ddf6e  add r12,#0x4c4
0ddf72  addc r13,#0x0
0ddf74  exts r13, #0x1
0ddf76  movb RL1,[r12]
0ddf78  movb 0xcc41,RL1
0ddf7c  cmpb RL1,#0x0
0ddf7e  jmpr cc_EQ,0x0ddfa8
0ddf80  movb RL2,#0xaa
0ddf84  movb 0xf449,RL2
0ddf88  rets
0ddf8a  LAB_0ddf8a: movb 0xc1a4,0xff1c
0ddf8e  movb 0xc1a5,0xff1c
0ddf92  movb RL1,0x804c
0ddf96  cmpb RL1,#0xa8
0ddf9a  jmpr cc_NE,0x0ddfa8
0ddf9c  movb RL2,#0xaa
0ddfa0  movb 0xf449,RL2
0ddfa4  movb 0xcc41,0xff1c
0ddfa8  LAB_0ddfa8: rets
*/

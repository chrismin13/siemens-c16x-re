// nvm_load_cam_ref @ 0ddda2  (146 bytes)

/* restore the crank-to-cam tooth reference 0xCD40/0xCD41 from adaptive +0x4AE/+0x4AF (0x0dddd0),
   keeping each only within +-3 of the nominal pair (0x11/0x4D, swapped by cam-polarity 0xFD8E.7);
   reset bit 0xE776.5 -> nominal. Also mirrors into 0xCC42/0xCC43 (0x0dde26). From
   nvm_app_restore_all (0dcc36) and nvm_store_all (0df7d4) */

void nvm_load_cam_ref(void)

{
  byte bVar1;
  
  if ((v_crk_flags2 & 0x80) == 0) {
    bVar1 = 0x11;
    DAT_00cd41 = 'M';
  }
  else {
    bVar1 = 0x4d;
    DAT_00cd41 = '\x11';
  }
  DAT_00cd40 = bVar1;
  if ((v_nvm_reset_mask_a & 0x20) == 0) {
    DAT_00cd40 = *(byte *)((uint3)(v_nvm_blk_base + 0x4ae) +
                          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb51 < v_nvm_blk_base)) * 0x10000);
    if ((DAT_00cd40 < (byte)(bVar1 - 3)) || ((byte)(bVar1 + 3) < DAT_00cd40)) {
      DAT_00cd40 = bVar1;
    }
    DAT_00cc43 = *(byte *)((uint3)(v_nvm_blk_base + 0x4af) +
                          (uint3)(v_nvm_blk_base_hi + (ushort)(0xfb50 < v_nvm_blk_base)) * 0x10000);
    if (((byte)(DAT_00cd41 - 3) <= DAT_00cc43) && (DAT_00cc43 <= (byte)(DAT_00cd41 + 3))) {
      DAT_00cc42 = DAT_00cd40;
      DAT_00cd41 = DAT_00cc43;
      return;
    }
  }
  DAT_00cc42 = DAT_00cd40;
  DAT_00cc43 = DAT_00cd41;
  return;
}


/* ---- disassembly ----
0ddda2  jnb 0xfd8e.0x7,0x0dddb0
0ddda6  movb RL1,#0x4d
0dddaa  movb RL2,#0x11
0dddae  jmpr cc_UC,0x0dddb8
0dddb0  LAB_0dddb0: movb RL1,#0x11
0dddb4  movb RL2,#0x4d
0dddb8  LAB_0dddb8: mov r12,0xe776
0dddbc  jb r12.0x5,0x0dde1a
0dddc0  mov r13,0xe76e
0dddc4  mov r14,0xe770
0dddc8  add r13,#0x4ae
0dddcc  addc r14,#0x0
0dddce  exts r14, #0x1
0dddd0  movb RL3,[r13]
0dddd2  movb 0xcd40,RL3
0dddd6  movb RL3,RL1
0dddd8  subb RL3,#0x3
0dddda  cmpb RL3,0xcd40
0dddde  jmpr cc_UGT,0x0dddea
0ddde0  movb RL3,RL1
0ddde2  addb RL3,#0x3
0ddde4  cmpb RL3,0xcd40
0ddde8  jmpr cc_NC,0x0dddee
0dddea  LAB_0dddea: movb 0xcd40,RL1
0dddee  LAB_0dddee: mov r12,0xe76e
0dddf2  mov r13,0xe770
0dddf6  add r12,#0x4af
0dddfa  addc r13,#0x0
0dddfc  exts r13, #0x1
0dddfe  movb RL1,[r12]
0dde00  movb 0xcd41,RL1
0dde04  movb RL1,RL2
0dde06  subb RL1,#0x3
0dde08  cmpb RL1,0xcd41
0dde0c  jmpr cc_UGT,0x0dde1e
0dde0e  movb RL1,RL2
0dde10  addb RL1,#0x3
0dde12  cmpb RL1,0xcd41
0dde16  jmpr cc_NC,0x0dde22
0dde18  jmpr cc_UC,0x0dde1e
0dde1a  LAB_0dde1a: movb 0xcd40,RL1
0dde1e  LAB_0dde1e: movb 0xcd41,RL2
0dde22  LAB_0dde22: movb RL1,0xcd40
0dde26  movb 0xcc42,RL1
0dde2a  movb RL2,0xcd41
0dde2e  movb 0xcc43,RL2
0dde32  rets
*/

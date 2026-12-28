// crk_highrpm_alternate @ 0b2c34  (42 bytes)

/* crank-sync task 0x71: above c_crk_highrpm_decim (0x70298 = 141 = 4512 rpm) sets 0xFD3A.8 and
   toggles 0xFD3A.9 each segment (decimates task 0xB in 0d5812) */

void crk_highrpm_alternate(void)

{
  if ((v_eng_flags2 & 0x2000) == 0) {
    v_drv_misc_flags = v_drv_misc_flags & 0xf8ff;
    return;
  }
  if (v_rpm32 <= c_crk_highrpm_decim) {
    v_drv_misc_flags = v_drv_misc_flags & 0xf8ff;
    return;
  }
  v_drv_misc_flags =
       v_drv_misc_flags & 63999 | 0x100 | ((v_drv_misc_flags & 0x200) >> 9) << 10 |
       ((v_drv_misc_flags & 0x200) >> 9 ^ 1) << 9;
  return;
}


/* ---- disassembly ----
0b2c34  jnb 0xfdc2.0xd,0x0b2c56
0b2c38  movb RL1,0xcada
0b2c3c  cmpb RL1,0x298
0b2c40  jmpr cc_ULE,0x0b2c4e
0b2c42  bset 0xfd3a.0x8
0b2c44  bmov 0xfd3a.0xa,0xfd3a.0x9
0b2c48  bxor 0xfd3a.0x9,0xfd1e.0x0
0b2c4c  rets
0b2c4e  LAB_0b2c4e: bclr 0xfd3a.0x8
0b2c50  bclr 0xfd3a.0x9
0b2c52  bclr 0xfd3a.0xa
0b2c54  rets
0b2c56  LAB_0b2c56: bclr 0xfd3a.0x8
0b2c58  bclr 0xfd3a.0xa
0b2c5a  bclr 0xfd3a.0x9
0b2c5c  rets
*/

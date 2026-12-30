// mon_rpm_init @ 0959ec  (54 bytes)

/* clears RPM fault 0xFD5C.4 (~0xFDF0.0), mon rpm 0xE2CE (~0xE2D1), counter 0xE2CF (~0xE2D2) (S75
   0a54d0) */

void mon_rpm_init(void)

{
  char cVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar2 & 0xffef;
  uVar2 = v_mon_cpl_bits_b;
  v_mon_cpl_bits_b = uVar2 | 1;
  uVar2 = v_mon_flags_fd5c;
  if ((uVar2 & 0x10) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_rpm = 0;
  v_mon_rpm_cpl = 0xff;
  cVar1 = v_mon_rpm;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_rpm_cnt = 0;
  v_mon_rpm_cnt_cpl = 0xff;
  cVar1 = v_mon_rpm_cnt;
  if (cVar1 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  return;
}


/* ---- disassembly ----
0959ec  bclr 0xfd5c.0x4
0959ee  bset 0xfdf0.0x0
0959f0  jnb 0xfd5c.0x4,0x0959f8
0959f4  bset 0xfd9a.0x7
0959f6  bclr 0xfdf0.0xe
0959f8  LAB_0959f8: movb 0xe2ce,0xff1c
0959fc  movb 0xe2d1,0xff1e
095a00  movb RL4,0xe2ce
095a04  cmpb RL4,#0x0
095a06  jmpr cc_EQ,0x095a0c
095a08  bset 0xfd9a.0x7
095a0a  bclr 0xfdf0.0xe
095a0c  LAB_095a0c: movb 0xe2cf,0xff1c
095a10  movb 0xe2d2,0xff1e
095a14  movb RL4,0xe2cf
095a18  cmpb RL4,#0x0
095a1a  jmpr cc_EQ,0x095a20
095a1c  bset 0xfd9a.0x7
095a1e  bclr 0xfdf0.0xe
095a20  LAB_095a20: rets
*/

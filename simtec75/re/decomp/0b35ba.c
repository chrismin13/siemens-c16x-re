// cru_devctl_inhibit_start @ 0b35ba  (24 bytes)

/* if cal 0x70477 != 0 and cal 0x706F8 != 0 and FD74.8: sets FD3C.10 inhibit and arms 10 ms timer
   0x1A (0xF622) = cal 0x706F8; both 0 in SA58300A (unused); called by 0dfd7c */

void cru_devctl_inhibit_start(void)

{
  if (((c_cru_devctl_inh_en != '\0') && (c_cru_devctl_inh_ticks != 0)) &&
     ((DAT_00fd74 & 0x100) != 0)) {
    v_cru_flags = v_cru_flags | 0x400;
    DAT_00f622 = c_cru_devctl_inh_ticks;
  }
  return;
}


/* ---- disassembly ----
0b35ba  movb RL1,0x477
0b35be  jmpr cc_EQ,0x0b35d0
0b35c0  mov r12,0x6f8
0b35c4  jmpr cc_EQ,0x0b35d0
0b35c6  jnb 0xfd74.0x8,0x0b35d0
0b35ca  bset 0xfd3c.0xa
0b35cc  mov 0xf622,r12
0b35d0  LAB_0b35d0: rets
*/

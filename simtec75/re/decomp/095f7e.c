// inj_hw_off @ 095f7e  (128 bytes)

/* Closes all four injectors: compare and interrupts off for CC0 to CC3, pins P2.0 to P2.3 driven
   high (closed), helper interrupts off, running fuel sums 0xF6CE to 0xF6D4 and 0xF6DE to 0xF6E4
   cleared. Does nothing while a tester holds the injectors (FD86.5). Callers: 09796c, 097aea,
   097fb8, 0b908a and 0b92b0 */

void inj_hw_off(void)

{
  if ((DAT_00fd86 & 0x20) == 0) {
    CC0IC = 0;
    __atomic(1);
    v_inj_film_extra = 0;
    CC2IC = 0;
    __atomic(1);
    DAT_00f6d0 = 0;
    CC3IC = 0;
    __atomic(1);
    DAT_00f6d2 = 0;
    CC1IC = 0;
    __atomic(1);
    CCM0 = 0xff;
    P2 = P2 | 0xf;
    DP2 = DP2 & 0xfff0 | 0xf;
    DAT_00f6d4 = 0;
    SSCTIC = 0;
    __atomic(1);
    CCM6 = CCM6 | 0xf0;
    CC15IC = 0;
    v_inj_time_acc = 0;
    DAT_00f6e4 = 0;
    DAT_00f6de = 0;
    DAT_00f6e0 = 0;
  }
  return;
}


/* ---- disassembly ----
095f7e  jb 0xfd86.0x5,0x095ffc
095f82  mov 0xff78,#0x0
095f86  atomic #0x1
095f88  bfldl 0xff52,#0x0,#0xf
095f8c  extr #0x1
095f8e  bclr 0xffc2.0x0
095f90  bset 0xffc0.0x0
095f92  bset 0xffc2.0x0
095f94  mov 0xf6ce,0xff1c
095f98  mov 0xff7c,#0x0
095f9c  atomic #0x1
095f9e  bfldh 0xff52,#0xf,#0x0
095fa2  extr #0x1
095fa4  bclr 0xffc2.0x2
095fa6  bset 0xffc0.0x2
095fa8  bset 0xffc2.0x2
095faa  mov 0xf6d0,0xff1c
095fae  mov 0xff7e,#0x0
095fb2  atomic #0x1
095fb4  bfldh 0xff52,#0xf0,#0x0
095fb8  extr #0x1
095fba  bclr 0xffc2.0x3
095fbc  bset 0xffc0.0x3
095fbe  bset 0xffc2.0x3
095fc0  mov 0xf6d2,0xff1c
095fc4  mov 0xff7a,#0x0
095fc8  atomic #0x1
095fca  bfldl 0xff52,#0x0,#0xf0
095fce  extr #0x1
095fd0  bclr 0xffc2.0x1
095fd2  bset 0xffc0.0x1
095fd4  bset 0xffc2.0x1
095fd6  mov 0xf6d4,0xff1c
095fda  extr #0x1
095fdc  mov 0xff72,#0x0
095fe0  atomic #0x1
095fe2  bfldl 0xff26,#0x0,#0xf0
095fe6  extr #0x1
095fe8  mov 0xff96,#0x0
095fec  mov 0xf6e2,0xff1c
095ff0  mov 0xf6e4,0xff1c
095ff4  mov 0xf6de,0xff1c
095ff8  mov 0xf6e0,0xff1c
095ffc  LAB_095ffc: rets
*/

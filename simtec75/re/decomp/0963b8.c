// io_port_init @ 0963b8  (220 bytes)

/* Safe state of all outputs, at start (09796c) and shutdown (097aea): the driver chip words FDCA,
   FDCE, FDD0, FDD4 and FDD8 are set to 0 (all off, not 0xFF as the old text said; 0963ba to
   09648e). Pins: P3.1, .4, .5, .12, .15 low, P2.8, .9 and P3.10 high, P4.5 low, P6.0 to .2 high,
   P7.1 high, P7.6 (fuel pump) and P7.7 (starter) low, P8.1, .2, .5 high, P8.4 low; all push-pull.
   External latch 0x0A000 = 0x0FF8: no SPI chip selected, throttle and lambda heater stages off */

void io_port_init(void)

{
  __atomic(1);
  __atomic(1);
  __atomic(1);
  v_odrvA_toggle = 0xff;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  __atomic(1);
  v_odrvA_out = 0xff;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  __atomic(1);
  v_odrvB_toggle = 0xff;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  __atomic(1);
  v_odrvB_out = 0xff;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  __atomic(1);
  P2 = P2 & 0xfcff | 0x300;
  __atomic(1);
  DP2 = DP2 & 0xfcff | 0x300;
  __atomic(1);
  P3 = P3 & 0x6bff | 0x432;
  __atomic(1);
  __atomic(1);
  P4 = P4 | 0x20;
  __atomic(1);
  DP4 = DP4 & 0xffdf | 0x20;
  __atomic(1);
  P6 = P6 & 0xfff8 | 7;
  __atomic(1);
  DP6 = DP6 & 0xfff8 | 7;
  __atomic(1);
  P7 = P7 & 0xfffd | 0xc2;
  __atomic(1);
  DP7 = DP7 & 0xff3d | 0xc2;
  __atomic(1);
  P8 = P8 & 0xffd9 | 0x36;
  __atomic(1);
  v_ext_latch = 0xff8;
  DAT_00a000 = 0xff8;
  ODP3 = ODP3 | 0xff;
  ODP2 = 0xff;
  DP3 = DP3 & 0xcd | 0x32;
  ODP4 = ODP4 | 0xff;
  ODP6 = ODP6 | 0xff;
  ODP7 = ODP7 | 0xff;
  DP8 = DP8 & 0xffc9 | 0xff;
  __atomic(1);
  __atomic(1);
  __atomic(1);
  DAT_00fdd8 = 0xff;
  return;
}


/* ---- disassembly ----
0963b8  atomic #0x1
0963ba  bfldh 0xfdce,#0xff,#0x0
0963be  atomic #0x1
0963c0  atomic #0x1
0963c2  bfldl 0xfdce,#0x0,#0xff
0963c6  atomic #0x1
0963c8  atomic #0x1
0963ca  bfldh 0xfdca,#0xff,#0x0
0963ce  atomic #0x1
0963d0  atomic #0x1
0963d2  bfldl 0xfdca,#0x0,#0xff
0963d6  atomic #0x1
0963d8  atomic #0x1
0963da  bfldh 0xfdd4,#0xff,#0x0
0963de  atomic #0x1
0963e0  atomic #0x1
0963e2  bfldl 0xfdd4,#0x0,#0xff
0963e6  atomic #0x1
0963e8  atomic #0x1
0963ea  bfldh 0xfdd0,#0xff,#0x0
0963ee  atomic #0x1
0963f0  atomic #0x1
0963f2  bfldl 0xfdd0,#0x0,#0xff
0963f6  atomic #0x1
0963f8  atomic #0x1
0963fa  bfldl 0xffc4,#0x0,#0x32
0963fe  atomic #0x1
096400  bfldl 0xffc6,#0x32,#0x32
096404  atomic #0x1
096406  bfldh 0xffc0,#0x3,#0x3
09640a  atomic #0x1
09640c  bfldh 0xffc2,#0x3,#0x3
096410  atomic #0x1
096412  bfldh 0xffc4,#0x94,#0x4
096416  atomic #0x1
096418  bfldh 0xffc6,#0x94,#0x94
09641c  atomic #0x1
09641e  bfldl 0xffc8,#0x0,#0x20
096422  atomic #0x1
096424  bfldl 0xffca,#0x20,#0x20
096428  atomic #0x1
09642a  bfldl 0xffcc,#0x7,#0x7
09642e  atomic #0x1
096430  bfldl 0xffce,#0x7,#0x7
096434  atomic #0x1
096436  bfldl 0xffd0,#0x2,#0xc2
09643a  atomic #0x1
09643c  bfldl 0xffd2,#0xc2,#0xc2
096440  atomic #0x1
096442  bfldl 0xffd4,#0x26,#0x36
096446  atomic #0x1
096448  bfldl 0xffd6,#0x36,#0x36
09644c  mov r12,#0xff8
096450  mov 0xfd06,r12
096454  mov r13,0xfd06
096458  extp 0x2, #0x1
09645c  mov 0x2000,r13
096460  extr #0x4
096462  bfldl 0xf1c2,#0x0,#0xff
096466  bfldl 0xf1c6,#0x0,#0xff
09646a  bfldh 0xf1c2,#0xff,#0x0
09646e  bfldh 0xffc6,#0xff,#0x0
096472  extr #0x4
096474  bfldl 0xf1ca,#0x0,#0xff
096478  bfldl 0xf1ce,#0x0,#0xff
09647c  bfldl 0xf1d2,#0x0,#0xff
096480  bfldl 0xffd6,#0x0,#0xff
096484  atomic #0x1
096486  bfldh 0xfdd8,#0xff,#0x0
09648a  atomic #0x1
09648c  atomic #0x1
09648e  bfldl 0xfdd8,#0x0,#0xff
096492  rets
*/

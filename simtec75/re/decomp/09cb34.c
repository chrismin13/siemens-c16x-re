// crk_ang_sync_start @ 09cb34  (54 bytes)

/* First step after the crank input is armed: goes straight on to crk_ang_first_tooth 09cb96,
   because 0xF752 is 0 (09cb34, 09cb38). Another path would first ignore 0xF752 tooth pulses and
   pass through 09cb6e; program word 0x93710 = 0 keeps it off */

undefined2 crk_ang_sync_start(void)

{
  undefined2 uVar1;
  
  if (v_crk_tooth_cfg == 0) {
    v_crk_flags3 = v_crk_flags3 | 1;
    v_crk_flags2 = v_crk_flags2 | 0x1000;
    T5CON = T5CON | 0x40;
    uVar1 = 0xcbac;
    CC24 = CC24 + 1;
    if (CC24 <= T0) {
      S0EIC = S0EIC | 0x80;
    }
  }
  else {
    uVar1 = 0xcb6e;
    __atomic(1);
    S0EIC = S0EIC & 0xff7f;
    __atomic(1);
    CC13IC = CC13IC | 0xc0;
    v_cam_edge_cnt = 0;
    CC24 = T8 + v_crk_tooth_cfg;
    CCM6 = (CCM6 | 0xf) & 0xfff1 | 0xf;
    if ((CC24 == T8) || ((short)(CC24 - T8) < 0)) {
      uVar1 = crk_ang_reinit();
      return uVar1;
    }
  }
  return uVar1;
}


/* ---- disassembly ----
09cb34  cmp 0xff1c,0xf752
09cb38  jmpr cc_EQ,0x09cb96
09cb3a  mov r4,#0xcb6e
09cb3e  atomic #0x1
09cb40  bfldl 0xff26,#0x0,#0xf
09cb44  extr #0x1
09cb46  bclr 0xff70.0x7
09cb48  atomic #0x1
09cb4a  bfldl 0xff92,#0x0,#0xc0
09cb4e  movb 0xcd4b,0xff1c
09cb52  mov 0xfe70,0xf052
09cb56  add 0xfe70,0xf752
09cb5a  bfldl 0xff26,#0xe,#0xf
09cb5e  cmp 0xfe70,0xf052
09cb62  jmpr cc_EQ,0x09cb68
09cb64  jmpa cc_NN,0x09db06
09cb68  LAB_09cb68: jmpr cc_UC,0x09cb6e
*/

// obd_readiness_step_wrap @ 0b220a  (28 bytes)

/* Advance readiness scan state 0xC81C via 0x0B15A4 and invoke obd_readiness_scan_step while 0xC81E
   < 0x7F */

void obd_readiness_step_wrap(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar2 = DAT_00c81c;
  uVar2 = obd_rdy_hook_0b15a4(uVar2);
  DAT_00c81c = uVar2;
  uVar1 = DAT_00c81e;
  if (uVar1 < 0x7f) {
    obd_readiness_scan_step();
  }
  return;
}


/* ---- disassembly ----
0b220a  mov r12,0xc81c
0b220e  calls 0x0b15a4
0b2212  mov 0xc81c,r4
0b2216  mov r5,0xc81e
0b221a  cmp r5,#0x7f
0b221e  jmpr cc_NC,0x0b2224
0b2220  calls 0x0b1e7c
0b2224  LAB_0b2224: rets
*/

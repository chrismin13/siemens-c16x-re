// fuel_pump_changed @ 0d5380  (34 bytes)

/* Called after each pump on/off with the reasons to keep the pump off (0xCBD2). None left = pump
   on: 0xCBD7 = 0 and timer 0xF5F4 starts counting every 10 ms (0d53a2, 0d53d8). Otherwise the count
   stops. Always forgets the injector outputs seen (0xCD27), their faults (0xCD50) and FD78.2.
   Called by 0d4e32 (on), 0d4ecc (off) and 0d4e5c (end of the prime) */

void fuel_pump_changed(char param_1)

{
  if (param_1 == '\0') {
    v_pump_on_10ms = 0;
  }
  DAT_00f5f4 = (ushort)(param_1 == '\0');
  v_odrv_fault4 = 0;
  v_inj_out_seen = 0;
  DAT_00fd78 = DAT_00fd78 & 0xfffb;
  return;
}


/* ---- disassembly ----
0d5380  mov r1,r12
0d5382  cmpb RL1,#0x0
0d5384  jmpr cc_EQ,0x0d538c
0d5386  mov 0xf5f4,0xff1c
0d538a  jmpr cc_UC,0x0d5396
0d538c  LAB_0d538c: movb 0xcbd7,0xff1c
0d5390  mov r12,#0x1
0d5392  mov 0xf5f4,r12
0d5396  LAB_0d5396: movb 0xcd50,0xff1c
0d539a  movb 0xcd27,0xff1c
0d539e  bclr 0xfd78.0x2
0d53a0  rets
*/

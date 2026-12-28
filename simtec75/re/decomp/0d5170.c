// obd_config_fault_46 @ 0d5170  (196 bytes)

/* Task 0x20, every 100 ms (pointer 92f78): is the ECU coded? Fault 0x46 (P0602) gets a symptom made
   of 1 (boot area byte 03D00 is blank, not calibration 73D00 as older text said), 2 (no VIN,
   FD48.6), 4 (no gearbox coding, FD74.6), or 8 (no tyre size, FD48.7). Fault 0x47 (P0610) comes
   when the top speed limit is not set (FD48.8 off) although gearbox or CAN coding exists (0xCBBD,
   0xCBBE, 0xC7AA, 0xC7AB) or FD32.11 is on. When fine, both codes are deleted at once. Also runs
   0d544c, the knock check hold 0xCA71, 0b69ce and 0d54ba */

void obd_config_fault_46(void)

{
  char cVar1;
  
  cVar1 = DAT_003d00 == -1;
  if ((DAT_00fd48 & 0x40) == 0) {
    cVar1 = cVar1 + '\x02';
  }
  if ((DAT_00fd74 & 0x40) == 0) {
    cVar1 = cVar1 + '\x04';
  }
  else if ((DAT_00fd48 & 0x80) == 0) {
    cVar1 = '\b';
  }
  if (cVar1 == '\0') {
    obd_dtc_clear(0x46);
    DAT_00e2da = DAT_00e2da | 0x20;
    DAT_00e1d8 = DAT_00e1d8 & 0xffbf;
  }
  else {
    obd_fault_report(0x46,cVar1);
    DAT_00fda6 = DAT_00fda6 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
  }
  if (((DAT_00fd48 & 0x100) == 0) &&
     ((((DAT_00cbbd != -1 || (DAT_00cbbe != -1)) || (DAT_00c7aa != -1)) ||
      ((DAT_00c7ab != -1 || ((DAT_00fd32 & 0x800) != 0)))))) {
    cVar1 = '\x01';
  }
  else {
    cVar1 = '\0';
  }
  if (cVar1 == '\0') {
    obd_dtc_clear(0x47);
  }
  else {
    obd_fault_report(0x47,cVar1);
    DAT_00fda6 = DAT_00fda6 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  }
  sys_slot_dispatch();
  if (v_knk_diag_hold != '\0') {
    v_knk_diag_hold = v_knk_diag_hold + -1;
  }
  obd_blink_timers_dec();
  io_p8_2_rpm_switch();
  return;
}


/* ---- disassembly ----
0d5170  movb RL1,#0x0
0d5172  extp 0x0, #0x1
0d5176  movb RL2,0x3d00
0d517a  cmpb RL2,#0xff
0d517e  jmpr cc_NE,0x0d5182
0d5180  movb RL1,#0x1
0d5182  LAB_0d5182: jb 0xfd48.0x6,0x0d5188
0d5186  addb RL1,#0x2
0d5188  LAB_0d5188: jb 0xfd74.0x6,0x0d5190
0d518c  addb RL1,#0x4
0d518e  jmpr cc_UC,0x0d5196
0d5190  LAB_0d5190: jb 0xfd48.0x7,0x0d5196
0d5194  movb RL1,#0x8
0d5196  LAB_0d5196: cmpb RL1,#0x0
0d5198  jmpr cc_EQ,0x0d51ae
0d519a  mov [-r0],r1
0d519c  mov r12,#0x46
0d51a0  mov r1,[r0+]
0d51a2  movbz r13,RL1
0d51a4  calls 0x0b6f98
0d51a8  bmov 0xfda6.0x6,0xfd9c.0x1
0d51ac  jmpr cc_UC,0x0d51c6
0d51ae  LAB_0d51ae: mov r12,#0x46
0d51b2  calls 0x0b75cc
0d51b6  movb RL1,#0x20
0d51ba  orb 0xe2da,RL1
0d51be  mov r12,#0xffbf
0d51c2  and 0xe1d8,r12
0d51c6  LAB_0d51c6: jb 0xfd48.0x8,0x0d51fa
0d51ca  movb RL1,0xcbbd
0d51ce  cmpb RL1,#0xff
0d51d2  jmpr cc_C,0x0d51f6
0d51d4  movb RL2,0xcbbe
0d51d8  cmpb RL2,#0xff
0d51dc  jmpr cc_C,0x0d51f6
0d51de  movb RL3,0xc7aa
0d51e2  cmpb RL3,#0xff
0d51e6  jmpr cc_C,0x0d51f6
0d51e8  movb RL4,0xc7ab
0d51ec  cmpb RL4,#0xff
0d51f0  jmpr cc_C,0x0d51f6
0d51f2  jnb 0xfd32.0xb,0x0d51fa
0d51f6  LAB_0d51f6: movb RL1,#0x1
0d51f8  jmpr cc_UC,0x0d51fc
0d51fa  LAB_0d51fa: movb RL1,#0x0
0d51fc  LAB_0d51fc: cmpb RL1,#0x0
0d51fe  jmpr cc_EQ,0x0d5214
0d5200  mov [-r0],r1
0d5202  mov r12,#0x47
0d5206  mov r1,[r0+]
0d5208  movbz r13,RL1
0d520a  calls 0x0b6f98
0d520e  bmov 0xfda6.0x7,0xfd9c.0x1
0d5212  jmpr cc_UC,0x0d521c
0d5214  LAB_0d5214: mov r12,#0x47
0d5218  calls 0x0b75cc
0d521c  LAB_0d521c: calls 0x0d544c
0d5220  movb RL1,0xca71
0d5224  jmpr cc_EQ,0x0d522a
0d5226  addb 0xca71,0xff1e
0d522a  LAB_0d522a: calls 0x0b69ce
0d522e  calls 0x0d54ba
0d5232  rets
*/

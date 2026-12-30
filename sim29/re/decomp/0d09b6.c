// sens_pedal_diag_reset @ 0d09b6  (142 bytes)

/* Helper (0d0442/0d0448): clears pedal diag flags/timers 0xFD60/62/64, 0xD214..36, reloads
   brake-override timers 0xE2DF/E0, resets DTCs 0x2A..0x2F via 0ae63c */

void sens_pedal_diag_reset(void)

{
  ushort uVar1;
  
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xfeff;
  uVar1 = v_pedal_flags_a;
  v_pedal_flags_a = uVar1 & 0xfdff;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xffbf;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfdff;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfbff;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xfeff;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xbfff;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0x7fff;
  DAT_00d22a = 0;
  DAT_00d236 = 0;
  DAT_00d21e = 0;
  DAT_00d214 = 0;
  DAT_00d216 = 0;
  DAT_00d220 = 0;
  DAT_00d21a = 0;
  DAT_00d21c = 0;
  DAT_00d222 = 0;
  DAT_00d218 = 0;
  DAT_00d224 = 0;
  DAT_00d226 = 0;
  uVar1 = v_pedal_flags_b;
  v_pedal_flags_b = uVar1 & 0xff7f;
  DAT_00e2e0 = c_ped_brk_ovr_delay;
  DAT_00e2df = c_ped_brk_ovr_steady_t;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xffdf;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xffbf;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xfffb;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xfff7;
  uVar1 = v_mon_ped_flags;
  v_mon_ped_flags = uVar1 & 0xffef;
  obd_fault_status_clr(0x2d);
  obd_fault_status_clr(0x2c);
  obd_fault_status_clr(0x2b);
  obd_fault_status_clr(0x2f);
  obd_fault_status_clr(0x2e);
  obd_fault_status_clr(0x2a);
  return;
}


/* ---- disassembly ----
0d09b6  bclr 0xfd60.0x8
0d09b8  bclr 0xfd60.0x9
0d09ba  bclr 0xfd62.0x6
0d09bc  bclr 0xfd62.0x9
0d09be  bclr 0xfd62.0xa
0d09c0  bclr 0xfd62.0x8
0d09c2  bclr 0xfd62.0xe
0d09c4  bclr 0xfd62.0xf
0d09c6  mov 0xd22a,0xff1c
0d09ca  mov 0xd236,0xff1c
0d09ce  mov 0xd21e,0xff1c
0d09d2  mov 0xd214,0xff1c
0d09d6  mov 0xd216,0xff1c
0d09da  mov 0xd220,0xff1c
0d09de  mov 0xd21a,0xff1c
0d09e2  mov 0xd21c,0xff1c
0d09e6  mov 0xd222,0xff1c
0d09ea  mov 0xd218,0xff1c
0d09ee  mov 0xd224,0xff1c
0d09f2  mov 0xd226,0xff1c
0d09f6  bclr 0xfd62.0x7
0d09f8  movb RL4,0x190b
0d09fc  movb 0xe2e0,RL4
0d0a00  movb RL5,0x190a
0d0a04  movb 0xe2df,RL5
0d0a08  bclr 0xfd64.0x5
0d0a0a  bclr 0xfd64.0x6
0d0a0c  bclr 0xfd64.0x2
0d0a0e  bclr 0xfd64.0x3
0d0a10  bclr 0xfd64.0x4
0d0a12  mov r12,#0x2d
0d0a16  calls 0x0ae63c
0d0a1a  mov r12,#0x2c
0d0a1e  calls 0x0ae63c
0d0a22  mov r12,#0x2b
0d0a26  calls 0x0ae63c
0d0a2a  mov r12,#0x2f
0d0a2e  calls 0x0ae63c
0d0a32  mov r12,#0x2e
0d0a36  calls 0x0ae63c
0d0a3a  mov r12,#0x2a
0d0a3e  calls 0x0ae63c
0d0a42  ret
*/

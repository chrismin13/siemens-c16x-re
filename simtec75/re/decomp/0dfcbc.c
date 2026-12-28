// sys_pwr_hook_stopped_cyclic @ 0dfcbc  (126 bytes)

/* State 0, every pass (ignition on, engine stopped): fuel pump on or off as asked by 0xCBD2 or a
   diagnostic tool; every crank pulse switches the pump on for 0.2 s (0xF63A); crank sensor check.
   Hook of the state machine 097fb8 */

void sys_pwr_hook_stopped_cyclic(void)

{
  undefined4 uVar1;
  
  v_pwr_flags = v_pwr_flags & 0xfdff;
  uVar1 = lib_bitset_u32(0,0,10);
  DAT_00d0f8 = (ushort)((uint)uVar1 >> 0x10);
  DAT_00d0f6 = (ushort)uVar1;
  if ((DAT_00d0f6 & DAT_00d34a) == 0 && (DAT_00d0f8 & DAT_00d34c) == 0) {
    if (v_pump_off_req == '\0') {
LAB_0dfd1c:
      DAT_00d0f8 = (ushort)((uint)uVar1 >> 0x10);
      DAT_00d0f6 = (ushort)uVar1;
      fuel_pump_on();
      goto LAB_0dfd26;
    }
  }
  else {
    if ((bRam091809 & v_eng_flags) == 0) {
      DAT_00d0cd = 3;
      DAT_00d0ce = 0;
      diag_devctl_abort_e3(0);
      goto LAB_0dfd26;
    }
    uVar1 = lib_bitset_u32(0,0,10);
    if (((ushort)uVar1 & DAT_00d34e) != 0 || ((ushort)((uint)uVar1 >> 0x10) & DAT_00d350) != 0)
    goto LAB_0dfd1c;
  }
  DAT_00d0f8 = (ushort)((uint)uVar1 >> 0x10);
  DAT_00d0f6 = (ushort)uVar1;
  fuel_pump_off();
LAB_0dfd26:
  if ((v_crk_flags & 0x40) != 0) {
    v_pump_crank_tmr = 2;
    fuel_pump_on();
  }
  crk_sensor_monitor();
  return;
}


/* ---- disassembly ----
0dfcbc  bclr 0xfd8a.0x9
0dfcbe  mov r12,#0x0
0dfcc0  mov r13,#0x0
0dfcc2  mov r14,#0xa
0dfcc4  calls 0x0ae07a
0dfcc8  mov 0xd0f6,r4
0dfccc  mov 0xd0f8,r5
0dfcd0  and r4,0xd34a
0dfcd4  and r5,0xd34c
0dfcd8  or r4,r5
0dfcda  jmpr cc_EQ,0x0dfd16
0dfcdc  movbz r12,0x9809
0dfce0  and r12,0xfdbe
0dfce4  jmpr cc_EQ,0x0dfd06
0dfce6  mov r12,#0x0
0dfce8  mov r13,#0x0
0dfcea  mov r14,#0xa
0dfcec  calls 0x0ae07a
0dfcf0  mov 0xd0f6,r4
0dfcf4  mov 0xd0f8,r5
0dfcf8  and r4,0xd34e
0dfcfc  and r5,0xd350
0dfd00  or r4,r5
0dfd02  jmpr cc_EQ,0x0dfd22
0dfd04  jmpr cc_UC,0x0dfd1c
0dfd06  LAB_0dfd06: movb RL1,#0x3
0dfd08  movb 0xd0cd,RL1
0dfd0c  movb 0xd0ce,0xff1c
0dfd10  calls 0x0ae094
0dfd14  jmpr cc_UC,0x0dfd26
0dfd16  LAB_0dfd16: movb RL1,0xcbd2
0dfd1a  jmpr cc_NE,0x0dfd22
0dfd1c  LAB_0dfd1c: calls 0x0d4e32
0dfd20  jmpr cc_UC,0x0dfd26
0dfd22  LAB_0dfd22: calls 0x0d4ecc
0dfd26  LAB_0dfd26: jnb 0xfd8c.0x6,0x0dfd34
0dfd2a  mov r12,#0x2
0dfd2c  mov 0xf63a,r12
0dfd30  calls 0x0d4e32
0dfd34  LAB_0dfd34: calls 0x0b30ac
0dfd38  rets
*/

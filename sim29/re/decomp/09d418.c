// ac_press_rise_check @ 09d418  (26 bytes)

/* Called by 09cc72: returns PSW.C=1 if A/C pressure rise v_ac_press_rise (0xE01E) < map
   910ca(v_rpm_u8) (over-pressure/torque protection) */

void ac_press_rise_check(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  ushort uVar4;
  byte bVar5;
  
  uVar3 = v_rpm_u8;
  bVar5 = lib_map1d_u8_x8(0x50ca,uVar3);
  bVar1 = v_ac_press_rise;
  bVar2 = v_ac_press_rise;
  if (bVar5 == bVar2 || bVar5 < bVar1) {
    uVar4 = PSW;
    PSW = uVar4 & 0xffbf;
    return;
  }
  uVar4 = PSW;
  PSW = uVar4 | 0x40;
  return;
}


/* ---- disassembly ----
09d418  mov r12,#0x50ca
09d41c  movbz r13,0xe2c0
09d420  calls 0x0979ca
09d424  cmpb RL4,0xe01e
09d428  jmpr cc_ULE,0x09d42e
09d42a  bset 0xff10.0x6
09d42c  rets
09d42e  LAB_09d42e: bclr 0xff10.0x6
09d430  rets
*/

// cool_fan_init @ 0b61ae  (82 bytes)

/* Sets up the cooling fan at start: reads the fan layout (0d3f38), and for a fan with speed control
   (0xFD76.9) starts the output P8.1 on CC17 with a period of 18750 ticks = 100 ms and duty 0; then
   runs the fan control 0b623a once. This car has relay fans (cal 0x70830 low bits = 2: 0xFD76.8 =
   1, 0xFD76.9 = 0), so the speed-control part is dormant */

void cool_fan_init(void)

{
  sys_config_cal_830();
  if ((DAT_00fd76 & 0x200) != 0) {
    CC17IC = 0;
    P8 = P8 | 2;
    DP8 = DP8 & 0xfffd | 2;
    DAT_00f726 = 0x493e;
    DAT_00f728 = 0;
    CC17 = T8 + 0x493e;
    __atomic(1);
    CCM4 = CCM4 & 0xff2f | 0xf0;
    T3IC = 0x51;
  }
  cool_fan_ctrl();
  return;
}


/* ---- disassembly ----
0b61ae  calls 0x0d3f38
0b61b2  jnb 0xfd76.0x9,0x0b61fa
0b61b6  extr #0x2
0b61b8  mov 0xf162,#0x0
0b61bc  bclr 0xffd6.0x1
0b61be  bset 0xffd4.0x1
0b61c0  bset 0xffd6.0x1
0b61c2  mov r12,#0x493e
0b61c6  mov 0xf726,r12
0b61ca  mov r13,0xf726
0b61ce  mov r15,#0x0
0b61d0  mulu r13,r15
0b61d2  mov r13,0xfe0c
0b61d6  mov r14,0xff1c
0b61da  mov 0xf728,r13
0b61de  mov r14,0xf726
0b61e2  sub r14,0xf728
0b61e6  add r14,0xf052
0b61ea  mov 0xfe62,r14
0b61ee  atomic #0x1
0b61f0  bfldl 0xff22,#0xd0,#0xf0
0b61f4  extr #0x1
0b61f6  mov 0xff62,#0x51
0b61fa  LAB_0b61fa: calls 0x0b623a
0b61fe  rets
*/

// crk_rpm_stall_reset @ 0cd026  (58 bytes)

/* Stall hook (0ddcb2): identical reset of RPM 0xD198/9A/9C, 0xE2C0..C2 and period ring 0xD1A0[0..3]
    */

void crk_rpm_stall_reset(void)

{
  short sVar1;
  
  v_rpm_u16_copy = 0;
  v_rpm_x8 = 0;
  v_rpm_u8 = 0;
  v_rpm_u16 = 0;
  sVar1 = 0;
  do {
    *(undefined2 *)((int3)&v_crk_seg_ring + (uint3)(ushort)(sVar1 << 1)) = 0xffff;
    sVar1 = sVar1 + 1;
  } while (sVar1 < 4);
  v_crk_seg_period_sc = 0xffff;
  DAT_00d1aa = 0xffff;
  DAT_00d1a8 = 0xffff;
  DAT_00e2c2 = 0;
  v_rpm_accel_s8 = 0;
  return;
}


/* ---- disassembly ----
0cd026  mov 0xd19c,0xff1c
0cd02a  mov 0xd19a,0xff1c
0cd02e  movb 0xe2c0,0xff1c
0cd032  mov 0xd198,0xff1c
0cd036  mov r12,#0x0
0cd038  LAB_0cd038: mov r4,0xff1e
0cd03c  mov r5,r12
0cd03e  shl r5,#0x1
0cd040  mov [r5+#0xd1a0],r4
0cd044  add r12,#0x1
0cd046  cmp r12,#0x4
0cd048  jmpr cc_SLT,0x0cd038
0cd04a  mov 0xd19e,0xff1e
0cd04e  mov 0xd1aa,0xff1e
0cd052  mov 0xd1a8,0xff1e
0cd056  movb 0xe2c2,0xff1c
0cd05a  movb 0xe2c1,0xff1c
0cd05e  rets
*/

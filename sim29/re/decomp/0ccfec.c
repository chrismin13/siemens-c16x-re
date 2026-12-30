// crk_rpm_boot_init @ 0ccfec  (58 bytes)

/* Boot init (0dd90c): zeros RPM variables 0xD198/9A/9C, 0xE2C0..C2 and fills 180 deg period ring
   0xD1A0[0..3], 0xD19E/A8/AA=0xFFFF */

void crk_rpm_boot_init(void)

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
0ccfec  mov 0xd19c,0xff1c
0ccff0  mov 0xd19a,0xff1c
0ccff4  movb 0xe2c0,0xff1c
0ccff8  mov 0xd198,0xff1c
0ccffc  mov r12,#0x0
0ccffe  LAB_0ccffe: mov r4,0xff1e
0cd002  mov r5,r12
0cd004  shl r5,#0x1
0cd006  mov [r5+#0xd1a0],r4
0cd00a  add r12,#0x1
0cd00c  cmp r12,#0x4
0cd00e  jmpr cc_SLT,0x0ccffe
0cd010  mov 0xd19e,0xff1e
0cd014  mov 0xd1aa,0xff1e
0cd018  mov 0xd1a8,0xff1e
0cd01c  movb 0xe2c2,0xff1c
0cd020  movb 0xe2c1,0xff1c
0cd024  rets
*/

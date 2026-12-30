// tq_antijerk_boot_init @ 0d7838  (14 bytes)

/* Boot init (0dd90c): seeds observer RPM 0xD316 = v_rpm (0xD198) and fractional part 0xD314 = 0 */

void tq_antijerk_boot_init(void)

{
  undefined2 uVar1;
  
  uVar1 = v_rpm_u16;
  v_tq_antijerk_rpm_obs = uVar1;
  DAT_00d314 = 0;
  return;
}


/* ---- disassembly ----
0d7838  mov r4,0xd198
0d783c  mov 0xd316,r4
0d7840  mov 0xd314,0xff1c
0d7844  rets
*/

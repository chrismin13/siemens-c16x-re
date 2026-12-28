// idle_adapt_rpm_scale @ 0bb506  (98 bytes)

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* task 0x81 (10 ms Q2): multiplies learned cells 0xD384..0xD38A by rpm curve 0x91AF0 (1.0 <=1250
   rpm, 0.30 at 2000, 0 at 3000) -> 0xD392..0xD398; gates 0xD39A on A/C on (FD70.8) or FD2A.5; feeds
   0d3634 */

void idle_adapt_rpm_scale(void)

{
  undefined2 uVar1;
  
  uVar1 = lib_map1d_u16_x16(0x9af0,v_rpm);
  v_idle_adapt_0_rpm = lib_mul_s16_u16_shr16(_v_idle_adapt_0,uVar1);
  v_idle_adapt_1_rpm = lib_mul_s16_u16_shr16(v_idle_adapt_1,uVar1);
  v_idle_adapt_2_rpm = lib_mul_s16_u16_shr16(_v_idle_adapt_2,uVar1);
  v_idle_adapt_ac_used = lib_mul_s16_u16_shr16(_v_idle_adapt_ac_f,uVar1);
  v_idle_adapt_ac_rpm = v_idle_adapt_ac_used;
  if (((v_tq_flags & 0x100) == 0) && ((DAT_00fd2a & 0x20) == 0)) {
    v_idle_adapt_ac_used = 0;
  }
  return;
}


/* ---- disassembly ----
0bb506  mov [-r0],r8
0bb508  mov r12,#0x9af0
0bb50c  mov r13,0xe15a
0bb510  calls 0x0a363a
0bb514  mov r8,r4
0bb516  mov r12,0xd384
0bb51a  mov r13,r8
0bb51c  calls 0x0a4a42
0bb520  mov 0xd392,r4
0bb524  mov r12,0xd386
0bb528  mov r13,r8
0bb52a  calls 0x0a4a42
0bb52e  mov 0xd394,r4
0bb532  mov r12,0xd388
0bb536  mov r13,r8
0bb538  calls 0x0a4a42
0bb53c  mov 0xd396,r4
0bb540  mov r12,0xd38a
0bb544  mov r13,r8
0bb546  calls 0x0a4a42
0bb54a  mov 0xd398,r4
0bb54e  jb 0xfd70.0x8,0x0bb556
0bb552  jnb 0xfd2a.0x5,0x0bb560
0bb556  LAB_0bb556: mov r8,0xd398
0bb55a  mov 0xd39a,r8
0bb55e  jmpr cc_UC,0x0bb564
0bb560  LAB_0bb560: mov 0xd39a,0xff1c
0bb564  LAB_0bb564: mov r8,[r0+]
0bb566  rets
*/

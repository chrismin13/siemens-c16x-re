// obd_scale_temp_unused @ 0cb716  (24 bytes)

/* [unused] No caller and no pointer in the program. Turns an ECU temperature into the OBD form:
   X*96/128-8 = °C+40; the used twin is 0cdd1a */

void obd_scale_temp_unused(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = lib_mul_u8_shr7_sat(param_1,0x60);
  lib_sub_sat_u8(uVar1,8);
  return;
}


/* ---- disassembly ----
0cb716  mov r12,r12
0cb718  mov r1,r12
0cb71a  movbz r12,RL1
0cb71c  mov r13,#0x60
0cb720  calls 0x0a4ae0
0cb724  movbz r12,RL4
0cb726  mov r13,#0x8
0cb728  calls 0x0a4e94
0cb72c  rets
*/

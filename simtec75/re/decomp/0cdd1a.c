// diag_scale_temp_obd @ 0cdd1a  (24 bytes)

/* converts Simtec temp (raw*0.75-48 C) to OBD temp (C+40): sat(raw*96/128 - 8) */

void diag_scale_temp_obd(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = lib_mul_u8_shr7_sat(param_1,0x60);
  lib_sub_sat_u8(uVar1,8);
  return;
}


/* ---- disassembly ----
0cdd1a  mov r12,r12
0cdd1c  mov r1,r12
0cdd1e  movbz r12,RL1
0cdd20  mov r13,#0x60
0cdd24  calls 0x0a4ae0
0cdd28  movbz r12,RL4
0cdd2a  mov r13,#0x8
0cdd2c  calls 0x0a4e94
0cdd30  rets
*/

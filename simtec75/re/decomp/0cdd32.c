// diag_scale_ign_obd @ 0cdd32  (28 bytes)

/* called by diag_pid_read: converts internal spark byte to OBD scaling: (128-x)*95>>8 */

void diag_scale_ign_obd(undefined1 param_1)

{
  undefined1 uVar1;
  
  uVar1 = lib_sub_sat_u8(0x80,param_1);
  lib_mul_u8_shr8(uVar1,0x5f);
  return;
}


/* ---- disassembly ----
0cdd32  mov [-r0],r12
0cdd34  mov r12,#0x80
0cdd38  mov r13,[r0+]
0cdd3a  mov r1,r13
0cdd3c  movbz r13,RL1
0cdd3e  calls 0x0a4e94
0cdd42  movbz r12,RL4
0cdd44  mov r13,#0x5f
0cdd48  calls 0x0a4ad0
0cdd4c  rets
*/

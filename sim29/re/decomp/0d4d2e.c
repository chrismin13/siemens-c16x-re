// cam_oil_temp_init @ 0d4d2e  (22 bytes)

/* VVT init (0bcfd2): looks up VVT oil/solenoid temp 0xE326 from 10x10 oil-temp 0xE2D4 x ECT 0xE30E
   map 9394a (0xFDA82) (S75 cam_sol_temp_init 0ab43a) */

void cam_oil_temp_init(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  uVar2 = DAT_00e2d4;
  uVar1 = v_ect;
  uVar2 = lib_map2d_u8_x8y8(0x794a,uVar2,uVar1);
  v_cam_oil_temp = uVar2;
  return;
}


/* ---- disassembly ----
0d4d2e  mov r12,#0x794a
0d4d32  movbz r13,0xe2d4
0d4d36  movbz r14,0xe30e
0d4d3a  calls 0x0978a6
0d4d3e  movb 0xe326,RL4
0d4d42  rets
*/

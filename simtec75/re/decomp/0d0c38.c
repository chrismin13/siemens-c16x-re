// tq_loss_cam_calc @ 0d0c38  (52 bytes)

/* CORRECTS tq_loss_aux_calc in 11_tq.tsv: called by 0d35fe; computes cam-phasing pumping-loss term
   0xE4EC = map 0x92288(rpm, MAP 0xD702) * (map 0x92294(cam_in 0xD41E, cam_ex 0xD552) - 0x8000) >>
   15; double-disabled in SA58300A (0x7C800 all 0, 0x7E112 all 32768) */

void tq_loss_cam_calc(void)

{
  undefined2 uVar1;
  short sVar2;
  
  uVar1 = lib_map2d_u16_x16y16(0xa288,v_rpm,v_air_p_man);
  sVar2 = lib_map2d_u16_x8y8(0xa294,v_cam_in_pos_filt,v_cam_ex_pos_filt);
  v_tq_loss_aux = lib_mul_s16_u16_shr15_sat(sVar2 + -0x8000,uVar1);
  return;
}


/* ---- disassembly ----
0d0c38  mov r12,#0xa288
0d0c3c  mov r13,0xe15a
0d0c40  mov r14,0xd702
0d0c44  calls 0x0a3ec4
0d0c48  mov [-r0],r4
0d0c4a  mov r12,#0xa294
0d0c4e  movbz r13,0xd41e
0d0c52  movbz r14,0xd552
0d0c56  calls 0x0a3b5c
0d0c5a  mov r12,r4
0d0c5c  add r12,#0x8000
0d0c60  mov r13,[r0+]
0d0c62  calls 0x0a4a5a
0d0c66  mov 0xe4ec,r4
0d0c6a  rets
*/

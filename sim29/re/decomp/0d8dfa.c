// tq_loss_coolant @ 0d8dfa  (54 bytes)

/* slow slot (0d394c): coolant/oil friction loss v_tq_loss_ect (0xD378) = split2d 0xFE8CE(ECT
   0xE30E, 0xE2D4)-0x8000 (S75 0d379a) */

void tq_loss_coolant(void)

{
  undefined1 uVar1;
  short sVar2;
  
  uVar1 = v_ect;
  lib_axis_set_a_u8(0xa21,0x3d,uVar1);
  uVar1 = DAT_00e2d4;
  lib_axis_set_b_u8(0xc7d,0x3d,uVar1);
  sVar2 = lib_split2d_u16(0x28ce,0x3f);
  v_tq_loss_ect = sVar2 + -0x8000;
  return;
}


/* ---- disassembly ----
0d8dfa  mov r12,#0xa21
0d8dfe  mov r13,#0x3d
0d8e02  movbz r14,0xe30e
0d8e06  calls 0x0973ea
0d8e0a  mov r12,#0xc7d
0d8e0e  mov r13,#0x3d
0d8e12  movbz r14,0xe2d4
0d8e16  calls 0x09738c
0d8e1a  mov r12,#0x28ce
0d8e1e  mov r13,#0x3f
0d8e22  calls 0x0974f2
0d8e26  add r4,#0x8000
0d8e2a  mov 0xd378,r4
0d8e2e  rets
*/

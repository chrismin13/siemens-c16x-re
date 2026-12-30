// lam_o2_diag_arb_boot_init @ 0c6354  (28 bytes)

/* Boot init (0dd90c): initializes O2 diagnostic time-multiplex arbiter (0xE24A=1, 0xE24B=0xF1EE4,
   0xFD4A.8=0/.9=1) */

void lam_o2_diag_arb_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  DAT_00e24a = 1;
  DAT_00e24b = DAT_0f1ee4;
  uVar1 = DAT_00cf10;
  DAT_00d038 = uVar1;
  uVar2 = v_lam_flags_a;
  v_lam_flags_a = uVar2 & 0xfeff;
  uVar2 = v_lam_flags_a;
  v_lam_flags_a = uVar2 | 0x200;
  return;
}


/* ---- disassembly ----
0c6354  movb RL4,#0x1
0c6356  movb 0xe24a,RL4
0c635a  movb RL5,0x1ee4
0c635e  movb 0xe24b,RL5
0c6362  mov r4,0xcf10
0c6366  mov 0xd038,r4
0c636a  bclr 0xfd4a.0x8
0c636c  bset 0xfd4a.0x9
0c636e  rets
*/

// lam_o2_diag_arb_crank_init @ 0c6370  (28 bytes)

/* Crank init (0ddd88): re-initializes O2 diagnostic time-multiplex arbiter (identical to 0c6354) */

void lam_o2_diag_arb_crank_init(void)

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
0c6370  movb RL4,#0x1
0c6372  movb 0xe24a,RL4
0c6376  movb RL5,0x1ee4
0c637a  movb 0xe24b,RL5
0c637e  mov r4,0xcf10
0c6382  mov 0xd038,r4
0c6386  bclr 0xfd4a.0x8
0c6388  bset 0xfd4a.0x9
0c638a  rets
*/

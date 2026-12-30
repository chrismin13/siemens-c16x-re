// lam_htr1_run_init @ 0c6882  (66 bytes)

/* Start-to-run init (0dde06): initializes upstream O2 heater 1 preheat duty (0x933A0/0x933AC),
   state 0xD03A=1, arms 10 ms timer 7 (0xF7E0=1) */

void lam_htr1_run_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  
  uVar2 = v_lam_flags_b;
  v_lam_flags_b = uVar2 & 0xfffd;
  uVar3 = v_ect;
  uVar1 = v_iat;
  uVar3 = lib_map2d_u8_x8y8(0x73a0,uVar3,uVar1);
  DAT_00e24e = uVar3;
  uVar3 = lib_map1d_u8_x8(0x73ac,uVar3);
  DAT_00e24f = uVar3;
  DAT_00d03e = uVar3;
  v_lam_htr1_state = 1;
  if (DAT_0f1e94 != '\0') {
    DAT_00e250 = DAT_0f1e94;
    DAT_00f7e0 = 1;
  }
  return;
}


/* ---- disassembly ----
0c6882  bclr 0xfd4c.0x1
0c6884  mov r12,#0x73a0
0c6888  movbz r13,0xe30e
0c688c  movbz r14,0xe311
0c6890  calls 0x0978a6
0c6894  movb 0xe24e,RL4
0c6898  mov r12,#0x73ac
0c689c  movbz r13,RL4
0c689e  calls 0x0979ca
0c68a2  movb 0xe24f,RL4
0c68a6  movb 0xd03e,RL4
0c68aa  mov r4,#0x1
0c68ac  mov 0xd03a,r4
0c68b0  movb RL4,0x1e94
0c68b4  cmpb RL4,#0x0
0c68b6  jmpr cc_ULE,0x0c68c2
0c68b8  movb 0xe250,RL4
0c68bc  mov r4,#0x1
0c68be  mov 0xf7e0,r4
0c68c2  LAB_0c68c2: rets
*/

// lam_htr2_run_init @ 0c6f46  (98 bytes)

/* Start-to-run init (0dde06): initializes downstream O2 heater 2 dewpoint energy (0x933DE), preheat
   duty (0x933EA/0x933FE), state 0xCF52=1, 1 s divider 0xE251=100 */

void lam_htr2_run_init(void)

{
  undefined1 uVar1;
  ushort uVar2;
  undefined1 uVar3;
  short sVar4;
  
  uVar2 = v_lam_flags_b;
  v_lam_flags_b = uVar2 & 0xffdf;
  DAT_00cf5c = 0;
  uVar3 = v_ect_at_start;
  uVar1 = v_iat_at_start;
  sVar4 = lib_map2d_u16_x8y8(0x73de,uVar3,uVar1);
  DAT_00cf5a = sVar4 + -0x8000;
  uVar3 = lib_map1d_u8_x16(0x73ea,sVar4);
  DAT_00cf5e = uVar3;
  DAT_00cf56 = uVar3;
  sVar4 = DAT_00cf5a;
  uVar3 = lib_map1d_u8_x16((short)&m_starter_hold_delay_data,sVar4 + -0x8000);
  DAT_00cf5f = uVar3;
  v_lam_htr2_state = 1;
  DAT_00e251 = 100;
  DAT_00e252 = DAT_0f1e93;
  uVar2 = v_lam_flags_b;
  v_lam_flags_b = uVar2 & 0xffbf;
  return;
}


/* ---- disassembly ----
0c6f46  bclr 0xfd4c.0x5
0c6f48  movb 0xcf5c,0xff1c
0c6f4c  mov r12,#0x73de
0c6f50  movbz r13,0xe310
0c6f54  movbz r14,0xe313
0c6f58  calls 0x097e3e
0c6f5c  add r4,#0x8000
0c6f60  mov 0xcf5a,r4
0c6f64  mov r12,#0x73ea
0c6f68  mov r13,r4
0c6f6a  add r13,#0x8000
0c6f6e  calls 0x098116
0c6f72  movb 0xcf5e,RL4
0c6f76  movb 0xcf56,RL4
0c6f7a  mov r12,#0x73fe
0c6f7e  mov r13,0xcf5a
0c6f82  add r13,#0x8000
0c6f86  calls 0x098116
0c6f8a  movb 0xcf5f,RL4
0c6f8e  mov r4,#0x1
0c6f90  mov 0xcf52,r4
0c6f94  movb RL4,#0x64
0c6f98  movb 0xe251,RL4
0c6f9c  movb RL5,0x1e93
0c6fa0  movb 0xe252,RL5
0c6fa4  bclr 0xfd4c.0x6
0c6fa6  rets
*/

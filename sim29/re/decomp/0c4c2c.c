// lam_nvm_restore @ 0c4c2c  (68 bytes)

/* Boot init (0c4b02): restores LTFT, post-cat trim, and O2/cat learned bytes from warm-RAM/NVM
   mirror 0xC32E..0xC338 & 0xC27E..0xC27F into 0xCE3E..0xCF8C */

void lam_nvm_restore(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar2 = v_lam_ltft_mult_a_nvm;
  DAT_00ce48 = uVar2;
  uVar2 = v_lam_ltft_mult_b_nvm;
  DAT_00ce4a = uVar2;
  uVar2 = DAT_00c332;
  DAT_00ce54 = uVar2;
  uVar2 = v_lam_ltft_add_nvm;
  DAT_00ce3e = uVar2;
  uVar2 = v_lam_postcat_trim_nvm;
  v_lam_postcat_trim_lt = uVar2;
  uVar2 = DAT_00c338;
  DAT_00ce98 = uVar2;
  uVar3 = v_lam_flags_a;
  v_lam_flags_a = uVar3 | 0x20;
  uVar1 = DAT_00c27e;
  DAT_00cf78 = uVar1;
  uVar1 = DAT_00c27f;
  DAT_00cf8c = uVar1;
  return;
}


/* ---- disassembly ----
0c4c2c  mov r4,0xc32e
0c4c30  mov 0xce48,r4
0c4c34  mov r5,0xc330
0c4c38  mov 0xce4a,r5
0c4c3c  mov r2,0xc332
0c4c40  mov 0xce54,r2
0c4c44  mov r3,0xc334
0c4c48  mov 0xce3e,r3
0c4c4c  mov r1,0xc336
0c4c50  mov 0xce88,r1
0c4c54  mov r2,0xc338
0c4c58  mov 0xce98,r2
0c4c5c  bset 0xfd4a.0x5
0c4c5e  movb RL4,0xc27e
0c4c62  movb 0xcf78,RL4
0c4c66  movb RL5,0xc27f
0c4c6a  movb 0xcf8c,RL5
0c4c6e  rets
*/

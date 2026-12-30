// lam_nvm_save @ 0c4c70  (70 bytes)

/* KL15-off (0c48e0): blends post-cat trim via 0c50d4 and saves 0xCE3E..0xCF8C back into
   warm-RAM/NVM mirror 0xC32E..0xC338 & 0xC27E..0xC27F */

void lam_nvm_save(void)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  uVar1 = DAT_00ce3e;
  v_lam_ltft_add_nvm = uVar1;
  uVar1 = DAT_00ce48;
  v_lam_ltft_mult_a_nvm = uVar1;
  uVar1 = DAT_00ce4a;
  v_lam_ltft_mult_b_nvm = uVar1;
  uVar1 = DAT_00ce54;
  DAT_00c332 = uVar1;
  lam_postcat_nvm_blend();
  uVar1 = v_lam_postcat_trim_lt;
  v_lam_postcat_trim_nvm = uVar1;
  uVar1 = DAT_00ce98;
  DAT_00c338 = uVar1;
  uVar2 = DAT_00cf78;
  DAT_00c27e = uVar2;
  uVar2 = DAT_00cf8c;
  DAT_00c27f = uVar2;
  return;
}


/* ---- disassembly ----
0c4c70  mov r4,0xce3e
0c4c74  mov 0xc334,r4
0c4c78  mov r5,0xce48
0c4c7c  mov 0xc32e,r5
0c4c80  mov r2,0xce4a
0c4c84  mov 0xc330,r2
0c4c88  mov r3,0xce54
0c4c8c  mov 0xc332,r3
0c4c90  calls 0x0c50d4
0c4c94  mov r4,0xce88
0c4c98  mov 0xc336,r4
0c4c9c  mov r5,0xce98
0c4ca0  mov 0xc338,r5
0c4ca4  movb RL4,0xcf78
0c4ca8  movb 0xc27e,RL4
0c4cac  movb RL5,0xcf8c
0c4cb0  movb 0xc27f,RL5
0c4cb4  rets
*/

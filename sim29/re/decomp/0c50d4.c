// lam_postcat_nvm_blend @ 0c50d4  (22 bytes)

/* Blends current post-cat trim 0xCE8A into long-term NVM value 0xCE88 via lib_lerp_s16(...,
   0xF18CC) at KL15-off (0c4c70) */

void lam_postcat_nvm_blend(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  
  uVar2 = v_lam_postcat_trim_lt;
  uVar1 = v_lam_postcat_trim;
  uVar2 = lib_lerp_s16(uVar2,uVar1,DAT_0f18cc);
  v_lam_postcat_trim_lt = uVar2;
  return;
}


/* ---- disassembly ----
0c50d4  mov r12,0xce88
0c50d8  mov r13,0xce8a
0c50dc  mov r14,0x18cc
0c50e0  calls 0x0985e2
0c50e4  mov 0xce88,r4
0c50e8  rets
*/

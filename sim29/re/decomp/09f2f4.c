// diag_hist_manual_reset @ 09f2f4  (40 bytes)

/* Called by KWP $31 RID 0xFC (0a27d4): at idle (0xFD30.8) triggers full 4-slot history reset via
   09fac2 (flag 0xFD1C.6) */

undefined1 diag_hist_manual_reset(undefined2 param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar2 = 2;
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x100) != 0) && ((char)param_1 == '\0')) {
    uVar1 = v_baro_hist_flags;
    v_baro_hist_flags = uVar1 | 0x40;
    diag_hist_slot_sm(param_1);
    uVar1 = v_baro_hist_flags;
    if ((uVar1 & 0x40) == 0) {
      uVar2 = 1;
    }
    else {
      uVar1 = v_baro_hist_flags;
      v_baro_hist_flags = uVar1 & 0xffbf;
    }
  }
  return uVar2;
}


/* ---- disassembly ----
09f2f4  mov [-r0],r12
09f2f6  mov [-r0],r6
09f2f8  movb RL6,#0x2
09f2fa  jnb 0xfd30.0x8,0x09f314
09f2fe  mov r4,r12
09f300  cmpb RL4,#0x0
09f302  jmpr cc_NE,0x09f314
09f304  bset 0xfd1c.0x6
09f306  calls 0x09fac2
09f30a  jnb 0xfd1c.0x6,0x09f312
09f30e  bclr 0xfd1c.0x6
09f310  jmpr cc_UC,0x09f314
09f312  LAB_09f312: movb RL6,#0x1
09f314  LAB_09f314: movb RL4,RL6
09f316  mov r6,[r0+]
09f318  add r0,#0x2
09f31a  rets
*/

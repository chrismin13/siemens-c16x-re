// misf_prep_state_reset @ 0cc58e  (44 bytes)

/* Helper (0cbca8/0cbcdc): initializes 0xE286..88=0x3F, clears 0xE289/8A, 0xFD56.11, 0xD182=0,
   0xD17A=0xFFFF */

void misf_prep_state_reset(void)

{
  ushort uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    (&v_misf_ign_hist)[bVar2] = 0x3f;
    bVar2 = bVar2 + 1;
  } while (bVar2 < 3);
  DAT_00e289 = 0;
  DAT_00e28a = 0;
  uVar1 = v_misf_flags_b;
  v_misf_flags_b = uVar1 & 0xf7ff;
  v_misf_thresh_blend = 0;
  v_mon_crk_period = 0xffff;
  return;
}


/* ---- disassembly ----
0cc58e  mov [-r0],r6
0cc590  movb RL6,#0x0
0cc592  LAB_0cc592: movb RL4,#0x3f
0cc596  movbz r5,RL6
0cc598  movb [r5+#0xe286],RL4
0cc59c  addb RL6,#0x1
0cc59e  movbz r4,RL6
0cc5a0  cmp r4,#0x2
0cc5a2  jmpr cc_SLE,0x0cc592
0cc5a4  movb 0xe289,0xff1c
0cc5a8  movb 0xe28a,0xff1c
0cc5ac  bclr 0xfd56.0xb
0cc5ae  mov 0xd182,0xff1c
0cc5b2  mov 0xd17a,0xff1e
0cc5b6  mov r6,[r0+]
0cc5b8  ret
*/

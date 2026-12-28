// misf_adapt_reset @ 0cab6c  (30 bytes)

/* zeroes wheel corrections 0xE3D0[4], clears 0xFD64.0, sets 0xE3CE = cal 0x70532 << 4 */

void misf_adapt_reset(void)

{
  bool bVar1;
  short sVar2;
  
  sVar2 = 0;
  do {
    *(undefined2 *)((int3)&v_misf_wheel_corr + (uint3)(ushort)(sVar2 << 1)) = 0;
    bVar1 = sVar2 < 3;
    sVar2 = sVar2 + 1;
  } while (bVar1);
  v_misf_ols_ped_flags = v_misf_ols_ped_flags & 0xfffe;
  v_misf_adapt_rem = c_misf_adapt_max_err << 4;
  return;
}


/* ---- disassembly ----
0cab6c  mov r12,#0x0
0cab6e  LAB_0cab6e: mov r13,#0x0
0cab70  mov r14,r12
0cab72  shl r14,#0x1
0cab74  mov [r14+#0xe3d0],r13
0cab78  cmpi1 r12,#0x3
0cab7a  jmpr cc_SLT,0x0cab6e
0cab7c  bclr 0xfd64.0x0
0cab7e  mov r12,0x532
0cab82  shl r12,#0x4
0cab84  mov 0xe3ce,r12
0cab88  rets
*/

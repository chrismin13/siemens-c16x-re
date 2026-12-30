// lam_postcat_trim_hold @ 0c53c4  (14 bytes)

/* Resets post-cat integrator [0xCE28+0x6A] and active flags 0xFDB2.3/.5/.6 when inhibited
   (0xFDB4.13) */

void lam_postcat_trim_hold(short param_1)

{
  ushort uVar1;
  
  *(undefined2 *)((uint3)(param_1 + 0x6aU & 0x3fff) + 0xf0000) = 0;
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xffbf;
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xfff7;
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xffdf;
  return;
}


/* ---- disassembly ----
0c53c4  mov r4,#0x0
0c53c6  mov [r12+#0x6a],r4
0c53ca  bclr 0xfdb2.0x6
0c53cc  bclr 0xfdb2.0x3
0c53ce  bclr 0xfdb2.0x5
0c53d0  ret
*/

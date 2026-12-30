// ign_coil_diag_clr @ 0b4108  (38 bytes)

/* Clear latched 2-coil primary fault status bits 0xF896..9A.0/.1 and 0xFD9E.8/.9 (called by 0ddcb2)
    */

void ign_coil_diag_clr(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00f89a;
  DAT_00f89a = uVar1 & 0xfffe;
  uVar1 = DAT_00f898;
  DAT_00f898 = uVar1 & 0xfffe;
  uVar1 = DAT_00f896;
  DAT_00f896 = uVar1 & 0xfffe;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xfdff;
  uVar1 = DAT_00f89a;
  DAT_00f89a = uVar1 & 0xfffd;
  uVar1 = DAT_00f898;
  DAT_00f898 = uVar1 & 0xfffd;
  uVar1 = DAT_00f896;
  DAT_00f896 = uVar1 & 0xfffd;
  uVar1 = DAT_00fd9e;
  DAT_00fd9e = uVar1 & 0xfeff;
  return;
}


/* ---- disassembly ----
0b4108  mov r4,#0xfffe
0b410c  and 0xf89a,r4
0b4110  and 0xf898,r4
0b4114  and 0xf896,r4
0b4118  bclr 0xfd9e.0x9
0b411a  mov r4,#0xfffd
0b411e  and 0xf89a,r4
0b4122  and 0xf898,r4
0b4126  and 0xf896,r4
0b412a  bclr 0xfd9e.0x8
0b412c  rets
*/

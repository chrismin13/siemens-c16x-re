// misf_qual_reset @ 0cb612  (60 bytes)

/* Resets misfire qualification state 0xE27A=1, 0xE273=0, 0xD162=0, blanking timer 0xF7E2=0, and
   flags 0xFD54.7..10, v_mon_flags_fd52.8/.9 */

void misf_qual_reset(void)

{
  char cVar1;
  ushort uVar2;
  
  DAT_00e27a = 0;
  v_misf_det_level = 0;
  uVar2 = v_misf_flags_a;
  v_misf_flags_a = uVar2 & 0xfdff;
  uVar2 = v_misf_flags_a;
  v_misf_flags_a = uVar2 & 0xfeff;
  uVar2 = v_misf_flags_a;
  v_misf_flags_a = uVar2 & 0xff7f;
  uVar2 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar2 & 0xfeff;
  uVar2 = v_mon_flags_fd52;
  v_mon_flags_fd52 = uVar2 & 0xfdff;
  uVar2 = v_misf_flags_a;
  v_misf_flags_a = uVar2 & 0xfbff;
  DAT_00d162 = 0;
  DAT_00e27a = 1;
  cVar1 = DAT_00e279;
  if ((cVar1 != '\0') || (cVar1 = DAT_00e278, cVar1 != '\0')) {
    DAT_00f7e2 = 0;
    DAT_00e279 = 0;
    DAT_00e278 = 0;
  }
  return;
}


/* ---- disassembly ----
0cb612  movb 0xe27a,0xff1c
0cb616  movb 0xe273,0xff1c
0cb61a  bclr 0xfd54.0x9
0cb61c  bclr 0xfd54.0x8
0cb61e  bclr 0xfd54.0x7
0cb620  bclr 0xfd52.0x8
0cb622  bclr 0xfd52.0x9
0cb624  bclr 0xfd54.0xa
0cb626  mov 0xd162,0xff1c
0cb62a  movb RL4,#0x1
0cb62c  movb 0xe27a,RL4
0cb630  movb RL5,0xe279
0cb634  cmpb RL5,#0x0
0cb636  jmpr cc_UGT,0x0cb640
0cb638  movb RL3,0xe278
0cb63c  cmpb RL3,#0x0
0cb63e  jmpr cc_ULE,0x0cb64c
0cb640  LAB_0cb640: mov 0xf7e2,0xff1c
0cb644  movb 0xe279,0xff1c
0cb648  movb 0xe278,0xff1c
0cb64c  LAB_0cb64c: rets
*/

// lam_steady_rpm_load_check @ 0c53d2  (90 bytes)

/* Checks RPM (0xE472) & load (0xE249) stability within 0xF1CBE/0xF1B68 -> sets steady flag 0xFD4A.7
   (called on PI switch in 0c31be) */

void lam_steady_rpm_load_check(void)

{
  undefined1 uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  byte bVar5;
  ushort uVar6;
  
  uVar6 = v_lam_cl_flags;
  if ((uVar6 & 1) == 0) {
    uVar6 = v_lam_flags_a;
    v_lam_flags_a = uVar6 | 0x80;
    uVar6 = v_lam_cl_flags;
    v_lam_cl_flags = uVar6 & 0xffdf;
    uVar2 = v_rpm_u16;
    DAT_00e472 = uVar2;
    uVar1 = v_air_charge._1_1_;
    DAT_00e249 = uVar1;
    return;
  }
  uVar2 = v_rpm_u16;
  uVar4 = DAT_00e472;
  uVar6 = lib_absdiff_u16(uVar2,uVar4);
  if (uVar6 < DAT_0f1cbe) {
    uVar1 = v_air_charge._1_1_;
    uVar3 = DAT_00e249;
    bVar5 = lib_absdiff_u8(uVar1,uVar3);
    if (bVar5 < DAT_0f1b68) {
      uVar6 = v_lam_flags_a;
      v_lam_flags_a = uVar6 | 0x80;
      goto LAB_0c5400;
    }
  }
  uVar6 = v_lam_flags_a;
  v_lam_flags_a = uVar6 & 0xff7f;
LAB_0c5400:
  uVar6 = v_lam_flags_a;
  if ((uVar6 & 0x80) != 0) {
    return;
  }
  uVar2 = v_rpm_u16;
  DAT_00e472 = uVar2;
  uVar1 = v_air_charge._1_1_;
  DAT_00e249 = uVar1;
  return;
}


/* ---- disassembly ----
0c53d2  jnb 0xfdae.0x0,0x0c5416
0c53d6  mov r12,0xd198
0c53da  mov r13,0xe472
0c53de  calls 0x099070
0c53e2  cmp r4,0x1cbe
0c53e6  jmpr cc_NC,0x0c53fe
0c53e8  movbz r12,0xd047
0c53ec  movbz r13,0xe249
0c53f0  calls 0x0990e2
0c53f4  cmpb RL4,0x1b68
0c53f8  jmpr cc_NC,0x0c53fe
0c53fa  bset 0xfd4a.0x7
0c53fc  jmpr cc_UC,0x0c5400
0c53fe  LAB_0c53fe: bclr 0xfd4a.0x7
0c5400  LAB_0c5400: jb 0xfd4a.0x7,0x0c542a
0c5404  mov r4,0xd198
0c5408  mov 0xe472,r4
0c540c  movb RL4,0xd047
0c5410  movb 0xe249,RL4
0c5414  rets
0c5416  LAB_0c5416: bset 0xfd4a.0x7
0c5418  bclr 0xfdae.0x5
0c541a  mov r4,0xd198
0c541e  mov 0xe472,r4
0c5422  movb RL4,0xd047
0c5426  movb 0xe249,RL4
0c542a  LAB_0c542a: rets
*/

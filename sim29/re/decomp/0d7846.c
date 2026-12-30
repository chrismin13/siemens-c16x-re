// tq_alt_load_enable_10ms @ 0d7846  (50 bytes)

/* 10 ms (task 0x12 0d2860) Smart Charge alternator load torque enable: checks v_mon_flags_fd18.15,
   fault 0xFD1A.9, and v_rpm != 0 -> sets 0xE340 & 0xFD80.2..4 */

void tq_alt_load_enable_10ms(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = v_mon_flags_fd18;
  if ((uVar2 & 0x8000) != 0) {
    uVar2 = v_alt_ctrl_flags;
    if ((uVar2 & 0x200) == 0) {
      uVar2 = v_tq_flags_a;
      v_tq_flags_a = uVar2 | 4;
      sVar1 = v_rpm_u16;
      if (sVar1 == 0) {
        DAT_00e340 = 1;
        uVar2 = v_tq_flags_a;
        v_tq_flags_a = uVar2 & 0xfff7;
      }
      else {
        DAT_00e340 = 0;
        uVar2 = v_tq_flags_a;
        v_tq_flags_a = uVar2 | 8;
      }
    }
    else {
      DAT_00e340 = 1;
      uVar2 = v_tq_flags_a;
      v_tq_flags_a = uVar2 & 0xfffb;
      uVar2 = v_tq_flags_a;
      v_tq_flags_a = uVar2 & 0xfff7;
    }
    uVar2 = v_tq_flags_a;
    v_tq_flags_a = uVar2 | 0x10;
  }
  return;
}


/* ---- disassembly ----
0d7846  jnb 0xfd18.0xf,0x0d7876
0d784a  jb 0xfd1a.0x9,0x0d786a
0d784e  bset 0xfd80.0x2
0d7850  mov r4,0xd198
0d7854  cmp r4,#0x0
0d7856  jmpr cc_ULE,0x0d7860
0d7858  movb 0xe340,0xff1c
0d785c  bset 0xfd80.0x3
0d785e  jmpr cc_UC,0x0d7874
0d7860  LAB_0d7860: movb RL4,#0x1
0d7862  movb 0xe340,RL4
0d7866  bclr 0xfd80.0x3
0d7868  jmpr cc_UC,0x0d7874
0d786a  LAB_0d786a: movb RL4,#0x1
0d786c  movb 0xe340,RL4
0d7870  bclr 0xfd80.0x2
0d7872  bclr 0xfd80.0x3
0d7874  LAB_0d7874: bset 0xfd80.0x4
0d7876  LAB_0d7876: rets
*/

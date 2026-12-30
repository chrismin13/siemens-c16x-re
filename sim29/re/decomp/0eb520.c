// alt_trap6b_cc3_timeout @ 0eb520  (104 bytes)

/* vec 0x6B TRAP 0x6B (bank 0xFBDC): timeout handler for P2.3 ALT_MON PWM input (CC3), called from 1
   ms tick when T1>=0xF930; latches stuck level 0xF563 */

void alt_trap6b_cc3_timeout(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort in_r2;
  
  if (((in_r2 & 2) == 0) || ((in_r2 & 4) != 0)) {
    uVar3 = DAT_00fda4;
    uVar4 = P2;
    uVar2 = DAT_00fda4;
    DAT_00fda4 = uVar2 & 0xdfff | ((uVar4 & 8) >> 3) << 0xd;
    uVar2 = DAT_00fda4;
    if ((uVar2 & 0x2000) == 0) {
      v_alt_mon_cap_st = 2;
    }
    else {
      v_alt_mon_cap_st = 1;
    }
    sVar1 = DAT_00f930;
    DAT_00f930 = (short)&DAT_0f1d4c + sVar1;
    uVar2 = DAT_00fda4;
    DAT_00fda4 = uVar2 & 0xefff;
    uVar2 = DAT_00fda4;
    if ((uVar2 & 0x2000) == 0) {
      uVar2 = CCM0;
      CCM0 = uVar2 & 0x8fff | 0x1000;
    }
    else {
      uVar2 = CCM0;
      CCM0 = uVar2 & 0x8fff | 0x2000;
    }
    uVar2 = CC3IC;
    CC3IC = uVar2 & 0xff7f;
  }
  else {
    sVar1 = DAT_00f930;
    DAT_00f930 = sVar1 + 0xea6;
    uVar2 = DAT_00fda4;
    DAT_00fda4 = uVar2 & 0xefff;
    uVar2 = DAT_00fda4;
    DAT_00fda4 = uVar2 | 0x2000;
    __atomic(1);
    uVar2 = CCM0;
    CCM0 = uVar2 & 0x8fff | 0x2000;
    uVar2 = CC3IC;
    CC3IC = uVar2 & 0xff7f;
    uVar2 = CC3IC;
    CC3IC = uVar2 | 0x40;
  }
  return;
}


/* ---- disassembly ----
0eb520  scxt 0xfe10,#0xfbdc
0eb524  nop
0eb526  jnb r2.0x1,0x0eb54e
0eb52a  jb r2.0x2,0x0eb54e
0eb52e  bset r2.0x2
0eb530  mov r1,#0xea6
0eb534  mov r3,0xf930
0eb538  add r3,r1
0eb53a  mov 0xf930,r3
0eb53e  bclr 0xfda4.0xc
0eb540  bset 0xfda4.0xd
0eb542  atomic #0x1
0eb544  bfldh 0xff52,#0x70,#0x20
0eb548  bclr 0xff7e.0x7
0eb54a  bset 0xff7e.0x6
0eb54c  jmpr cc_UC,0x0eb584
0eb54e  LAB_0eb54e: bmov 0xfda4.0xd,0xffc0.0x3
0eb552  jb 0xfda4.0xd,0x0eb55e
0eb556  movb RL1,#0x2
0eb558  movb 0xf563,RL1
0eb55c  jmpr cc_UC,0x0eb564
0eb55e  LAB_0eb55e: movb RL1,#0x1
0eb560  movb 0xf563,RL1
0eb564  LAB_0eb564: mov r1,#0x1d4c
0eb568  mov r3,0xf930
0eb56c  add r3,r1
0eb56e  mov 0xf930,r3
0eb572  bclr 0xfda4.0xc
0eb574  jb 0xfda4.0xd,0x0eb57e
0eb578  bfldh 0xff52,#0x70,#0x10
0eb57c  jmpr cc_UC,0x0eb582
0eb57e  LAB_0eb57e: bfldh 0xff52,#0x70,#0x20
0eb582  LAB_0eb582: bclr 0xff7e.0x7
0eb584  LAB_0eb584: pop 0xfe10
0eb586  reti
*/

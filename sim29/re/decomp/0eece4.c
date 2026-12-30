// drv_isr_cc28_app_pwm @ 0eece4  (140 bytes)

/* vec 0x3C CC28IC (P7.4, bank 0xFC32): debounced (98.7 us T8) PWM input on P7.4 (Ford APP1 pedal
   PWM); high 0xF78A, period 0xF78C, min edges cal 0xF190E */

void drv_isr_cc28_app_pwm(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short in_r1;
  
  uVar2 = DAT_00fd94;
  if ((uVar2 & 0x400) == 0) {
    uVar3 = CC28;
    uVar2 = DAT_00fd94;
    DAT_00fd94 = uVar2 | 0x400;
    __atomic(3);
    sVar1 = CC28;
    CC28 = sVar1 + 0x25;
    uVar2 = CCM7;
    CCM7 = uVar2 & 0xfff9 | 7;
    uVar2 = CC0IC;
    CC0IC = uVar2 & 0xff7f;
  }
  else {
    uVar3 = DAT_00fd94;
    uVar2 = P7;
    if ((bool)(((byte)((ushort)uVar3 >> 8) & 2) >> 1 ^ (byte)((uVar2 & 0x10) >> 4))) {
      uVar4 = P7;
      uVar2 = DAT_00fd94;
      DAT_00fd94 = uVar2 & 0xfdff | ((uVar4 & 0x10) >> 4) << 9;
      uVar2 = DAT_00fd94;
      if ((uVar2 & 0x200) == 0) {
        uVar2 = CC0IC;
        CC0IC = uVar2 & 0xff7f;
        uVar2 = CCM7;
        CCM7 = uVar2 & 0xfffe | 7;
        uVar2 = DAT_00fd94;
        if ((uVar2 & 0x100) == 0) {
          sVar1 = DAT_00f790;
          v_app1_pwm_high = in_r1 - sVar1;
          sVar1 = DAT_00f78e;
          v_app1_pwm_per = in_r1 - sVar1;
          uVar2 = DAT_00fd94;
          DAT_00fd94 = uVar2 & 0xff7f;
          uVar2 = DAT_00fd94;
          if ((uVar2 & 0x40) == 0) {
            if (DAT_00f42b < c_app1_pwm_min_edges) {
              DAT_00f42b = DAT_00f42b + 1;
            }
            else {
              uVar2 = DAT_00fd94;
              DAT_00fd94 = uVar2 | 0x40;
            }
          }
        }
        else {
          uVar2 = DAT_00fd94;
          DAT_00fd94 = uVar2 & 0xfeff;
        }
        DAT_00f78e = in_r1;
      }
      else {
        uVar2 = CC0IC;
        CC0IC = uVar2 & 0xff7f;
        uVar2 = CCM7;
        CCM7 = uVar2 & 0xfffd | 7;
        DAT_00f790 = in_r1;
      }
    }
    uVar2 = DAT_00fd94;
    DAT_00fd94 = uVar2 & 0xfbff;
  }
  return;
}


/* ---- disassembly ----
0eece4  scxt 0xfe10,#0xfc32
0eece8  nop
0eecea  jb 0xfd94.0xa,0x0eed08
0eecee  mov r1,0xfe78
0eecf2  mov r0,#0x25
0eecf6  bset 0xfd94.0xa
0eecf8  atomic #0x3
0eecfa  add 0xfe78,r0
0eecfe  bfldl 0xff28,#0x6,#0x7
0eed02  extr #0x1
0eed04  bclr 0xff78.0x7
0eed06  jmpr cc_UC,0x0eed6c
0eed08  LAB_0eed08: bcmp 0xfd94.0x9,0xffd0.0x4
0eed0c  jmpr cc_NN,0x0eed6a
0eed0e  bmov 0xfd94.0x9,0xffd0.0x4
0eed12  jb 0xfd94.0x9,0x0eed5e
0eed16  extr #0x1
0eed18  bclr 0xff78.0x7
0eed1a  bfldl 0xff28,#0x1,#0x7
0eed1e  jb 0xfd94.0x8,0x0eed56
0eed22  mov r0,r1
0eed24  sub r0,0xf790
0eed28  mov 0xf78a,r0
0eed2c  mov r0,r1
0eed2e  sub r0,0xf78e
0eed32  mov 0xf78c,r0
0eed36  bclr 0xfd94.0x7
0eed38  jb 0xfd94.0x6,0x0eed54
0eed3c  exts 0xf, #0x1
0eed40  movb RL0,0x190e
0eed44  cmpb RL0,0xf42b
0eed48  jmpr cc_UGT,0x0eed4e
0eed4a  bset 0xfd94.0x6
0eed4c  jmpr cc_UC,0x0eed52
0eed4e  LAB_0eed4e: subb 0xf42b,0xff1e
0eed52  LAB_0eed52: jmpr cc_UC,0x0eed54
0eed54  LAB_0eed54: jmpr cc_UC,0x0eed58
0eed56  LAB_0eed56: bclr 0xfd94.0x8
0eed58  LAB_0eed58: mov 0xf78e,r1
0eed5c  jmpr cc_UC,0x0eed6a
0eed5e  LAB_0eed5e: extr #0x1
0eed60  bclr 0xff78.0x7
0eed62  bfldl 0xff28,#0x2,#0x7
0eed66  mov 0xf790,r1
0eed6a  LAB_0eed6a: bclr 0xfd94.0xa
0eed6c  LAB_0eed6c: pop 0xfe10
0eed6e  reti
*/

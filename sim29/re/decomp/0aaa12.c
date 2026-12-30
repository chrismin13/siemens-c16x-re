// evap_pwm_stop_reset @ 0aaa12  (180 bytes)

/* Engine-stop hook (0ddcb2): zeroes EVAP duty 0xE0EC=0 & 0xF7AA=0, resets freq 0xCA2C=0xF18BB (16
   Hz), clears 0xFD2A.13, sets 0xFD2A.12 */

undefined4 evap_pwm_stop_reset(void)

{
  ushort uVar1;
  undefined4 uVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar1 = (ushort)c_evap_pwm_freq_hi;
  v_evap_pwm_freq = uVar1;
  uVar5 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar5 & 0xdfff;
  v_evap_pwm_duty = 0;
  DAT_00f7a0 = uVar1;
  DAT_00f7a2 = 0;
  uVar5 = DAT_00f7a4;
  sVar6 = DAT_00f7a6;
  if (-sVar6 == (ushort)(uVar1 < uVar5) && uVar1 == uVar5) {
    uVar2 = 0;
    DAT_00f7aa = 0;
  }
  else {
    uVar1 = DAT_00f7a0;
    uVar5 = DAT_00f7a2;
    if ((uVar5 - 5 != (ushort)(uVar1 < 0xb8d8) || uVar1 != 0xb8d8) &&
        (4 < uVar5 && (uVar5 != 5 || uVar1 >= 0xb8d8))) {
      DAT_00f7a0 = 0xb8d8;
      DAT_00f7a2 = 5;
    }
    uVar1 = DAT_00f7a0;
    sVar6 = DAT_00f7a2;
    if (sVar6 == 0 && uVar1 < 6) {
      DAT_00f7a0 = 6;
      DAT_00f7a2 = 0;
    }
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 | 0x2000;
    uVar1 = DAT_00f7a0;
    uVar1 = (short)(0x5b8d8 / (uint)uVar1) - 1;
    v_evap_pwm_per = uVar1;
    bVar3 = v_evap_pwm_duty;
    DAT_00f7aa = (short)((uint)uVar1 * (uint)bVar3 >> 0x10);
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 & 0xdfff;
    uVar4 = DAT_00f7a0;
    uVar7 = DAT_00f7a2;
    uVar2 = CONCAT22(uVar7,uVar4);
    DAT_00f7a4 = uVar4;
    DAT_00f7a6 = uVar7;
  }
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 | 0x1000;
  return uVar2;
}


/* ---- disassembly ----
0aaa12  movbz r4,0x18bb
0aaa16  mov 0xca2c,r4
0aaa1a  bclr 0xfd2a.0xd
0aaa1c  movb 0xe0ec,0xff1c
0aaa20  mov r5,#0x0
0aaa22  mov 0xf7a0,r4
0aaa26  mov 0xf7a2,r5
0aaa2a  sub r4,0xf7a4
0aaa2e  subc r5,0xf7a6
0aaa32  jmpr cc_EQ,0x0aaaae
0aaa34  mov r4,0xf7a0
0aaa38  mov r5,0xf7a2
0aaa3c  sub r4,#0xb8d8
0aaa40  subc r5,#0x5
0aaa42  jmpr cc_ULE,0x0aaa52
0aaa44  mov r4,#0xb8d8
0aaa48  mov r5,#0x5
0aaa4a  mov 0xf7a0,r4
0aaa4e  mov 0xf7a2,r5
0aaa52  LAB_0aaa52: mov r4,0xf7a0
0aaa56  mov r5,0xf7a2
0aaa5a  sub r4,#0x6
0aaa5c  subc r5,#0x0
0aaa5e  jmpr cc_NC,0x0aaa6a
0aaa60  mov r4,#0x6
0aaa62  mov 0xf7a0,r4
0aaa66  mov 0xf7a2,0xff1c
0aaa6a  LAB_0aaa6a: bset 0xfd94.0xd
0aaa6c  mov r4,0xf7a0
0aaa70  mov 0xfe0c,#0x5
0aaa74  mov 0xfe0e,#0xb8d8
0aaa78  divlu r4
0aaa7a  mov r4,0xfe0e
0aaa7e  mov r5,0xfe0e
0aaa82  sub r5,#0x1
0aaa84  mov 0xf7a8,r5
0aaa88  movbz r2,0xe0ec
0aaa8c  mulu r5,r2
0aaa8e  mov r5,0xfe0c
0aaa92  mov r4,0xfe0e
0aaa96  mov 0xf7aa,0xfe0c
0aaa9a  bclr 0xfd94.0xd
0aaa9c  mov r4,0xf7a0
0aaaa0  mov r5,0xf7a2
0aaaa4  mov 0xf7a4,r4
0aaaa8  mov 0xf7a6,r5
0aaaac  jmpr cc_UC,0x0aaac2
0aaaae  LAB_0aaaae: mov r4,0xf7a8
0aaab2  mov r2,#0x0
0aaab4  mulu r4,r2
0aaab6  mov r5,0xfe0c
0aaaba  mov r4,0xfe0e
0aaabe  mov 0xf7aa,0xfe0c
0aaac2  LAB_0aaac2: bset 0xfd2a.0xc
0aaac4  rets
*/

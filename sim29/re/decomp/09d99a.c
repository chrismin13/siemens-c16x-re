// alt_pwm1_task @ 09d99a  (554 bytes)

/* Task 0x4E (30 ms Q3): Ford Smart Charge ALT_COM PWM1 (P7.1) controller: looks up duty 0xE024 from
   target voltage 0xE428 via split map 0xF644E (unless fixed override 0xF222E!=0 -> 0xF2145 or diag
   0xCA90.7), computes period v_alt_pwm1_per=375000/freq-1, updates PW1 (inverted polarity),
   disables PW1 after 0xF1DFE ticks with KL15 off */

int alt_pwm1_task(void)

{
  ushort uVar1;
  int iVar2;
  undefined2 uVar4;
  byte bVar5;
  char cVar6;
  undefined2 uVar7;
  short sVar8;
  undefined1 uVar9;
  ushort uVar10;
  short sVar3;
  
  uVar1 = DAT_00ca90;
  if ((uVar1 & 0x80) == 0) {
    uVar1 = v_eng_state_flags;
    if ((uVar1 & 0x100) == 0) {
      uVar1 = v_alt_ctrl_flags;
      v_alt_ctrl_flags = uVar1 | 1;
      uVar1 = v_mon_flags_fd18;
      v_mon_flags_fd18 = uVar1 | 0x8000;
      v_alt_pwm1_off_cnt = c_alt_pwm_off_hold;
      if (c_alt_pwm_fixed_en == '\0') {
        uVar4 = v_alt_com_volt_cmd;
        lib_axis_set_a_u16(0xe38,0x3d,uVar4);
        uVar9 = lib_split1d_u8(0x244e,0x3d);
        v_alt_pwm1_duty_u8 = uVar9;
      }
      else {
        v_alt_pwm1_duty_u8 = c_alt_pwm_fixed_duty;
      }
    }
    else {
      v_alt_pwm1_duty_u8 = c_alt_pwm_off_duty;
      uVar1 = DAT_00fdaa;
      if ((uVar1 & 0x1000) == 0) {
        cVar6 = v_alt_pwm1_off_cnt;
        if (cVar6 == '\0') {
          uVar1 = PWMCON0;
          PWMCON0 = uVar1 & 0xddfd;
          uVar1 = PWMCON1;
          PWMCON1 = uVar1 & 0xffdd;
          uVar1 = P7;
          P7 = uVar1 & 0xfffd;
        }
        else {
          v_alt_pwm1_off_cnt = cVar6 + -1;
        }
      }
      else {
        v_alt_pwm1_off_cnt = c_alt_pwm_off_hold;
      }
    }
    uVar4 = v_alt_mon_per_4us;
    uVar10 = lib_div_u32_u16_rnd_sat(0xd090,3,uVar4);
    DAT_00f792 = uVar10;
    DAT_00f794 = 0;
    uVar1 = DAT_00f796;
    sVar3 = DAT_00f798;
    if (-sVar3 != (ushort)(uVar10 < uVar1) || uVar10 != uVar1) {
      uVar1 = DAT_00f792;
      uVar10 = DAT_00f794;
      if ((uVar10 - 0x16e != (ushort)(uVar1 < 0x3600) || uVar1 != 0x3600) &&
          (0x16d < uVar10 && (uVar10 != 0x16e || uVar1 >= 0x3600))) {
        DAT_00f792 = 0x3600;
        DAT_00f794 = 0x16e;
      }
      uVar1 = DAT_00f792;
      sVar3 = DAT_00f794;
      if (sVar3 == 0 && uVar1 < 6) {
        DAT_00f792 = 6;
        DAT_00f794 = 0;
      }
      uVar1 = DAT_00f792;
      uVar1 = (short)(0x5b8d8 / (uint)uVar1) - 1;
      v_alt_pwm1_per = uVar1;
      bVar5 = v_alt_pwm1_duty_u8;
      DAT_00f79c = (short)((uint)uVar1 * (uint)bVar5 * 0x100 >> 0x10);
      __atomic(1);
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xddff | 0x200;
      uVar4 = DAT_00f792;
      uVar7 = DAT_00f794;
      DAT_00f796 = uVar4;
      DAT_00f798 = uVar7;
      return CONCAT22(uVar7,uVar4);
    }
    uVar1 = v_alt_pwm1_per;
    bVar5 = v_alt_pwm1_duty_u8;
    iVar2 = (uint)uVar1 * (uint)bVar5 * 0x100;
    sVar3 = (short)((uint)iVar2 >> 0x10);
    DAT_00f79c = sVar3;
    uVar1 = PWMCON0;
    if ((uVar1 & 0x200) == 0) {
      sVar8 = v_alt_pwm1_per;
      PW1 = sVar8 - sVar3;
      return iVar2;
    }
  }
  else {
    uVar1 = DAT_00cac4;
    if (uVar1 < 0x100) {
      uVar4 = DAT_00cac4;
      uVar9 = (undefined1)uVar4;
    }
    else {
      uVar9 = 0xff;
    }
    v_alt_pwm1_duty_u8 = uVar9;
    uVar1 = DAT_00f792;
    sVar3 = DAT_00f794;
    uVar10 = DAT_00f796;
    sVar8 = DAT_00f798;
    if (sVar3 - sVar8 != (ushort)(uVar1 < uVar10) || uVar1 != uVar10) {
      uVar1 = DAT_00f792;
      uVar10 = DAT_00f794;
      if ((uVar10 - 0x16e != (ushort)(uVar1 < 0x3600) || uVar1 != 0x3600) &&
          (0x16d < uVar10 && (uVar10 != 0x16e || uVar1 >= 0x3600))) {
        DAT_00f792 = 0x3600;
        DAT_00f794 = 0x16e;
      }
      uVar1 = DAT_00f792;
      sVar3 = DAT_00f794;
      if (sVar3 == 0 && uVar1 < 6) {
        DAT_00f792 = 6;
        DAT_00f794 = 0;
      }
      uVar1 = DAT_00f792;
      uVar1 = (short)(0x5b8d8 / (uint)uVar1) - 1;
      v_alt_pwm1_per = uVar1;
      bVar5 = v_alt_pwm1_duty_u8;
      DAT_00f79c = (short)((uint)uVar1 * (uint)bVar5 * 0x100 >> 0x10);
      __atomic(1);
      uVar1 = PWMCON0;
      PWMCON0 = uVar1 & 0xddff | 0x200;
      uVar4 = DAT_00f792;
      uVar7 = DAT_00f794;
      DAT_00f796 = uVar4;
      DAT_00f798 = uVar7;
      return CONCAT22(uVar7,uVar4);
    }
    uVar1 = v_alt_pwm1_per;
    bVar5 = v_alt_pwm1_duty_u8;
    iVar2 = (uint)uVar1 * (uint)bVar5 * 0x100;
    sVar3 = (short)((uint)iVar2 >> 0x10);
    DAT_00f79c = sVar3;
    uVar1 = PWMCON0;
    if ((uVar1 & 0x200) == 0) {
      sVar8 = v_alt_pwm1_per;
      PW1 = sVar8 - sVar3;
    }
  }
  return iVar2;
}


/* ---- disassembly ----
09d99a  mov r4,0xca90
09d99e  jnb r4.0x7,0x09d9a6
09d9a2  jmpa cc_UC,0x09daec
09d9a6  LAB_09d9a6: jb 0xfd30.0x8,0x09d9ea
09d9aa  bset 0xfd1a.0x0
09d9ac  bset 0xfd18.0xf
09d9ae  movb RL4,0x1dfe
09d9b2  movb 0xe025,RL4
09d9b6  movb RL5,0x222e
09d9ba  cmpb RL5,#0x0
09d9bc  jmpr cc_EQ,0x09d9c8
09d9be  movb RL3,0x2145
09d9c2  movb 0xe024,RL3
09d9c6  jmpr cc_UC,0x09da1a
09d9c8  LAB_09d9c8: mov r12,#0xe38
09d9cc  mov r13,#0x3d
09d9d0  mov r14,0xe428
09d9d4  calls 0x09749e
09d9d8  mov r12,#0x244e
09d9dc  mov r13,#0x3d
09d9e0  calls 0x0975ec
09d9e4  movb 0xe024,RL4
09d9e8  jmpr cc_UC,0x09da1a
09d9ea  LAB_09d9ea: movb RL4,0x213b
09d9ee  movb 0xe024,RL4
09d9f2  jb 0xfdaa.0xc,0x09da12
09d9f6  movb RL5,0xe025
09d9fa  cmpb RL5,#0x0
09d9fc  jmpr cc_ULE,0x09da06
09d9fe  subb RL5,#0x1
09da00  movb 0xe025,RL5
09da04  jmpr cc_UC,0x09da1a
09da06  LAB_09da06: and 0xff30,#0xddfd
09da0a  and 0xff32,#0xffdd
09da0e  bclr 0xffd0.0x1
09da10  jmpr cc_UC,0x09da1a
09da12  LAB_09da12: movb RL4,0x1dfe
09da16  movb 0xe025,RL4
09da1a  LAB_09da1a: mov r12,#0xd090
09da1e  mov r13,#0x3
09da20  mov r14,0xe426
09da24  calls 0x09888e
09da28  mov r5,#0x0
09da2a  mov 0xf792,r4
09da2e  mov 0xf794,r5
09da32  sub r4,0xf796
09da36  subc r5,0xf798
09da3a  jmpr cc_EQ,0x09dabe
09da3c  mov r4,0xf792
09da40  mov r5,0xf794
09da44  sub r4,#0x3600
09da48  subc r5,#0x16e
09da4c  jmpr cc_ULE,0x09da5e
09da4e  mov r4,#0x3600
09da52  mov r5,#0x16e
09da56  mov 0xf792,r4
09da5a  mov 0xf794,r5
09da5e  LAB_09da5e: mov r4,0xf792
09da62  mov r5,0xf794
09da66  sub r4,#0x6
09da68  subc r5,#0x0
09da6a  jmpr cc_NC,0x09da76
09da6c  mov r4,#0x6
09da6e  mov 0xf792,r4
09da72  mov 0xf794,0xff1c
09da76  LAB_09da76: mov r4,0xf792
09da7a  mov 0xfe0c,#0x5
09da7e  mov 0xfe0e,#0xb8d8
09da82  divlu r4
09da84  mov r4,0xfe0e
09da88  mov r5,0xfe0e
09da8c  sub r5,#0x1
09da8e  mov 0xf79a,r5
09da92  movbz r2,0xe024
09da96  shl r2,#0x8
09da98  mulu r5,r2
09da9a  mov r5,0xfe0c
09da9e  mov r4,0xfe0e
09daa2  mov 0xf79c,0xfe0c
09daa6  atomic #0x1
09daa8  bfldh 0xff30,#0x22,#0x2
09daac  mov r4,0xf792
09dab0  mov r5,0xf794
09dab4  mov 0xf796,r4
09dab8  mov 0xf798,r5
09dabc  rets
09dabe  LAB_09dabe: mov r4,0xf79a
09dac2  movbz r2,0xe024
09dac6  shl r2,#0x8
09dac8  mulu r4,r2
09daca  mov r5,0xfe0c
09dace  mov r4,0xfe0e
09dad2  mov 0xf79c,0xfe0c
09dad6  jnb 0xff30.0x9,0x09dade
09dada  jmpa cc_UC,0x09dbc2
09dade  LAB_09dade: mov r2,0xf79a
09dae2  sub r2,0xfe0c
09dae6  mov 0xfe32,r2
09daea  rets
09daec  LAB_09daec: mov r4,0xcac4
09daf0  cmp r4,#0xff
09daf4  jmpr cc_ULE,0x09dafe
09daf6  jmpr cc_UC,0x09daf8
09daf8  LAB_09daf8: mov r4,#0xff
09dafc  jmpr cc_UC,0x09db02
09dafe  LAB_09dafe: mov r4,0xcac4
09db02  LAB_09db02: movb 0xe024,RL4
09db06  mov r4,0xf792
09db0a  mov r5,0xf794
09db0e  sub r4,0xf796
09db12  subc r5,0xf798
09db16  jmpr cc_EQ,0x09db9a
09db18  mov r4,0xf792
09db1c  mov r5,0xf794
09db20  sub r4,#0x3600
09db24  subc r5,#0x16e
09db28  jmpr cc_ULE,0x09db3a
09db2a  mov r4,#0x3600
09db2e  mov r5,#0x16e
09db32  mov 0xf792,r4
09db36  mov 0xf794,r5
09db3a  LAB_09db3a: mov r4,0xf792
09db3e  mov r5,0xf794
09db42  sub r4,#0x6
09db44  subc r5,#0x0
09db46  jmpr cc_NC,0x09db52
09db48  mov r4,#0x6
09db4a  mov 0xf792,r4
09db4e  mov 0xf794,0xff1c
09db52  LAB_09db52: mov r4,0xf792
09db56  mov 0xfe0c,#0x5
09db5a  mov 0xfe0e,#0xb8d8
09db5e  divlu r4
09db60  mov r4,0xfe0e
09db64  mov r5,0xfe0e
09db68  sub r5,#0x1
09db6a  mov 0xf79a,r5
09db6e  movbz r2,0xe024
09db72  shl r2,#0x8
09db74  mulu r5,r2
09db76  mov r5,0xfe0c
09db7a  mov r4,0xfe0e
09db7e  mov 0xf79c,0xfe0c
09db82  atomic #0x1
09db84  bfldh 0xff30,#0x22,#0x2
09db88  mov r4,0xf792
09db8c  mov r5,0xf794
09db90  mov 0xf796,r4
09db94  mov 0xf798,r5
09db98  rets
09db9a  LAB_09db9a: mov r4,0xf79a
09db9e  movbz r2,0xe024
09dba2  shl r2,#0x8
09dba4  mulu r4,r2
09dba6  mov r5,0xfe0c
09dbaa  mov r4,0xfe0e
09dbae  mov 0xf79c,0xfe0c
09dbb2  jb 0xff30.0x9,0x09dbc2
09dbb6  mov r2,0xf79a
09dbba  sub r2,0xfe0c
09dbbe  mov 0xfe32,r2
09dbc2  LAB_09dbc2: rets
*/

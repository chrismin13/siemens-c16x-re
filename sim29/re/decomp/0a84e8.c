// cool_fan_relay_pwm_10ms @ 0a84e8  (398 bytes)

/* 10 ms timer 19 (0xF7F8) callback: relay-mode fan driver on P7.6 CC30 PWM; switches between 0% and
   95% (0xF332) after 100 ms debounce (0xF1E28=10) when 0xFD26.6 set */

undefined4 cool_fan_relay_pwm_10ms(void)

{
  ushort uVar1;
  undefined4 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  short sVar5;
  undefined2 uVar6;
  undefined2 in_r5;
  
  uVar1 = v_fan_flags_fd26;
  if ((uVar1 & 0x40) != 0) {
    uVar1 = v_fan_flags_fd26;
    if (((uVar1 & 0x80) == 0) && (uVar1 = DAT_00c976, c_fan_relay_delay <= uVar1)) {
      uVar1 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar1 | 0x80;
      uVar1 = v_fan_pwm_freq;
      DAT_00f7b0 = uVar1;
      DAT_00f7b2 = 0;
      uVar4 = DAT_00f7b4;
      sVar5 = DAT_00f7b6;
      if (-sVar5 == (ushort)(uVar1 < uVar4) && uVar1 == uVar4) {
        uVar1 = v_cc30_pwm_per;
        in_r5 = (undefined2)((uint)uVar1 * 0xf332 >> 0x10);
        DAT_00f7ba = in_r5;
      }
      else {
        uVar1 = DAT_00f7b0;
        uVar4 = DAT_00f7b2;
        if ((uVar4 - 5 != (ushort)(uVar1 < 0xb8d8) || uVar1 != 0xb8d8) &&
            (4 < uVar4 && (uVar4 != 5 || uVar1 >= 0xb8d8))) {
          DAT_00f7b0 = 0xb8d8;
          DAT_00f7b2 = 5;
        }
        uVar1 = DAT_00f7b0;
        sVar5 = DAT_00f7b2;
        if (sVar5 == 0 && uVar1 < 6) {
          DAT_00f7b0 = 6;
          DAT_00f7b2 = 0;
        }
        uVar1 = DAT_00fd94;
        DAT_00fd94 = uVar1 | 0x8000;
        uVar1 = DAT_00f7b0;
        uVar1 = (short)(0x5b8d8 / (uint)uVar1) - 1;
        v_cc30_pwm_per = uVar1;
        DAT_00f7ba = (short)((uint)uVar1 * 0xf332 >> 0x10);
        uVar1 = DAT_00fd94;
        DAT_00fd94 = uVar1 & 0x7fff;
        uVar3 = DAT_00f7b0;
        in_r5 = DAT_00f7b2;
        DAT_00f7b4 = uVar3;
        DAT_00f7b6 = in_r5;
      }
    }
    uVar1 = DAT_00c976;
    if ((uVar1 < DAT_0f1e26) && (uVar4 = v_fan_flags_fd26, (uVar4 & 0x1000) == 0)) {
      DAT_00c976 = uVar1 + 1;
    }
    else {
      uVar1 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar1 | 0x1000;
      DAT_00c976 = 0;
    }
    DAT_00f7f8 = 1;
    return CONCAT22(in_r5,1);
  }
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 & 0xff7f;
  uVar1 = v_fan_pwm_freq;
  DAT_00f7b0 = uVar1;
  DAT_00f7b2 = 0;
  uVar4 = DAT_00f7b4;
  sVar5 = DAT_00f7b6;
  if (-sVar5 == (ushort)(uVar1 < uVar4) && uVar1 == uVar4) {
    uVar2 = 0;
    DAT_00f7ba = 0;
  }
  else {
    uVar1 = DAT_00f7b0;
    uVar4 = DAT_00f7b2;
    if ((uVar4 - 5 != (ushort)(uVar1 < 0xb8d8) || uVar1 != 0xb8d8) &&
        (4 < uVar4 && (uVar4 != 5 || uVar1 >= 0xb8d8))) {
      DAT_00f7b0 = 0xb8d8;
      DAT_00f7b2 = 5;
    }
    uVar1 = DAT_00f7b0;
    sVar5 = DAT_00f7b2;
    if (sVar5 == 0 && uVar1 < 6) {
      DAT_00f7b0 = 6;
      DAT_00f7b2 = 0;
    }
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 | 0x8000;
    uVar1 = DAT_00f7b0;
    v_cc30_pwm_per = (short)(0x5b8d8 / (uint)uVar1) + -1;
    DAT_00f7ba = 0;
    uVar1 = DAT_00fd94;
    DAT_00fd94 = uVar1 & 0x7fff;
    uVar3 = DAT_00f7b0;
    uVar6 = DAT_00f7b2;
    uVar2 = CONCAT22(uVar6,uVar3);
    DAT_00f7b4 = uVar3;
    DAT_00f7b6 = uVar6;
  }
  DAT_00c976 = 0;
  uVar1 = v_fan_flags_fd26;
  v_fan_flags_fd26 = uVar1 & 0xefff;
  return uVar2;
}


/* ---- disassembly ----
0a84e8  jnb 0xfd26.0x6,0x0a85c8
0a84ec  jb 0xfd26.0x7,0x0a85a4
0a84f0  mov r4,0xc976
0a84f4  cmp r4,0x1e28
0a84f8  jmpr cc_C,0x0a85a4
0a84fa  bset 0xfd26.0x7
0a84fc  mov r4,0xc980
0a8500  mov r5,#0x0
0a8502  mov 0xf7b0,r4
0a8506  mov 0xf7b2,r5
0a850a  sub r4,0xf7b4
0a850e  subc r5,0xf7b6
0a8512  jmpr cc_NE,0x0a852c
0a8514  mov r4,0xf7b8
0a8518  mov r2,#0xf332
0a851c  mulu r4,r2
0a851e  mov r5,0xfe0c
0a8522  mov r4,0xfe0e
0a8526  mov 0xf7ba,0xfe0c
0a852a  jmpr cc_UC,0x0a85a4
0a852c  LAB_0a852c: mov r4,0xf7b0
0a8530  mov r5,0xf7b2
0a8534  sub r4,#0xb8d8
0a8538  subc r5,#0x5
0a853a  jmpr cc_ULE,0x0a854a
0a853c  mov r4,#0xb8d8
0a8540  mov r5,#0x5
0a8542  mov 0xf7b0,r4
0a8546  mov 0xf7b2,r5
0a854a  LAB_0a854a: mov r4,0xf7b0
0a854e  mov r5,0xf7b2
0a8552  sub r4,#0x6
0a8554  subc r5,#0x0
0a8556  jmpr cc_NC,0x0a8562
0a8558  mov r4,#0x6
0a855a  mov 0xf7b0,r4
0a855e  mov 0xf7b2,0xff1c
0a8562  LAB_0a8562: bset 0xfd94.0xf
0a8564  mov r4,0xf7b0
0a8568  mov 0xfe0c,#0x5
0a856c  mov 0xfe0e,#0xb8d8
0a8570  divlu r4
0a8572  mov r4,0xfe0e
0a8576  mov r5,0xfe0e
0a857a  sub r5,#0x1
0a857c  mov 0xf7b8,r5
0a8580  mov r2,#0xf332
0a8584  mulu r5,r2
0a8586  mov r5,0xfe0c
0a858a  mov r4,0xfe0e
0a858e  mov 0xf7ba,0xfe0c
0a8592  bclr 0xfd94.0xf
0a8594  mov r4,0xf7b0
0a8598  mov r5,0xf7b2
0a859c  mov 0xf7b4,r4
0a85a0  mov 0xf7b6,r5
0a85a4  LAB_0a85a4: mov r4,0xc976
0a85a8  cmp r4,0x1e26
0a85ac  jmpr cc_NC,0x0a85ba
0a85ae  jb 0xfd26.0xc,0x0a85ba
0a85b2  add r4,#0x1
0a85b4  mov 0xc976,r4
0a85b8  jmpr cc_UC,0x0a85c0
0a85ba  LAB_0a85ba: bset 0xfd26.0xc
0a85bc  mov 0xc976,0xff1c
0a85c0  LAB_0a85c0: mov r4,#0x1
0a85c2  mov 0xf7f8,r4
0a85c6  rets
0a85c8  LAB_0a85c8: bclr 0xfd26.0x7
0a85ca  mov r4,0xc980
0a85ce  mov r5,#0x0
0a85d0  mov 0xf7b0,r4
0a85d4  mov 0xf7b2,r5
0a85d8  sub r4,0xf7b4
0a85dc  subc r5,0xf7b6
0a85e0  jmpr cc_EQ,0x0a865a
0a85e2  mov r4,0xf7b0
0a85e6  mov r5,0xf7b2
0a85ea  sub r4,#0xb8d8
0a85ee  subc r5,#0x5
0a85f0  jmpr cc_ULE,0x0a8600
0a85f2  mov r4,#0xb8d8
0a85f6  mov r5,#0x5
0a85f8  mov 0xf7b0,r4
0a85fc  mov 0xf7b2,r5
0a8600  LAB_0a8600: mov r4,0xf7b0
0a8604  mov r5,0xf7b2
0a8608  sub r4,#0x6
0a860a  subc r5,#0x0
0a860c  jmpr cc_NC,0x0a8618
0a860e  mov r4,#0x6
0a8610  mov 0xf7b0,r4
0a8614  mov 0xf7b2,0xff1c
0a8618  LAB_0a8618: bset 0xfd94.0xf
0a861a  mov r4,0xf7b0
0a861e  mov 0xfe0c,#0x5
0a8622  mov 0xfe0e,#0xb8d8
0a8626  divlu r4
0a8628  mov r4,0xfe0e
0a862c  mov r5,0xfe0e
0a8630  sub r5,#0x1
0a8632  mov 0xf7b8,r5
0a8636  mov r2,#0x0
0a8638  mulu r5,r2
0a863a  mov r5,0xfe0c
0a863e  mov r4,0xfe0e
0a8642  mov 0xf7ba,0xfe0c
0a8646  bclr 0xfd94.0xf
0a8648  mov r4,0xf7b0
0a864c  mov r5,0xf7b2
0a8650  mov 0xf7b4,r4
0a8654  mov 0xf7b6,r5
0a8658  jmpr cc_UC,0x0a866e
0a865a  LAB_0a865a: mov r4,0xf7b8
0a865e  mov r2,#0x0
0a8660  mulu r4,r2
0a8662  mov r5,0xfe0c
0a8666  mov r4,0xfe0e
0a866a  mov 0xf7ba,0xfe0c
0a866e  LAB_0a866e: mov 0xc976,0xff1c
0a8672  bclr 0xfd26.0xc
0a8674  rets
*/

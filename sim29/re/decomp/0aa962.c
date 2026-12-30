// evap_pwm_boot_init @ 0aa962  (176 bytes)

/* Boot init (0dd90c): initializes EVAP purge valve CC29 soft-PWM freq 0xCA2C=0xF18BB (16 Hz) ->
   v_evap_pwm_per 0xF7A8 & 0xF7AA, sets 0xFD2A.12 */

int evap_pwm_boot_init(void)

{
  ushort uVar1;
  int iVar2;
  byte bVar3;
  undefined2 uVar4;
  ushort uVar5;
  short sVar6;
  undefined2 uVar7;
  
  uVar1 = (ushort)c_evap_pwm_freq_hi;
  v_evap_pwm_freq = uVar1;
  DAT_00f7a0 = uVar1;
  DAT_00f7a2 = 0;
  uVar5 = DAT_00f7a4;
  sVar6 = DAT_00f7a6;
  if (-sVar6 == (ushort)(uVar1 < uVar5) && uVar1 == uVar5) {
    uVar1 = v_evap_pwm_per;
    bVar3 = v_evap_pwm_duty;
    iVar2 = (uint)uVar1 * (uint)bVar3;
    DAT_00f7aa = (short)((uint)iVar2 >> 0x10);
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
    iVar2 = CONCAT22(uVar7,uVar4);
    DAT_00f7a4 = uVar4;
    DAT_00f7a6 = uVar7;
  }
  uVar1 = v_evap_flags_fd2a;
  v_evap_flags_fd2a = uVar1 | 0x1000;
  return iVar2;
}


/* ---- disassembly ----
0aa962  movbz r4,0x18bb
0aa966  mov 0xca2c,r4
0aa96a  mov r5,#0x0
0aa96c  mov 0xf7a0,r4
0aa970  mov 0xf7a2,r5
0aa974  sub r4,0xf7a4
0aa978  subc r5,0xf7a6
0aa97c  jmpr cc_EQ,0x0aa9f8
0aa97e  mov r4,0xf7a0
0aa982  mov r5,0xf7a2
0aa986  sub r4,#0xb8d8
0aa98a  subc r5,#0x5
0aa98c  jmpr cc_ULE,0x0aa99c
0aa98e  mov r4,#0xb8d8
0aa992  mov r5,#0x5
0aa994  mov 0xf7a0,r4
0aa998  mov 0xf7a2,r5
0aa99c  LAB_0aa99c: mov r4,0xf7a0
0aa9a0  mov r5,0xf7a2
0aa9a4  sub r4,#0x6
0aa9a6  subc r5,#0x0
0aa9a8  jmpr cc_NC,0x0aa9b4
0aa9aa  mov r4,#0x6
0aa9ac  mov 0xf7a0,r4
0aa9b0  mov 0xf7a2,0xff1c
0aa9b4  LAB_0aa9b4: bset 0xfd94.0xd
0aa9b6  mov r4,0xf7a0
0aa9ba  mov 0xfe0c,#0x5
0aa9be  mov 0xfe0e,#0xb8d8
0aa9c2  divlu r4
0aa9c4  mov r4,0xfe0e
0aa9c8  mov r5,0xfe0e
0aa9cc  sub r5,#0x1
0aa9ce  mov 0xf7a8,r5
0aa9d2  movbz r2,0xe0ec
0aa9d6  mulu r5,r2
0aa9d8  mov r5,0xfe0c
0aa9dc  mov r4,0xfe0e
0aa9e0  mov 0xf7aa,0xfe0c
0aa9e4  bclr 0xfd94.0xd
0aa9e6  mov r4,0xf7a0
0aa9ea  mov r5,0xf7a2
0aa9ee  mov 0xf7a4,r4
0aa9f2  mov 0xf7a6,r5
0aa9f6  jmpr cc_UC,0x0aaa0e
0aa9f8  LAB_0aa9f8: mov r4,0xf7a8
0aa9fc  movbz r2,0xe0ec
0aaa00  mulu r4,r2
0aaa02  mov r5,0xfe0c
0aaa06  mov r4,0xfe0e
0aaa0a  mov 0xf7aa,0xfe0c
0aaa0e  LAB_0aaa0e: bset 0xfd2a.0xc
0aaa10  rets
*/

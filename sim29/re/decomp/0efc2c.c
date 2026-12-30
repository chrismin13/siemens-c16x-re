// cam_ex_isr_cc11_dither @ 0efc2c  (172 bytes)

/* vec 0x1B CC11IC (P7.3, bank 0xFC96): exhaust VVT solenoid CC11 dither/kick on P7.3 before handoff
   to 300 Hz PWM3 (0xFB7C, tbl 0x90C98); S75 0a24b6 */

void cam_ex_isr_cc11_dither(void)

{
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  ushort uVar4;
  short sVar5;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  
  uVar4 = CCM2;
  CCM2 = uVar4 & 0xfff;
  if (DAT_00f5b1 != '\0') {
    DAT_00f5b1 = 0;
                    /* WARNING: Could not emulate address calculation at 0x0efc46 */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)DAT_00f5af * 2 + 0x4c98) | 0xe0000))();
    return;
  }
  if (in_r2 == 0) {
    uVar4 = P7;
    P7 = uVar4 & 0xfff7;
    uVar4 = PWMCON1;
    PWMCON1 = uVar4 | 8;
    uVar4 = PWMCON0;
    PWMCON0 = uVar4 | 8;
    uVar1 = DAT_00fb7c;
    PW3 = uVar1;
    sVar2 = CC11;
    if (sVar2 < 0) {
      sVar5 = v_sys_t1_ovf;
      sVar3 = T1;
      if (-1 - sVar3 < 0) {
        __atomic(2);
        uVar4 = T1IC;
        if ((uVar4 & 0x80) == 0) {
          sVar5 = v_sys_t1_ovf;
          sVar5 = sVar5 + -1;
        }
      }
    }
    else {
      __atomic(2);
      sVar5 = v_sys_t1_ovf;
      uVar4 = T1IC;
      if ((uVar4 & 0x80) != 0) {
        sVar5 = sVar5 + 1;
      }
    }
    DAT_00fb7e = sVar2;
    DAT_00fb80 = sVar5;
    DAT_00f5b0 = 0xff;
  }
  else {
    uVar4 = P7;
    if ((uVar4 & 8) == 0) {
      uVar4 = P7;
      P7 = uVar4 | 8;
      in_r3 = in_r4 - in_r3;
    }
    else {
      uVar4 = P7;
      P7 = uVar4 & 0xfff7;
    }
    if (in_r3 < in_r2) {
      in_r2 = in_r3;
    }
    sVar5 = CC11;
    sVar2 = CC11;
    CC11 = sVar2 + in_r2;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xfff | 0xe000;
    sVar2 = T1;
    if (in_r2 <= (ushort)(sVar2 - sVar5)) {
      __atomic(1);
      uVar4 = CC11IC;
      CC11IC = uVar4 & 0xff37 | 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0efc2c  scxt 0xfe10,#0xfc96
0efc30  nop
0efc32  bfldh 0xff56,#0xf0,#0x0
0efc36  movbz r0,0xf5b1
0efc3a  jmpr cc_EQ,0x0efd08
0efc3c  movb 0xf5b1,0xff1c
0efc40  movbz r0,0xf5af
0efc44  shl r0,#0x1
0efc46  mov r0,[r0+#0x4c98]
0efc4a  jmpi cc_UC,[r0]
0efd08  LAB_0efd08: cmp r2,0xff1c
0efd0c  jmpr cc_EQ,0x0efd4e
0efd0e  jnb 0xffd0.0x3,0x0efd18
0efd12  bclr 0xffd0.0x3
0efd14  mov r1,r3
0efd16  jmpr cc_UC,0x0efd20
0efd18  LAB_0efd18: bset 0xffd0.0x3
0efd1a  mov r1,r3
0efd1c  neg r1
0efd1e  add r1,r4
0efd20  LAB_0efd20: mov r0,r2
0efd22  sub r0,r1
0efd24  jmpr cc_UGT,0x0efd2e
0efd26  mov r1,r2
0efd28  mov r2,0xff1c
0efd2c  jmpr cc_UC,0x0efd30
0efd2e  LAB_0efd2e: mov r2,r0
0efd30  LAB_0efd30: mov r0,0xfe96
0efd34  add 0xfe96,r1
0efd38  bfldh 0xff56,#0xf0,#0xe0
0efd3c  neg r0
0efd3e  add r0,0xfe52
0efd42  cmp r0,r1
0efd44  jmpr cc_C,0x0efd90
0efd46  atomic #0x1
0efd48  bfldl 0xff8e,#0xc8,#0xff
0efd4c  jmpr cc_UC,0x0efd90
0efd4e  LAB_0efd4e: bclr 0xffd0.0x3
0efd50  bset 0xff32.0x3
0efd52  bset 0xff30.0x3
0efd54  mov 0xfe36,0xfb7c
0efd58  mov r0,0xfe96
0efd5c  jmpr cc_N,0x0efd6c
0efd5e  atomic #0x2
0efd60  mov r1,0xf7c6
0efd64  jnb 0xff9e.0x7,0x0efd84
0efd68  add r1,#0x1
0efd6a  jmpr cc_UC,0x0efd84
0efd6c  LAB_0efd6c: mov r1,0xf7c6
0efd70  cmp 0xff1e,0xfe52
0efd74  jmpr cc_NN,0x0efd84
0efd76  atomic #0x2
0efd78  jnb 0xff9e.0x7,0x0efd7e
0efd7c  jmpr cc_UC,0x0efd84
0efd7e  LAB_0efd7e: mov r1,0xf7c6
0efd82  sub r1,#0x1
0efd84  LAB_0efd84: mov 0xfb7e,r0
0efd88  mov 0xfb80,r1
0efd8c  movb 0xf5b0,0xff1e
0efd90  LAB_0efd90: pop 0xfe10
0efd92  reti
*/

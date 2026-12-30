// cam_in_isr_cc10_dither @ 0efac4  (172 bytes)

/* vec 0x1A CC10IC (P7.2, bank 0xFC8C): intake VVT solenoid CC10 dither/kick on P7.2 before handoff
   to 300 Hz PWM2 (0xFB66, tbl 0x90C92); S75 0a24b6 */

void cam_in_isr_cc10_dither(void)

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
  CCM2 = uVar4 & 0xf0ff;
  if (DAT_00f5ac != '\0') {
    DAT_00f5ac = 0;
                    /* WARNING: Could not emulate address calculation at 0x0efade */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((uint3)*(ushort *)((ushort)DAT_00f5aa * 2 + 0x4c92) | 0xe0000))();
    return;
  }
  if (in_r2 == 0) {
    uVar4 = P7;
    P7 = uVar4 & 0xfffb;
    uVar4 = PWMCON1;
    PWMCON1 = uVar4 | 4;
    uVar4 = PWMCON0;
    PWMCON0 = uVar4 | 4;
    uVar1 = DAT_00fb66;
    PW2 = uVar1;
    sVar2 = CC10;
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
    DAT_00fb68 = sVar2;
    DAT_00fb6a = sVar5;
    DAT_00f5ab = 0xff;
  }
  else {
    uVar4 = P7;
    if ((uVar4 & 4) == 0) {
      uVar4 = P7;
      P7 = uVar4 | 4;
      in_r3 = in_r4 - in_r3;
    }
    else {
      uVar4 = P7;
      P7 = uVar4 & 0xfffb;
    }
    if (in_r3 < in_r2) {
      in_r2 = in_r3;
    }
    sVar5 = CC10;
    sVar2 = CC10;
    CC10 = sVar2 + in_r2;
    uVar4 = CCM2;
    CCM2 = uVar4 & 0xf0ff | 0xe00;
    sVar2 = T1;
    if (in_r2 <= (ushort)(sVar2 - sVar5)) {
      __atomic(1);
      uVar4 = CC10IC;
      CC10IC = uVar4 & 0xff36 | 0xff;
    }
  }
  return;
}


/* ---- disassembly ----
0efac4  scxt 0xfe10,#0xfc8c
0efac8  nop
0efaca  bfldh 0xff56,#0xf,#0x0
0eface  movbz r0,0xf5ac
0efad2  jmpr cc_EQ,0x0efba0
0efad4  movb 0xf5ac,0xff1c
0efad8  movbz r0,0xf5aa
0efadc  shl r0,#0x1
0efade  mov r0,[r0+#0x4c92]
0efae2  jmpi cc_UC,[r0]
0efba0  LAB_0efba0: cmp r2,0xff1c
0efba4  jmpr cc_EQ,0x0efbe6
0efba6  jnb 0xffd0.0x2,0x0efbb0
0efbaa  bclr 0xffd0.0x2
0efbac  mov r1,r3
0efbae  jmpr cc_UC,0x0efbb8
0efbb0  LAB_0efbb0: bset 0xffd0.0x2
0efbb2  mov r1,r3
0efbb4  neg r1
0efbb6  add r1,r4
0efbb8  LAB_0efbb8: mov r0,r2
0efbba  sub r0,r1
0efbbc  jmpr cc_UGT,0x0efbc6
0efbbe  mov r1,r2
0efbc0  mov r2,0xff1c
0efbc4  jmpr cc_UC,0x0efbc8
0efbc6  LAB_0efbc6: mov r2,r0
0efbc8  LAB_0efbc8: mov r0,0xfe94
0efbcc  add 0xfe94,r1
0efbd0  bfldh 0xff56,#0xf,#0xe
0efbd4  neg r0
0efbd6  add r0,0xfe52
0efbda  cmp r0,r1
0efbdc  jmpr cc_C,0x0efc28
0efbde  atomic #0x1
0efbe0  bfldl 0xff8c,#0xc9,#0xff
0efbe4  jmpr cc_UC,0x0efc28
0efbe6  LAB_0efbe6: bclr 0xffd0.0x2
0efbe8  bset 0xff32.0x2
0efbea  bset 0xff30.0x2
0efbec  mov 0xfe34,0xfb66
0efbf0  mov r0,0xfe94
0efbf4  jmpr cc_N,0x0efc04
0efbf6  atomic #0x2
0efbf8  mov r1,0xf7c6
0efbfc  jnb 0xff9e.0x7,0x0efc1c
0efc00  add r1,#0x1
0efc02  jmpr cc_UC,0x0efc1c
0efc04  LAB_0efc04: mov r1,0xf7c6
0efc08  cmp 0xff1e,0xfe52
0efc0c  jmpr cc_NN,0x0efc1c
0efc0e  atomic #0x2
0efc10  jnb 0xff9e.0x7,0x0efc16
0efc14  jmpr cc_UC,0x0efc1c
0efc16  LAB_0efc16: mov r1,0xf7c6
0efc1a  sub r1,#0x1
0efc1c  LAB_0efc1c: mov 0xfb68,r0
0efc20  mov 0xfb6a,r1
0efc24  movb 0xf5ab,0xff1e
0efc28  LAB_0efc28: pop 0xfe10
0efc2a  reti
*/

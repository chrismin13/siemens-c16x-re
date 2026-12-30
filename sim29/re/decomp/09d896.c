// alt_pwm1_boot_init @ 09d896  (260 bytes)

/* Boot init (0dd90c): arms 10 ms soft-timer 12 (0xF7EA=3 -> 30 ms), queues task 0x4E (09d99a) into
   Q3, initializes Smart Charge ALT_COM duty 0xE024=0xF213B, hold 0xE025=0xF1DFE, and PW1
   period/duty */

int alt_pwm1_boot_init(void)

{
  ushort uVar1;
  int iVar2;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 uVar7;
  short sVar8;
  short sVar3;
  
  DAT_00f7ea = 3;
  *(undefined1 *)((uint3)DAT_00f435 + 0xf4d6) = 0x4e;
  DAT_00f435 = DAT_00f435 + 1 & 0x1f;
  if (DAT_00f435 == v_sched_q3_head) {
    uVar1 = DAT_00fd96;
    DAT_00fd96 = uVar1 | 0x100;
    v_sched_q3_head = v_sched_q3_head + 1 & 0x1f;
  }
  v_alt_pwm1_duty_u8 = c_alt_pwm_off_duty;
  v_alt_pwm1_off_cnt = c_alt_pwm_off_hold;
  uVar1 = DAT_00f792;
  sVar3 = DAT_00f794;
  uVar6 = DAT_00f796;
  sVar8 = DAT_00f798;
  if (sVar3 - sVar8 != (ushort)(uVar1 < uVar6) || uVar1 != uVar6) {
    uVar1 = DAT_00f792;
    uVar6 = DAT_00f794;
    if ((uVar6 - 0x16e != (ushort)(uVar1 < 0x3600) || uVar1 != 0x3600) &&
        (0x16d < uVar6 && (uVar6 != 0x16e || uVar1 >= 0x3600))) {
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
    bVar4 = v_alt_pwm1_duty_u8;
    DAT_00f79c = (short)((uint)uVar1 * (uint)bVar4 * 0x100 >> 0x10);
    __atomic(1);
    uVar1 = PWMCON0;
    PWMCON0 = uVar1 & 0xddff | 0x200;
    uVar5 = DAT_00f792;
    uVar7 = DAT_00f794;
    DAT_00f796 = uVar5;
    DAT_00f798 = uVar7;
    return CONCAT22(uVar7,uVar5);
  }
  uVar1 = v_alt_pwm1_per;
  bVar4 = v_alt_pwm1_duty_u8;
  iVar2 = (uint)uVar1 * (uint)bVar4 * 0x100;
  sVar3 = (short)((uint)iVar2 >> 0x10);
  DAT_00f79c = sVar3;
  uVar1 = PWMCON0;
  if ((uVar1 & 0x200) == 0) {
    sVar8 = v_alt_pwm1_per;
    PW1 = sVar8 - sVar3;
  }
  return iVar2;
}


/* ---- disassembly ----
09d896  mov r4,#0x3
09d898  mov 0xf7ea,r4
09d89c  movb RL4,#0x4e
09d8a0  movbz r5,0xf435
09d8a4  movb [r5+#0xf4d6],RL4
09d8a8  movb RL4,0xf435
09d8ac  addb RL4,#0x1
09d8ae  andb RL4,#0x1f
09d8b2  movb 0xf435,RL4
09d8b6  cmpb RL4,0xf434
09d8ba  jmpr cc_NE,0x09d8cc
09d8bc  bset 0xfd96.0x8
09d8be  movb RL5,0xf434
09d8c2  addb RL5,#0x1
09d8c4  andb RL5,#0x1f
09d8c8  movb 0xf434,RL5
09d8cc  LAB_09d8cc: movb RL4,0x213b
09d8d0  movb 0xe024,RL4
09d8d4  movb RL5,0x1dfe
09d8d8  movb 0xe025,RL5
09d8dc  mov r4,0xf792
09d8e0  mov r5,0xf794
09d8e4  sub r4,0xf796
09d8e8  subc r5,0xf798
09d8ec  jmpr cc_EQ,0x09d970
09d8ee  mov r4,0xf792
09d8f2  mov r5,0xf794
09d8f6  sub r4,#0x3600
09d8fa  subc r5,#0x16e
09d8fe  jmpr cc_ULE,0x09d910
09d900  mov r4,#0x3600
09d904  mov r5,#0x16e
09d908  mov 0xf792,r4
09d90c  mov 0xf794,r5
09d910  LAB_09d910: mov r4,0xf792
09d914  mov r5,0xf794
09d918  sub r4,#0x6
09d91a  subc r5,#0x0
09d91c  jmpr cc_NC,0x09d928
09d91e  mov r4,#0x6
09d920  mov 0xf792,r4
09d924  mov 0xf794,0xff1c
09d928  LAB_09d928: mov r4,0xf792
09d92c  mov 0xfe0c,#0x5
09d930  mov 0xfe0e,#0xb8d8
09d934  divlu r4
09d936  mov r4,0xfe0e
09d93a  mov r5,0xfe0e
09d93e  sub r5,#0x1
09d940  mov 0xf79a,r5
09d944  movbz r2,0xe024
09d948  shl r2,#0x8
09d94a  mulu r5,r2
09d94c  mov r5,0xfe0c
09d950  mov r4,0xfe0e
09d954  mov 0xf79c,0xfe0c
09d958  atomic #0x1
09d95a  bfldh 0xff30,#0x22,#0x2
09d95e  mov r4,0xf792
09d962  mov r5,0xf794
09d966  mov 0xf796,r4
09d96a  mov 0xf798,r5
09d96e  rets
09d970  LAB_09d970: mov r4,0xf79a
09d974  movbz r2,0xe024
09d978  shl r2,#0x8
09d97a  mulu r4,r2
09d97c  mov r5,0xfe0c
09d980  mov r4,0xfe0e
09d984  mov 0xf79c,0xfe0c
09d988  jb 0xff30.0x9,0x09d998
09d98c  mov r2,0xf79a
09d990  sub r2,0xfe0c
09d994  mov 0xfe32,r2
09d998  LAB_09d998: rets
*/

// ign_coil_devctl_test @ 0b3336  (184 bytes)

/* 10 ms Q2 task 0x2C (0d28f4): diagnostic wasted-spark coil actuator test calling
   ign_test_pulse(0/1) & ign_force_off(0/1) on 0xCA9E/CAA0 requests */

undefined2 ign_coil_devctl_test(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  undefined1 uVar7;
  ushort uVar5;
  undefined2 uVar6;
  
  uVar5 = DAT_00ca9e;
  if (((uVar5 & 0x80) == 0) && (uVar2 = DAT_00caa0, (uVar2 & 0x80) == 0)) {
    uVar2 = v_ign_flags_a;
    v_ign_flags_a = uVar2 & 0x7fff;
  }
  else {
    uVar2 = v_ign_flags_a;
    v_ign_flags_a = uVar2 | 0x8000;
  }
  uVar2 = v_ign_flags_a;
  uVar7 = (undefined1)(uVar5 >> 8);
  if (((uVar2 & 0x4000) == 0) && (uVar2 = v_ign_flags_a, (uVar2 & 0x8000) != 0)) {
    cVar1 = v_ecu_state;
    uVar5 = CONCAT11(uVar7,cVar1);
    if (cVar1 == '\0') {
      DAT_00f425 = DAT_00f425 | 2;
    }
  }
  else {
    uVar2 = v_ign_flags_a;
    if (((uVar2 & 0x4000) != 0) && (uVar2 = v_ign_flags_a, (uVar2 & 0x8000) == 0)) {
      uVar5 = CONCAT11(uVar7,0xfd);
      DAT_00f425 = DAT_00f425 & 0xfd;
    }
  }
  cVar1 = v_ecu_state;
  uVar6 = CONCAT11((char)(uVar5 >> 8),cVar1);
  if (cVar1 == '\x05') {
    uVar5 = DAT_00ca9e;
    if ((uVar5 & 0x80) != 0) {
      sVar3 = DAT_00cad2;
      if ((sVar3 != 0) && (uVar5 = v_ign_flags_b, (uVar5 & 2) == 0)) {
        ign_test_pulse(0);
      }
      sVar3 = DAT_00cad2;
      if ((sVar3 == 0) && (uVar5 = v_ign_flags_b, (uVar5 & 2) != 0)) {
        ign_force_off(0);
      }
    }
    uVar2 = PSW;
    uVar5 = v_ign_flags_b;
    v_ign_flags_b = uVar5 & 0xfffd | ((uVar2 & 8) >> 3 ^ 1) << 1;
    uVar5 = DAT_00caa0;
    if ((uVar5 & 0x80) != 0) {
      sVar3 = DAT_00cad4;
      if ((sVar3 != 0) && (uVar5 = v_ign_flags_b, (uVar5 & 4) == 0)) {
        ign_test_pulse(1);
      }
      sVar3 = DAT_00cad4;
      if ((sVar3 == 0) && (uVar5 = v_ign_flags_b, (uVar5 & 4) != 0)) {
        ign_force_off(1);
      }
    }
    uVar6 = DAT_00cad4;
    uVar4 = v_ign_flags_b;
    uVar2 = PSW;
    uVar5 = v_ign_flags_b;
    v_ign_flags_b = uVar5 & 0xfffb | ((uVar2 & 8) >> 3 ^ 1) << 2;
  }
  uVar4 = v_ign_flags_a;
  uVar5 = v_ign_flags_a;
  uVar2 = v_ign_flags_a;
  v_ign_flags_a = uVar2 & 0xbfff | (uVar5 >> 0xf) << 0xe;
  return uVar6;
}


/* ---- disassembly ----
0b3336  mov r4,0xca9e
0b333a  jb r4.0x7,0x0b3346
0b333e  mov r5,0xcaa0
0b3342  jnb r5.0x7,0x0b334a
0b3346  LAB_0b3346: bset 0xfd38.0xf
0b3348  jmpr cc_UC,0x0b334c
0b334a  LAB_0b334a: bclr 0xfd38.0xf
0b334c  LAB_0b334c: jb 0xfd38.0xe,0x0b3364
0b3350  jnb 0xfd38.0xf,0x0b3364
0b3354  movb RL4,0xc04d
0b3358  cmpb RL4,#0x0
0b335a  jmpr cc_NE,0x0b3374
0b335c  movb RL5,#0x2
0b335e  orb 0xf425,RL5
0b3362  jmpr cc_UC,0x0b3374
0b3364  LAB_0b3364: jnb 0xfd38.0xe,0x0b3374
0b3368  jb 0xfd38.0xf,0x0b3374
0b336c  movb RL4,#0xfd
0b3370  andb 0xf425,RL4
0b3374  LAB_0b3374: movb RL4,0xc04d
0b3378  cmpb RL4,#0x5
0b337a  jmpr cc_NE,0x0b33e8
0b337c  mov r4,0xca9e
0b3380  jnb r4.0x7,0x0b33a8
0b3384  mov r5,0xcad2
0b3388  cmp r5,#0x0
0b338a  jmpr cc_EQ,0x0b3396
0b338c  jb 0xfd3a.0x1,0x0b3396
0b3390  mov r12,#0x0
0b3392  calls 0x0e625e
0b3396  LAB_0b3396: mov r4,0xcad2
0b339a  cmp r4,#0x0
0b339c  jmpr cc_NE,0x0b33a8
0b339e  jnb 0xfd3a.0x1,0x0b33a8
0b33a2  mov r12,#0x0
0b33a4  calls 0x0e630c
0b33a8  LAB_0b33a8: mov r4,0xcad2
0b33ac  cmp r4,#0x0
0b33ae  bmovn 0xfd3a.0x1,0xff10.0x3
0b33b2  mov r5,0xcaa0
0b33b6  jnb r5.0x7,0x0b33de
0b33ba  mov r2,0xcad4
0b33be  cmp r2,#0x0
0b33c0  jmpr cc_EQ,0x0b33cc
0b33c2  jb 0xfd3a.0x2,0x0b33cc
0b33c6  mov r12,#0x1
0b33c8  calls 0x0e625e
0b33cc  LAB_0b33cc: mov r4,0xcad4
0b33d0  cmp r4,#0x0
0b33d2  jmpr cc_NE,0x0b33de
0b33d4  jnb 0xfd3a.0x2,0x0b33de
0b33d8  mov r12,#0x1
0b33da  calls 0x0e630c
0b33de  LAB_0b33de: mov r4,0xcad4
0b33e2  cmp r4,#0x0
0b33e4  bmovn 0xfd3a.0x2,0xff10.0x3
0b33e8  LAB_0b33e8: bmov 0xfd38.0xe,0xfd38.0xf
0b33ec  rets
*/

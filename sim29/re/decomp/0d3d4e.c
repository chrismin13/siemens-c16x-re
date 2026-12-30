// inj_devctl_test_10ms @ 0d3d4e  (926 bytes)

/* 10 ms (task 0x2C 0d28f4) diagnostic injector actuator test handler: handles KWP test requests
   0xCA94..0xCA9C in ECU mode 5 using inj_test_pulse, inj_force_closed, inj_force_open */

void inj_devctl_test_10ms(void)

{
  char cVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar2 = DAT_00ca96;
  if (((((uVar2 & 0x80) == 0) && (uVar2 = DAT_00ca98, (uVar2 & 0x80) == 0)) &&
      (uVar2 = DAT_00ca9a, (uVar2 & 0x80) == 0)) &&
     ((uVar2 = DAT_00ca9c, (uVar2 & 0x80) == 0 && (uVar2 = DAT_00ca94, (uVar2 & 0x80) == 0)))) {
    uVar2 = DAT_00fd74;
    DAT_00fd74 = uVar2 & 0x7fff;
  }
  else {
    uVar2 = DAT_00fd74;
    DAT_00fd74 = uVar2 | 0x8000;
  }
  uVar2 = DAT_00fd74;
  if (((uVar2 & 0x4000) == 0) && (uVar2 = DAT_00fd74, (uVar2 & 0x8000) != 0)) {
    cVar1 = v_ecu_state;
    if (cVar1 == '\0') {
      DAT_00f425 = DAT_00f425 | 1;
    }
  }
  else {
    uVar2 = DAT_00fd74;
    if (((uVar2 & 0x4000) != 0) && (uVar2 = DAT_00fd74, (uVar2 & 0x8000) == 0)) {
      DAT_00f425 = DAT_00f425 & 0xfe;
    }
  }
  cVar1 = v_ecu_state;
  if (cVar1 == '\x05') {
    uVar2 = DAT_00ca96;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = DAT_00caca;
      if ((sVar3 != 0) && (uVar2 = DAT_00fd76, (uVar2 & 1) == 0)) {
        inj_test_pulse(0,0x2ed);
      }
      sVar3 = DAT_00caca;
      if ((sVar3 == 0) && (uVar2 = DAT_00fd76, (uVar2 & 1) != 0)) {
        inj_force_closed(0);
      }
    }
    uVar5 = PSW;
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xfffe | (uVar5 & 8) >> 3 ^ 1;
    uVar2 = DAT_00ca98;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = DAT_00cacc;
      if ((sVar3 != 0) && (uVar2 = DAT_00fd76, (uVar2 & 2) == 0)) {
        inj_test_pulse(1,0x2ed);
      }
      sVar3 = DAT_00cacc;
      if ((sVar3 == 0) && (uVar2 = DAT_00fd76, (uVar2 & 2) != 0)) {
        inj_force_closed(1);
      }
    }
    uVar5 = PSW;
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xfffd | ((uVar5 & 8) >> 3 ^ 1) << 1;
    uVar2 = DAT_00ca9a;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = DAT_00cace;
      if ((sVar3 != 0) && (uVar2 = DAT_00fd76, (uVar2 & 4) == 0)) {
        inj_test_pulse(2,0x2ed);
      }
      sVar3 = DAT_00cace;
      if ((sVar3 == 0) && (uVar2 = DAT_00fd76, (uVar2 & 4) != 0)) {
        inj_force_closed(2);
      }
    }
    uVar5 = PSW;
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xfffb | ((uVar5 & 8) >> 3 ^ 1) << 2;
    uVar2 = DAT_00ca9c;
    if ((uVar2 & 0x80) != 0) {
      sVar3 = DAT_00cad0;
      if ((sVar3 != 0) && (uVar2 = DAT_00fd76, (uVar2 & 8) == 0)) {
        inj_test_pulse(3,0x2ed);
      }
      sVar3 = DAT_00cad0;
      if ((sVar3 == 0) && (uVar2 = DAT_00fd76, (uVar2 & 8) != 0)) {
        inj_force_closed(3);
      }
    }
    uVar5 = PSW;
    uVar2 = DAT_00fd76;
    DAT_00fd76 = uVar2 & 0xfff7 | ((uVar5 & 8) >> 3 ^ 1) << 3;
    uVar2 = DAT_00ca96;
    if (((((uVar2 & 0x80) == 0) && (uVar2 = DAT_00ca98, (uVar2 & 0x80) == 0)) &&
        (uVar2 = DAT_00ca9a, (uVar2 & 0x80) == 0)) && (uVar2 = DAT_00ca9c, (uVar2 & 0x80) == 0)) {
      uVar2 = DAT_00ca94;
      if ((uVar2 & 0x80) == 0) {
        uVar2 = v_crk_sync_flags;
        if ((uVar2 & 0x100) == 0) {
          inj_force_closed(0);
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xfffd;
          inj_force_closed(1);
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xfffb;
          inj_force_closed(2);
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xfff7;
          inj_force_closed(3);
          uVar2 = v_mon_reaction_flags;
          v_mon_reaction_flags = uVar2 & 0xffdf;
        }
      }
      else {
        uVar2 = v_crk_sync_flags;
        if ((uVar2 & 0x100) == 0) {
          cVar1 = DAT_00e317;
          if (cVar1 != '\0') {
            DAT_00e317 = cVar1 + -1;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 == 0) && (uVar2 = v_mon_reaction_flags, (uVar2 & 2) == 0)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 | 2;
            inj_force_open(0);
            DAT_00e317 = 0x96;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 != 0) && (sVar3 = DAT_00d2a0, sVar3 == 0)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 & 0xfffd;
            inj_force_closed(0);
          }
          uVar2 = v_mon_reaction_flags;
          if (((uVar2 & 2) != 0) && (cVar1 = DAT_00e317, cVar1 == '\0')) {
            inj_force_closed(0);
          }
          cVar1 = DAT_00e318;
          if (cVar1 != '\0') {
            DAT_00e318 = cVar1 + -1;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 == 1) && (uVar2 = v_mon_reaction_flags, (uVar2 & 4) == 0)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 | 4;
            inj_force_open(1);
            DAT_00e318 = 0x96;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 != 1) && (sVar3 = DAT_00d2a0, sVar3 == 1)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 & 0xfffb;
            inj_force_closed(1);
          }
          uVar2 = v_mon_reaction_flags;
          if (((uVar2 & 4) != 0) && (cVar1 = DAT_00e318, cVar1 == '\0')) {
            inj_force_closed(1);
          }
          cVar1 = DAT_00e319;
          if (cVar1 != '\0') {
            DAT_00e319 = cVar1 + -1;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 == 2) && (uVar2 = v_mon_reaction_flags, (uVar2 & 8) == 0)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 | 8;
            inj_force_open(2);
            DAT_00e319 = 0x96;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 != 2) && (sVar3 = DAT_00d2a0, sVar3 == 2)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 & 0xfff7;
            inj_force_closed(2);
          }
          uVar2 = v_mon_reaction_flags;
          if (((uVar2 & 8) != 0) && (cVar1 = DAT_00e319, cVar1 == '\0')) {
            inj_force_closed(2);
          }
          cVar1 = DAT_00e31a;
          if (cVar1 != '\0') {
            DAT_00e31a = cVar1 + -1;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 == 3) && (uVar2 = v_mon_reaction_flags, (uVar2 & 0x20) == 0)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 | 0x20;
            inj_force_open(3);
            DAT_00e31a = 0x96;
          }
          sVar3 = DAT_00cac8;
          if ((sVar3 != 3) && (sVar3 = DAT_00d2a0, sVar3 == 3)) {
            uVar2 = v_mon_reaction_flags;
            v_mon_reaction_flags = uVar2 & 0xffdf;
            inj_force_closed(3);
          }
          uVar2 = v_mon_reaction_flags;
          if (((uVar2 & 0x20) != 0) && (cVar1 = DAT_00e31a, cVar1 == '\0')) {
            inj_force_closed(3);
          }
        }
      }
      uVar4 = DAT_00cac8;
      DAT_00d2a0 = uVar4;
    }
  }
  uVar2 = DAT_00fd74;
  uVar5 = DAT_00fd74;
  DAT_00fd74 = uVar5 & 0xbfff | (uVar2 >> 0xf) << 0xe;
  uVar2 = DAT_00ca94;
  if ((uVar2 & 0x80) == 0) {
    uVar2 = v_crk_sync_flags;
    if ((uVar2 & 0x100) != 0) {
      uVar2 = v_mon_reaction_flags;
      v_mon_reaction_flags = uVar2 & 0xffef;
      DAT_00cae2 = 0x1000;
      DAT_00cae4 = 0x1000;
      DAT_00cae6 = 0x1000;
      DAT_00cae8 = 0x1000;
    }
  }
  else {
    uVar2 = v_crk_sync_flags;
    if ((uVar2 & 0x100) != 0) {
      uVar2 = v_mon_reaction_flags;
      v_mon_reaction_flags = uVar2 | 0x10;
      sVar3 = DAT_00cac8;
      if (sVar3 == 0) {
        DAT_00cae2 = 0;
      }
      else {
        DAT_00cae2 = 0x1000;
      }
      sVar3 = DAT_00cac8;
      if (sVar3 == 1) {
        DAT_00cae4 = 0;
      }
      else {
        DAT_00cae4 = 0x1000;
      }
      sVar3 = DAT_00cac8;
      if (sVar3 == 2) {
        DAT_00cae6 = 0;
      }
      else {
        DAT_00cae6 = 0x1000;
      }
      sVar3 = DAT_00cac8;
      if (sVar3 == 3) {
        DAT_00cae8 = 0;
        return;
      }
      DAT_00cae8 = 0x1000;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0d3d4e  mov r4,0xca96
0d3d52  jb r4.0x7,0x0d3d76
0d3d56  mov r5,0xca98
0d3d5a  jb r5.0x7,0x0d3d76
0d3d5e  mov r2,0xca9a
0d3d62  jb r2.0x7,0x0d3d76
0d3d66  mov r3,0xca9c
0d3d6a  jb r3.0x7,0x0d3d76
0d3d6e  mov r1,0xca94
0d3d72  jnb r1.0x7,0x0d3d7a
0d3d76  LAB_0d3d76: bset 0xfd74.0xf
0d3d78  jmpr cc_UC,0x0d3d7c
0d3d7a  LAB_0d3d7a: bclr 0xfd74.0xf
0d3d7c  LAB_0d3d7c: jb 0xfd74.0xe,0x0d3d94
0d3d80  jnb 0xfd74.0xf,0x0d3d94
0d3d84  movb RL4,0xc04d
0d3d88  cmpb RL4,#0x0
0d3d8a  jmpr cc_NE,0x0d3da4
0d3d8c  movb RL5,#0x1
0d3d8e  orb 0xf425,RL5
0d3d92  jmpr cc_UC,0x0d3da4
0d3d94  LAB_0d3d94: jnb 0xfd74.0xe,0x0d3da4
0d3d98  jb 0xfd74.0xf,0x0d3da4
0d3d9c  movb RL4,#0xfe
0d3da0  andb 0xf425,RL4
0d3da4  LAB_0d3da4: movb RL4,0xc04d
0d3da8  cmpb RL4,#0x5
0d3daa  jmpa cc_NE,0x0d4058
0d3dae  mov r4,0xca96
0d3db2  jnb r4.0x7,0x0d3dde
0d3db6  mov r5,0xcaca
0d3dba  cmp r5,#0x0
0d3dbc  jmpr cc_EQ,0x0d3dcc
0d3dbe  jb 0xfd76.0x0,0x0d3dcc
0d3dc2  mov r12,#0x0
0d3dc4  mov r13,#0x2ed
0d3dc8  calls 0x0e66aa
0d3dcc  LAB_0d3dcc: mov r4,0xcaca
0d3dd0  cmp r4,#0x0
0d3dd2  jmpr cc_NE,0x0d3dde
0d3dd4  jnb 0xfd76.0x0,0x0d3dde
0d3dd8  mov r12,#0x0
0d3dda  calls 0x0e67d2
0d3dde  LAB_0d3dde: mov r4,0xcaca
0d3de2  cmp r4,#0x0
0d3de4  bmovn 0xfd76.0x0,0xff10.0x3
0d3de8  mov r5,0xca98
0d3dec  jnb r5.0x7,0x0d3e18
0d3df0  mov r2,0xcacc
0d3df4  cmp r2,#0x0
0d3df6  jmpr cc_EQ,0x0d3e06
0d3df8  jb 0xfd76.0x1,0x0d3e06
0d3dfc  mov r12,#0x1
0d3dfe  mov r13,#0x2ed
0d3e02  calls 0x0e66aa
0d3e06  LAB_0d3e06: mov r4,0xcacc
0d3e0a  cmp r4,#0x0
0d3e0c  jmpr cc_NE,0x0d3e18
0d3e0e  jnb 0xfd76.0x1,0x0d3e18
0d3e12  mov r12,#0x1
0d3e14  calls 0x0e67d2
0d3e18  LAB_0d3e18: mov r4,0xcacc
0d3e1c  cmp r4,#0x0
0d3e1e  bmovn 0xfd76.0x1,0xff10.0x3
0d3e22  mov r5,0xca9a
0d3e26  jnb r5.0x7,0x0d3e52
0d3e2a  mov r2,0xcace
0d3e2e  cmp r2,#0x0
0d3e30  jmpr cc_EQ,0x0d3e40
0d3e32  jb 0xfd76.0x2,0x0d3e40
0d3e36  mov r12,#0x2
0d3e38  mov r13,#0x2ed
0d3e3c  calls 0x0e66aa
0d3e40  LAB_0d3e40: mov r4,0xcace
0d3e44  cmp r4,#0x0
0d3e46  jmpr cc_NE,0x0d3e52
0d3e48  jnb 0xfd76.0x2,0x0d3e52
0d3e4c  mov r12,#0x2
0d3e4e  calls 0x0e67d2
0d3e52  LAB_0d3e52: mov r4,0xcace
0d3e56  cmp r4,#0x0
0d3e58  bmovn 0xfd76.0x2,0xff10.0x3
0d3e5c  mov r5,0xca9c
0d3e60  jnb r5.0x7,0x0d3e8c
0d3e64  mov r2,0xcad0
0d3e68  cmp r2,#0x0
0d3e6a  jmpr cc_EQ,0x0d3e7a
0d3e6c  jb 0xfd76.0x3,0x0d3e7a
0d3e70  mov r12,#0x3
0d3e72  mov r13,#0x2ed
0d3e76  calls 0x0e66aa
0d3e7a  LAB_0d3e7a: mov r4,0xcad0
0d3e7e  cmp r4,#0x0
0d3e80  jmpr cc_NE,0x0d3e8c
0d3e82  jnb 0xfd76.0x3,0x0d3e8c
0d3e86  mov r12,#0x3
0d3e88  calls 0x0e67d2
0d3e8c  LAB_0d3e8c: mov r4,0xcad0
0d3e90  cmp r4,#0x0
0d3e92  bmovn 0xfd76.0x3,0xff10.0x3
0d3e96  mov r5,0xca96
0d3e9a  jnb r5.0x7,0x0d3ea2
0d3e9e  jmpa cc_UC,0x0d4058
0d3ea2  LAB_0d3ea2: mov r2,0xca98
0d3ea6  jnb r2.0x7,0x0d3eae
0d3eaa  jmpa cc_UC,0x0d4058
0d3eae  LAB_0d3eae: mov r3,0xca9a
0d3eb2  jnb r3.0x7,0x0d3eba
0d3eb6  jmpa cc_UC,0x0d4058
0d3eba  LAB_0d3eba: mov r1,0xca9c
0d3ebe  jnb r1.0x7,0x0d3ec6
0d3ec2  jmpa cc_UC,0x0d4058
0d3ec6  LAB_0d3ec6: mov r2,0xca94
0d3eca  jb r2.0x7,0x0d3ed2
0d3ece  jmpa cc_UC,0x0d402c
0d3ed2  LAB_0d3ed2: jnb 0xfdd4.0x8,0x0d3eda
0d3ed6  jmpa cc_UC,0x0d4050
0d3eda  LAB_0d3eda: movb RL4,0xe317
0d3ede  cmpb RL4,#0x0
0d3ee0  jmpr cc_ULE,0x0d3ee8
0d3ee2  subb RL4,#0x1
0d3ee4  movb 0xe317,RL4
0d3ee8  LAB_0d3ee8: mov r4,0xcac8
0d3eec  cmp r4,#0x0
0d3eee  jmpr cc_NE,0x0d3f04
0d3ef0  jb 0xfd34.0x1,0x0d3f04
0d3ef4  bset 0xfd34.0x1
0d3ef6  mov r12,#0x0
0d3ef8  calls 0x0e683c
0d3efc  movb RL4,#0x96
0d3f00  movb 0xe317,RL4
0d3f04  LAB_0d3f04: mov r4,0xcac8
0d3f08  cmp r4,#0x0
0d3f0a  jmpr cc_EQ,0x0d3f1c
0d3f0c  mov r5,0xd2a0
0d3f10  cmp r5,#0x0
0d3f12  jmpr cc_NE,0x0d3f1c
0d3f14  bclr 0xfd34.0x1
0d3f16  mov r12,#0x0
0d3f18  calls 0x0e67d2
0d3f1c  LAB_0d3f1c: jnb 0xfd34.0x1,0x0d3f2e
0d3f20  movb RL4,0xe317
0d3f24  cmpb RL4,#0x0
0d3f26  jmpr cc_NE,0x0d3f2e
0d3f28  mov r12,#0x0
0d3f2a  calls 0x0e67d2
0d3f2e  LAB_0d3f2e: movb RL4,0xe318
0d3f32  cmpb RL4,#0x0
0d3f34  jmpr cc_ULE,0x0d3f3c
0d3f36  subb RL4,#0x1
0d3f38  movb 0xe318,RL4
0d3f3c  LAB_0d3f3c: mov r4,0xcac8
0d3f40  cmp r4,#0x1
0d3f42  jmpr cc_NE,0x0d3f58
0d3f44  jb 0xfd34.0x2,0x0d3f58
0d3f48  bset 0xfd34.0x2
0d3f4a  mov r12,#0x1
0d3f4c  calls 0x0e683c
0d3f50  movb RL4,#0x96
0d3f54  movb 0xe318,RL4
0d3f58  LAB_0d3f58: mov r4,0xcac8
0d3f5c  cmp r4,#0x1
0d3f5e  jmpr cc_EQ,0x0d3f70
0d3f60  mov r5,0xd2a0
0d3f64  cmp r5,#0x1
0d3f66  jmpr cc_NE,0x0d3f70
0d3f68  bclr 0xfd34.0x2
0d3f6a  mov r12,#0x1
0d3f6c  calls 0x0e67d2
0d3f70  LAB_0d3f70: jnb 0xfd34.0x2,0x0d3f82
0d3f74  movb RL4,0xe318
0d3f78  cmpb RL4,#0x0
0d3f7a  jmpr cc_NE,0x0d3f82
0d3f7c  mov r12,#0x1
0d3f7e  calls 0x0e67d2
0d3f82  LAB_0d3f82: movb RL4,0xe319
0d3f86  cmpb RL4,#0x0
0d3f88  jmpr cc_ULE,0x0d3f90
0d3f8a  subb RL4,#0x1
0d3f8c  movb 0xe319,RL4
0d3f90  LAB_0d3f90: mov r4,0xcac8
0d3f94  cmp r4,#0x2
0d3f96  jmpr cc_NE,0x0d3fac
0d3f98  jb 0xfd34.0x3,0x0d3fac
0d3f9c  bset 0xfd34.0x3
0d3f9e  mov r12,#0x2
0d3fa0  calls 0x0e683c
0d3fa4  movb RL4,#0x96
0d3fa8  movb 0xe319,RL4
0d3fac  LAB_0d3fac: mov r4,0xcac8
0d3fb0  cmp r4,#0x2
0d3fb2  jmpr cc_EQ,0x0d3fc4
0d3fb4  mov r5,0xd2a0
0d3fb8  cmp r5,#0x2
0d3fba  jmpr cc_NE,0x0d3fc4
0d3fbc  bclr 0xfd34.0x3
0d3fbe  mov r12,#0x2
0d3fc0  calls 0x0e67d2
0d3fc4  LAB_0d3fc4: jnb 0xfd34.0x3,0x0d3fd6
0d3fc8  movb RL4,0xe319
0d3fcc  cmpb RL4,#0x0
0d3fce  jmpr cc_NE,0x0d3fd6
0d3fd0  mov r12,#0x2
0d3fd2  calls 0x0e67d2
0d3fd6  LAB_0d3fd6: movb RL4,0xe31a
0d3fda  cmpb RL4,#0x0
0d3fdc  jmpr cc_ULE,0x0d3fe4
0d3fde  subb RL4,#0x1
0d3fe0  movb 0xe31a,RL4
0d3fe4  LAB_0d3fe4: mov r4,0xcac8
0d3fe8  cmp r4,#0x3
0d3fea  jmpr cc_NE,0x0d4000
0d3fec  jb 0xfd34.0x5,0x0d4000
0d3ff0  bset 0xfd34.0x5
0d3ff2  mov r12,#0x3
0d3ff4  calls 0x0e683c
0d3ff8  movb RL4,#0x96
0d3ffc  movb 0xe31a,RL4
0d4000  LAB_0d4000: mov r4,0xcac8
0d4004  cmp r4,#0x3
0d4006  jmpr cc_EQ,0x0d4018
0d4008  mov r5,0xd2a0
0d400c  cmp r5,#0x3
0d400e  jmpr cc_NE,0x0d4018
0d4010  bclr 0xfd34.0x5
0d4012  mov r12,#0x3
0d4014  calls 0x0e67d2
0d4018  LAB_0d4018: jnb 0xfd34.0x5,0x0d4050
0d401c  movb RL4,0xe31a
0d4020  cmpb RL4,#0x0
0d4022  jmpr cc_NE,0x0d4050
0d4024  mov r12,#0x3
0d4026  calls 0x0e67d2
0d402a  jmpr cc_UC,0x0d4050
0d402c  LAB_0d402c: jb 0xfdd4.0x8,0x0d4050
0d4030  mov r12,#0x0
0d4032  calls 0x0e67d2
0d4036  bclr 0xfd34.0x1
0d4038  mov r12,#0x1
0d403a  calls 0x0e67d2
0d403e  bclr 0xfd34.0x2
0d4040  mov r12,#0x2
0d4042  calls 0x0e67d2
0d4046  bclr 0xfd34.0x3
0d4048  mov r12,#0x3
0d404a  calls 0x0e67d2
0d404e  bclr 0xfd34.0x5
0d4050  LAB_0d4050: mov r4,0xcac8
0d4054  mov 0xd2a0,r4
0d4058  LAB_0d4058: bmov 0xfd74.0xe,0xfd74.0xf
0d405c  mov r4,0xca94
0d4060  jnb r4.0x7,0x0d40c4
0d4064  jnb 0xfdd4.0x8,0x0d40ea
0d4068  bset 0xfd34.0x4
0d406a  mov r5,0xcac8
0d406e  cmp r5,#0x0
0d4070  jmpr cc_NE,0x0d4078
0d4072  mov 0xcae2,0xff1c
0d4076  jmpr cc_UC,0x0d4080
0d4078  LAB_0d4078: mov r4,#0x1000
0d407c  mov 0xcae2,r4
0d4080  LAB_0d4080: mov r4,0xcac8
0d4084  cmp r4,#0x1
0d4086  jmpr cc_NE,0x0d408e
0d4088  mov 0xcae4,0xff1c
0d408c  jmpr cc_UC,0x0d4096
0d408e  LAB_0d408e: mov r4,#0x1000
0d4092  mov 0xcae4,r4
0d4096  LAB_0d4096: mov r4,0xcac8
0d409a  cmp r4,#0x2
0d409c  jmpr cc_NE,0x0d40a4
0d409e  mov 0xcae6,0xff1c
0d40a2  jmpr cc_UC,0x0d40ac
0d40a4  LAB_0d40a4: mov r4,#0x1000
0d40a8  mov 0xcae6,r4
0d40ac  LAB_0d40ac: mov r4,0xcac8
0d40b0  cmp r4,#0x3
0d40b2  jmpr cc_NE,0x0d40ba
0d40b4  mov 0xcae8,0xff1c
0d40b8  rets
0d40ba  LAB_0d40ba: mov r4,#0x1000
0d40be  mov 0xcae8,r4
0d40c2  rets
0d40c4  LAB_0d40c4: jnb 0xfdd4.0x8,0x0d40ea
0d40c8  bclr 0xfd34.0x4
0d40ca  mov r4,#0x1000
0d40ce  mov 0xcae2,r4
0d40d2  mov r5,#0x1000
0d40d6  mov 0xcae4,r5
0d40da  mov r2,#0x1000
0d40de  mov 0xcae6,r2
0d40e2  mov r3,#0x1000
0d40e6  mov 0xcae8,r3
0d40ea  LAB_0d40ea: rets
*/

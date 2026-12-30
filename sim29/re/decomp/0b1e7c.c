// obd_readiness_scan_step @ 0b1e7c  (460 bytes)

/* Incremental scan (20 DTCs/call up to 127) over 0x9231A/0x9231E + 0xF0CBE updating OBD-II
   readiness bitmasks 0xC822/0xC823 */

void obd_readiness_scan_step(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  byte bVar5;
  ushort uVar6;
  
  for (uVar6 = DAT_00c81e; (uVar6 < 0x7f && (sVar3 = DAT_00c81e, uVar6 < sVar3 + 0x14U));
      uVar6 = uVar6 + 1) {
    uVar2 = uVar6 * 10;
    uVar1 = *(ushort *)((uint3)uVar2 + 0x9231e) & 0xf;
    if ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(uVar2 + 0x631a & 0x3fff) + 0xf0000)
                                             + 0x10U & 0x3fff) + 0xf0000) & 0xf) + 0xf0cbe) & 0x10)
        != 0) {
      switch(uVar1) {
      case 1:
        bVar4 = v_obd_readiness_a;
        v_obd_readiness_a = bVar4 | 4;
        break;
      case 2:
        bVar4 = v_obd_readiness_a;
        v_obd_readiness_a = bVar4 | 2;
        break;
      case 3:
        bVar4 = v_obd_readiness_a;
        v_obd_readiness_a = bVar4 | 1;
        break;
      case 4:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 1;
        break;
      case 5:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 4;
        break;
      case 6:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 8;
        break;
      case 7:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 0x20;
        break;
      case 8:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 0x80;
        break;
      case 9:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 2;
        break;
      case 10:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 0x10;
        break;
      case 0xb:
        bVar4 = v_obd_readiness_b;
        v_obd_readiness_b = bVar4 | 0x40;
        break;
      default:
        bVar4 = v_obd_readiness_a;
        v_obd_readiness_a = bVar4 | 4;
      }
    }
    if (((*(ushort *)((uint3)(*(ushort *)((uint3)uVar2 + 0x9231c) & 0x3fff) + 0xf0000) & 0x20) == 0)
       && ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)(uVar2 + 0x631a & 0x3fff) +
                                                          0xf0000) + 0x10U & 0x3fff) + 0xf0000) &
                             0xf) + 0xf0cbe) & 0x10) != 0)) {
      switch(uVar1) {
      case 1:
        bVar4 = DAT_00c820;
        DAT_00c820 = bVar4 | 4;
        break;
      case 2:
        bVar4 = DAT_00c820;
        DAT_00c820 = bVar4 | 2;
        break;
      case 3:
        bVar4 = DAT_00c820;
        DAT_00c820 = bVar4 | 1;
        break;
      case 4:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 1;
        break;
      case 5:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 4;
        break;
      case 6:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 8;
        break;
      case 7:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 0x20;
        break;
      case 8:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 0x80;
        break;
      case 9:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 2;
        break;
      case 10:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 0x10;
        break;
      case 0xb:
        bVar4 = DAT_00c821;
        DAT_00c821 = bVar4 | 0x40;
        break;
      default:
        bVar4 = DAT_00c820;
        DAT_00c820 = bVar4 | 4;
      }
    }
  }
  if (uVar6 < 0x7e) {
    sVar3 = DAT_00c81e;
    DAT_00c81e = sVar3 + 0x14;
    uVar6 = DAT_00c81e;
    if (0x7d < uVar6) {
      DAT_00c81e = 0x7e;
    }
  }
  else {
    bVar5 = v_obd_readiness_a;
    bVar4 = DAT_00c820;
    DAT_00c820 = bVar4 | ~bVar5;
    bVar5 = v_obd_readiness_b;
    bVar4 = DAT_00c821;
    DAT_00c821 = bVar4 | ~bVar5;
    bVar4 = DAT_00c820;
    DAT_00c820 = bVar4 & c_obd_rdy_supp_b;
    bVar4 = DAT_00c821;
    DAT_00c821 = bVar4 & c_obd_rdy_supp_c;
    bVar5 = DAT_00c821;
    bVar4 = DAT_00c820;
    DAT_00c81a = (ushort)bVar5 * 0x100 + (ushort)bVar4;
    DAT_00c81e = 0x7f;
  }
  return;
}


/* ---- disassembly ----
0b1e7c  sub r0,#0x2
0b1e7e  mov r12,0xc81e
0b1e82  jmpa cc_UC,0x0b1fd2
0b1e86  LAB_0b1e86: mov r14,r12
0b1e88  shl r14,#0x2
0b1e8a  add r14,r12
0b1e8c  shl r14,#0x1
0b1e8e  mov r4,[r14+#0x631c]
0b1e92  mov [r0],[r4]
0b1e94  mov r13,[r14+#0x631e]
0b1e98  and r13,#0xf
0b1e9c  mov r15,#0x631a
0b1ea0  add r15,r14
0b1ea2  mov r5,[r15]
0b1ea4  movb RL4,[r5+#0x10]
0b1ea8  movbz r4,RL4
0b1eaa  and r4,#0xf
0b1eae  movb RL5,[r4+#0xcbe]
0b1eb2  movbz r4,RL5
0b1eb4  and r4,#0x10
0b1eb8  cmp r4,#0x0
0b1eba  jmpr cc_EQ,0x0b1f36
0b1ebc  mov r4,r13
0b1ebe  sub r4,#0x1
0b1ec0  cmp r4,#0xa
0b1ec4  default: jmpr cc_UGT,0x0b1f28
0b1ec6  shl r4,#0x1
0b1ec8  add r4,#0x6a7e
0b1ecc  mov r4,[r4]
0b1ece  switchD: jmpi cc_UC,[r4]
0b1ed0  caseD_2: movb RL4,#0x2
0b1ed2  orb 0xc822,RL4
0b1ed6  jmpr cc_UC,0x0b1f36
0b1ed8  caseD_1: movb RL4,#0x4
0b1eda  orb 0xc822,RL4
0b1ede  jmpr cc_UC,0x0b1f36
0b1ee0  caseD_4: movb RL4,#0x1
0b1ee2  orb 0xc823,RL4
0b1ee6  jmpr cc_UC,0x0b1f36
0b1ee8  caseD_9: movb RL4,#0x2
0b1eea  orb 0xc823,RL4
0b1eee  jmpr cc_UC,0x0b1f36
0b1ef0  caseD_5: movb RL4,#0x4
0b1ef2  orb 0xc823,RL4
0b1ef6  jmpr cc_UC,0x0b1f36
0b1ef8  caseD_6: movb RL4,#0x8
0b1efa  orb 0xc823,RL4
0b1efe  jmpr cc_UC,0x0b1f36
0b1f00  caseD_a: movb RL4,#0x10
0b1f04  orb 0xc823,RL4
0b1f08  jmpr cc_UC,0x0b1f36
0b1f0a  caseD_7: movb RL4,#0x20
0b1f0e  orb 0xc823,RL4
0b1f12  jmpr cc_UC,0x0b1f36
0b1f14  caseD_b: movb RL4,#0x40
0b1f18  orb 0xc823,RL4
0b1f1c  jmpr cc_UC,0x0b1f36
0b1f1e  caseD_8: movb RL4,#0x80
0b1f22  orb 0xc823,RL4
0b1f26  jmpr cc_UC,0x0b1f36
0b1f28  LAB_0b1f28: movb RL4,#0x4
0b1f2a  orb 0xc822,RL4
0b1f2e  jmpr cc_UC,0x0b1f36
0b1f30  caseD_3: movb RL4,#0x1
0b1f32  orb 0xc822,RL4
0b1f36  LAB_0b1f36: mov r4,[r0]
0b1f38  jb r4.0x5,0x0b1fd0
0b1f3c  mov r5,[r15]
0b1f3e  movb RL4,[r5+#0x10]
0b1f42  movbz r4,RL4
0b1f44  and r4,#0xf
0b1f48  movb RL5,[r4+#0xcbe]
0b1f4c  movbz r4,RL5
0b1f4e  and r4,#0x10
0b1f52  cmp r4,#0x0
0b1f54  jmpr cc_EQ,0x0b1fd0
0b1f56  mov r4,r13
0b1f58  sub r4,#0x1
0b1f5a  cmp r4,#0xa
0b1f5e  default: jmpr cc_UGT,0x0b1fca
0b1f60  shl r4,#0x1
0b1f62  add r4,#0x6a94
0b1f66  mov r4,[r4]
0b1f68  switchD: jmpi cc_UC,[r4]
0b1f6a  caseD_3: movb RL4,#0x1
0b1f6c  orb 0xc820,RL4
0b1f70  jmpr cc_UC,0x0b1fd0
0b1f72  caseD_2: movb RL4,#0x2
0b1f74  orb 0xc820,RL4
0b1f78  jmpr cc_UC,0x0b1fd0
0b1f7a  caseD_1: movb RL4,#0x4
0b1f7c  orb 0xc820,RL4
0b1f80  jmpr cc_UC,0x0b1fd0
0b1f82  caseD_4: movb RL4,#0x1
0b1f84  orb 0xc821,RL4
0b1f88  jmpr cc_UC,0x0b1fd0
0b1f8a  caseD_9: movb RL4,#0x2
0b1f8c  orb 0xc821,RL4
0b1f90  jmpr cc_UC,0x0b1fd0
0b1f92  caseD_5: movb RL4,#0x4
0b1f94  orb 0xc821,RL4
0b1f98  jmpr cc_UC,0x0b1fd0
0b1f9a  caseD_6: movb RL4,#0x8
0b1f9c  orb 0xc821,RL4
0b1fa0  jmpr cc_UC,0x0b1fd0
0b1fa2  caseD_a: movb RL4,#0x10
0b1fa6  orb 0xc821,RL4
0b1faa  jmpr cc_UC,0x0b1fd0
0b1fac  caseD_7: movb RL4,#0x20
0b1fb0  orb 0xc821,RL4
0b1fb4  jmpr cc_UC,0x0b1fd0
0b1fb6  caseD_b: movb RL4,#0x40
0b1fba  orb 0xc821,RL4
0b1fbe  jmpr cc_UC,0x0b1fd0
0b1fc0  caseD_8: movb RL4,#0x80
0b1fc4  orb 0xc821,RL4
0b1fc8  jmpr cc_UC,0x0b1fd0
0b1fca  LAB_0b1fca: movb RL4,#0x4
0b1fcc  orb 0xc820,RL4
0b1fd0  LAB_0b1fd0: add r12,#0x1
0b1fd2  LAB_0b1fd2: cmp r12,#0x7f
0b1fd6  jmpr cc_NC,0x0b1fe6
0b1fd8  mov r4,0xc81e
0b1fdc  add r4,#0x14
0b1fe0  cmp r12,r4
0b1fe2  jmpa cc_C,0x0b1e86
0b1fe6  LAB_0b1fe6: cmp r12,#0x7e
0b1fea  jmpr cc_C,0x0b202a
0b1fec  movb RL4,0xc822
0b1ff0  cplb RL4
0b1ff2  orb 0xc820,RL4
0b1ff6  movb RL4,0xc823
0b1ffa  cplb RL4
0b1ffc  orb 0xc821,RL4
0b2000  movb RL4,0x1d3d
0b2004  andb 0xc820,RL4
0b2008  movb RL5,0x1d3e
0b200c  andb 0xc821,RL5
0b2010  movbz r4,0xc821
0b2014  shl r4,#0x8
0b2016  movbz r5,0xc820
0b201a  add r4,r5
0b201c  mov 0xc81a,r4
0b2020  mov r5,#0x7f
0b2024  mov 0xc81e,r5
0b2028  jmpr cc_UC,0x0b2044
0b202a  LAB_0b202a: mov r4,#0x14
0b202e  add 0xc81e,r4
0b2032  mov r4,0xc81e
0b2036  cmp r4,#0x7e
0b203a  jmpr cc_C,0x0b2044
0b203c  mov r5,#0x7e
0b2040  mov 0xc81e,r5
0b2044  LAB_0b2044: add r0,#0x2
0b2046  rets
*/

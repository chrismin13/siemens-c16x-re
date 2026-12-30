// thr_limphome_learn_step @ 0d6290  (222 bytes)

/* Helper (0d5212): 5 ms limp-home rest min/max tracker (0xD302..0xD308) verifying TPS1/TPS2
   stability within band 0xF2120 */

void thr_limphome_learn_step(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  short sVar4;
  short sVar5;
  ushort uVar6;
  ushort unaff_r9;
  ushort uVar7;
  
  if (DAT_00f403 == '\0') {
    uVar7 = DAT_00fd7a;
    DAT_00fd7a = uVar7 & 0x7fff;
    uVar7 = 0;
    goto LAB_0d6366;
  }
  uVar7 = v_tps1_adc;
  uVar2 = DAT_00d30a;
  uVar3 = DAT_00d30a;
  if ((uVar7 == uVar3 || uVar7 < uVar2) && (uVar2 = DAT_00d30c, uVar2 <= uVar7)) {
    uVar2 = v_tps2_adc;
    uVar3 = DAT_00d30e;
    uVar6 = DAT_00d30e;
    if ((uVar2 != uVar6 && uVar3 <= uVar2) || (uVar3 = DAT_00d310, uVar2 < uVar3)) goto LAB_0d635e;
    uVar2 = DAT_00d302;
    uVar3 = DAT_00d302;
    if (uVar7 == uVar3 || uVar7 < uVar2) {
      uVar7 = v_tps1_adc;
      uVar2 = DAT_00d306;
      if (uVar7 < uVar2) {
        DAT_00d306 = uVar7;
      }
    }
    else {
      DAT_00d302 = uVar7;
    }
    uVar7 = v_tps2_adc;
    uVar2 = DAT_00d304;
    uVar3 = DAT_00d304;
    if (uVar7 == uVar3 || uVar7 < uVar2) {
      uVar7 = v_tps2_adc;
      uVar2 = DAT_00d308;
      if (uVar7 < uVar2) {
        DAT_00d308 = uVar7;
      }
    }
    else {
      DAT_00d304 = uVar7;
    }
    sVar4 = DAT_00d302;
    sVar5 = DAT_00d306;
    if (DAT_0f2120 < (ushort)(sVar4 - sVar5)) {
LAB_0d632a:
      DAT_00f404 = DAT_0f1efe;
      uVar1 = v_tps1_adc;
      DAT_00e4c0 = uVar1;
      uVar1 = v_tps2_adc;
      DAT_00e4c2 = uVar1;
      uVar1 = v_tps1_adc;
      DAT_00d306 = uVar1;
      DAT_00d302 = uVar1;
      uVar1 = v_tps2_adc;
      DAT_00d308 = uVar1;
      DAT_00d304 = uVar1;
      uVar7 = unaff_r9 | 1;
    }
    else {
      sVar4 = DAT_00d304;
      sVar5 = DAT_00d308;
      if (DAT_0f2120 < (ushort)(sVar4 - sVar5)) goto LAB_0d632a;
      if (DAT_00f404 == '\0') {
        uVar7 = DAT_00fd7a;
        DAT_00fd7a = uVar7 | 0x8000;
        uVar7 = 0;
      }
      else {
        DAT_00f404 = DAT_00f404 + -1;
        uVar7 = unaff_r9 | 1;
      }
    }
  }
  else {
LAB_0d635e:
    uVar7 = DAT_00fd7a;
    DAT_00fd7a = uVar7 & 0x7fff;
    uVar7 = unaff_r9 | 1;
  }
  DAT_00f403 = DAT_00f403 + -1;
LAB_0d6366:
  uVar1 = PSW;
  uVar2 = PSW;
  PSW = uVar2 & 0xffbf | (uVar7 & 1) << 6;
  return;
}


/* ---- disassembly ----
0d6290  mov [-r0],r9
0d6292  movb RL4,0xf403
0d6296  cmpb RL4,#0x0
0d6298  jmpr cc_NE,0x0d62a0
0d629a  bclr 0xfd7a.0xf
0d629c  bclr r9.0x0
0d629e  jmpr cc_UC,0x0d6366
0d62a0  LAB_0d62a0: mov r4,0xd2f6
0d62a4  cmp r4,0xd30a
0d62a8  jmpr cc_UGT,0x0d635e
0d62aa  cmp r4,0xd30c
0d62ae  jmpr cc_C,0x0d635e
0d62b0  mov r5,0xd2f8
0d62b4  cmp r5,0xd30e
0d62b8  jmpr cc_UGT,0x0d635e
0d62ba  cmp r5,0xd310
0d62be  jmpr cc_C,0x0d635e
0d62c0  cmp r4,0xd302
0d62c4  jmpr cc_ULE,0x0d62cc
0d62c6  mov 0xd302,r4
0d62ca  jmpr cc_UC,0x0d62da
0d62cc  LAB_0d62cc: mov r4,0xd2f6
0d62d0  cmp r4,0xd306
0d62d4  jmpr cc_NC,0x0d62da
0d62d6  mov 0xd306,r4
0d62da  LAB_0d62da: mov r4,0xd2f8
0d62de  cmp r4,0xd304
0d62e2  jmpr cc_ULE,0x0d62ea
0d62e4  mov 0xd304,r4
0d62e8  jmpr cc_UC,0x0d62f8
0d62ea  LAB_0d62ea: mov r4,0xd2f8
0d62ee  cmp r4,0xd308
0d62f2  jmpr cc_NC,0x0d62f8
0d62f4  mov 0xd308,r4
0d62f8  LAB_0d62f8: mov r4,0xd302
0d62fc  sub r4,0xd306
0d6300  cmp r4,0x2120
0d6304  jmpr cc_UGT,0x0d632a
0d6306  mov r4,0xd304
0d630a  sub r4,0xd308
0d630e  cmp r4,0x2120
0d6312  jmpr cc_UGT,0x0d632a
0d6314  movb RL4,0xf404
0d6318  cmpb RL4,#0x0
0d631a  jmpr cc_NE,0x0d6322
0d631c  bset 0xfd7a.0xf
0d631e  bclr r9.0x0
0d6320  jmpr cc_UC,0x0d6362
0d6322  LAB_0d6322: addb 0xf404,0xff1e
0d6326  bset r9.0x0
0d6328  jmpr cc_UC,0x0d6362
0d632a  LAB_0d632a: movb RL4,0x1efe
0d632e  movb 0xf404,RL4
0d6332  mov r4,0xd2f6
0d6336  mov 0xe4c0,r4
0d633a  mov r5,0xd2f8
0d633e  mov 0xe4c2,r5
0d6342  mov r2,0xd2f6
0d6346  mov 0xd306,r2
0d634a  mov 0xd302,r2
0d634e  mov r3,0xd2f8
0d6352  mov 0xd308,r3
0d6356  mov 0xd304,r3
0d635a  bset r9.0x0
0d635c  jmpr cc_UC,0x0d6362
0d635e  LAB_0d635e: bclr 0xfd7a.0xf
0d6360  bset r9.0x0
0d6362  LAB_0d6362: addb 0xf403,0xff1e
0d6366  LAB_0d6366: bmov 0xff10.0x6,r9.0x0
0d636a  mov r9,[r0+]
0d636c  rets
*/

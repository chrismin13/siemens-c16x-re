// air_charge_filt_deriv @ 0c8f48  (80 bytes)

/* Segment (0c7c3e): computes charge derivative 0xD0DE = 0xD046 - 0xD0E4, asymmetric PT1 filtered
   charge 0xD0E0 (instant track on rise > 0xF1BAA), and deficit 0xD0E2 */

void air_charge_filt_deriv(void)

{
  short sVar1;
  short sVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  sVar1 = v_air_charge;
  sVar2 = DAT_00d0e4;
  v_air_charge_deriv = sVar1 - sVar2;
  uVar4 = v_air_charge;
  DAT_00d0e4 = uVar4;
  sVar1 = v_air_charge_deriv;
  sVar2 = v_air_charge_deriv;
  if (DAT_0f1baa - sVar2 < 0 == SBORROW2(DAT_0f1baa,sVar1)) {
    uVar3 = v_air_charge_filt;
    uVar4 = v_air_charge;
    uVar4 = lib_lerp_u16(uVar3,uVar4,(ushort)DAT_0f1ba8 << 8);
    v_air_charge_filt = uVar4;
  }
  else {
    uVar4 = v_air_charge;
    v_air_charge_filt = uVar4;
  }
  uVar3 = v_air_charge_filt;
  uVar4 = v_air_charge;
  uVar4 = lib_sub_sat_u16(uVar3,uVar4);
  DAT_00d0e2 = uVar4;
  return;
}


/* ---- disassembly ----
0c8f48  mov r4,0xd046
0c8f4c  sub r4,0xd0e4
0c8f50  mov 0xd0de,r4
0c8f54  mov r5,0xd046
0c8f58  mov 0xd0e4,r5
0c8f5c  mov r2,0x1baa
0c8f60  cmp r2,0xd0de
0c8f64  jmpr cc_SGE,0x0c8f70
0c8f66  mov r3,0xd046
0c8f6a  mov 0xd0e0,r3
0c8f6e  jmpr cc_UC,0x0c8f86
0c8f70  LAB_0c8f70: mov r12,0xd0e0
0c8f74  mov r13,0xd046
0c8f78  movbz r14,0x1ba8
0c8f7c  shl r14,#0x8
0c8f7e  calls 0x098580
0c8f82  mov 0xd0e0,r4
0c8f86  LAB_0c8f86: mov r12,0xd0e0
0c8f8a  mov r13,0xd046
0c8f8e  calls 0x09909e
0c8f92  mov 0xd0e2,r4
0c8f96  rets
*/

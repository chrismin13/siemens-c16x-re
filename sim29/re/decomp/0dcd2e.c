// fuel_tc_load_delta @ 0dcd2e  (160 bytes)

/* called by 0dc790: computes signed fuel/load step 0xD492 = 0xD102 - 0xD498 with asymmetric pos/neg
   deadbands (0xFB3D2/0xFB352) and post-cut lean-step mask 0xE3A7 */

void fuel_tc_load_delta(void)

{
  undefined2 uVar1;
  undefined2 uVar2;
  char cVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  
  uVar1 = v_fuel_mass_base;
  uVar2 = DAT_00d498;
  sVar4 = lib_sub_u16_sat_s16(uVar1,uVar2);
  v_fuel_tc_delta = sVar4;
  if (sVar4 < 0) {
    uVar5 = lib_split2d_u16(0x3352,0x3e);
    sVar4 = v_fuel_tc_delta;
    if (sVar4 < 0) {
      sVar4 = v_fuel_tc_delta;
      uVar6 = -sVar4;
    }
    else {
      uVar6 = v_fuel_tc_delta;
    }
    if (uVar6 <= uVar5) {
      v_fuel_tc_delta = 0;
    }
  }
  else {
    uVar5 = lib_split2d_u16(0x33d2,0x3e);
    sVar4 = v_fuel_tc_delta;
    if (sVar4 < 0) {
      sVar4 = v_fuel_tc_delta;
      uVar6 = -sVar4;
    }
    else {
      uVar6 = v_fuel_tc_delta;
    }
    if (uVar6 <= uVar5) {
      v_fuel_tc_delta = 0;
    }
  }
  cVar3 = DAT_00e3a7;
  if ((cVar3 != '\0') && (sVar4 = v_fuel_tc_delta, sVar4 < 0)) {
    v_fuel_tc_delta = 0;
  }
  cVar3 = DAT_00e3a8;
  if (((cVar3 != '\0') && (uVar5 = v_mon_flags_fd2c, (uVar5 & 0x2000) != 0)) &&
     (sVar4 = v_fuel_tc_delta, 0 < sVar4)) {
    v_fuel_tc_delta = 0;
  }
  return;
}


/* ---- disassembly ----
0dcd2e  mov r12,0xd102
0dcd32  mov r13,0xd498
0dcd36  calls 0x098ffa
0dcd3a  mov 0xd492,r4
0dcd3e  cmp r4,#0x0
0dcd40  jmpr cc_SGE,0x0dcd72
0dcd42  mov r12,#0x3352
0dcd46  mov r13,#0x3e
0dcd4a  calls 0x0974f2
0dcd4e  mov [-r0],r4
0dcd50  mov r4,0xd492
0dcd54  cmp r4,#0x0
0dcd56  jmpr cc_SGE,0x0dcd62
0dcd58  jmpr cc_UC,0x0dcd5a
0dcd5a  LAB_0dcd5a: mov r4,0xd492
0dcd5e  neg r4
0dcd60  jmpr cc_UC,0x0dcd66
0dcd62  LAB_0dcd62: mov r4,0xd492
0dcd66  LAB_0dcd66: mov r5,[r0+]
0dcd68  cmp r4,r5
0dcd6a  jmpr cc_UGT,0x0dcda0
0dcd6c  mov 0xd492,0xff1c
0dcd70  jmpr cc_UC,0x0dcda0
0dcd72  LAB_0dcd72: mov r12,#0x33d2
0dcd76  mov r13,#0x3e
0dcd7a  calls 0x0974f2
0dcd7e  mov [-r0],r4
0dcd80  mov r4,0xd492
0dcd84  cmp r4,#0x0
0dcd86  jmpr cc_SGE,0x0dcd92
0dcd88  jmpr cc_UC,0x0dcd8a
0dcd8a  LAB_0dcd8a: mov r4,0xd492
0dcd8e  neg r4
0dcd90  jmpr cc_UC,0x0dcd96
0dcd92  LAB_0dcd92: mov r4,0xd492
0dcd96  LAB_0dcd96: mov r5,[r0+]
0dcd98  cmp r4,r5
0dcd9a  jmpr cc_UGT,0x0dcda0
0dcd9c  mov 0xd492,0xff1c
0dcda0  LAB_0dcda0: movb RL4,0xe3a7
0dcda4  cmpb RL4,#0x0
0dcda6  jmpr cc_EQ,0x0dcdb4
0dcda8  mov r4,0xd492
0dcdac  cmp r4,#0x0
0dcdae  jmpr cc_SGE,0x0dcdb4
0dcdb0  mov 0xd492,0xff1c
0dcdb4  LAB_0dcdb4: movb RL4,0xe3a8
0dcdb8  cmpb RL4,#0x0
0dcdba  jmpr cc_EQ,0x0dcdcc
0dcdbc  jnb 0xfd2c.0xd,0x0dcdcc
0dcdc0  mov r4,0xd492
0dcdc4  cmp r4,#0x0
0dcdc6  jmpr cc_SLE,0x0dcdcc
0dcdc8  mov 0xd492,0xff1c
0dcdcc  LAB_0dcdcc: ret
*/

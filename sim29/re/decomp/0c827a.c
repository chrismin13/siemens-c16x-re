// air_cyl_flow_calc @ 0c827a  (102 bytes)

/* Evaluates linear VE cylinder airflow flow = (p * slope 0xD0A6 >> 11) - offset 0xD0A4 + 0xD0EC
   (clamped u16) */

undefined2 air_cyl_flow_calc(undefined2 param_1)

{
  short sVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  uVar3 = v_air_ve_slope;
  uVar2 = lib_mul_u16_shrn_sat_b(param_1,uVar3,0xb);
  uVar3 = v_air_ve_offset;
  uVar4 = lib_sub_sat_s32(uVar2,0,uVar3,0);
  sVar1 = DAT_00d0ec;
  iVar5 = lib_add_sat_s32((short)uVar4,(short)((uint)uVar4 >> 0x10),sVar1 >> 0xf);
  uVar3 = (undefined2)iVar5;
  if ((iVar5 < 0) || (iVar5 < 0x10000)) {
    if ((iVar5 < 0x10000) && (iVar5 < 0)) {
      uVar3 = 0;
    }
  }
  else {
    uVar3 = 0xffff;
  }
  return uVar3;
}


/* ---- disassembly ----
0c827a  mov [-r0],r12
0c827c  mov [-r0],r9
0c827e  mov [-r0],r8
0c8280  mov r12,[r0+#0x4]
0c8284  mov r13,0xd0a6
0c8288  mov r14,#0xb
0c828a  calls 0x098e68
0c828e  mov r5,#0x0
0c8290  mov r12,r4
0c8292  mov r13,r5
0c8294  mov r14,0xd0a4
0c8298  mov r15,#0x0
0c829a  calls 0x0990ec
0c829e  mov r12,r4
0c82a0  mov r13,r5
0c82a2  mov r14,0xd0ec
0c82a6  mov r15,r14
0c82a8  ashr r15,#0xf
0c82aa  calls 0x098480
0c82ae  mov r8,r4
0c82b0  mov r9,r5
0c82b2  cmp r9,#0x0
0c82b4  jmpr cc_SLT,0x0c82c6
0c82b6  jmpr cc_SGT,0x0c82be
0c82b8  cmp r8,#0xffff
0c82bc  jmpr cc_ULE,0x0c82c6
0c82be  LAB_0c82be: jmpr cc_UC,0x0c82c0
0c82c0  LAB_0c82c0: mov r4,#0xffff
0c82c4  jmpr cc_UC,0x0c82d8
0c82c6  LAB_0c82c6: cmp r9,#0x0
0c82c8  jmpr cc_SGT,0x0c82d6
0c82ca  jmpr cc_SLT,0x0c82d0
0c82cc  cmp r8,#0x0
0c82ce  jmpr cc_NC,0x0c82d6
0c82d0  LAB_0c82d0: jmpr cc_UC,0x0c82d2
0c82d2  LAB_0c82d2: mov r4,#0x0
0c82d4  jmpr cc_UC,0x0c82d8
0c82d6  LAB_0c82d6: mov r4,r8
0c82d8  LAB_0c82d8: mov r8,[r0+]
0c82da  mov r9,[r0+]
0c82dc  add r0,#0x2
0c82de  ret
*/

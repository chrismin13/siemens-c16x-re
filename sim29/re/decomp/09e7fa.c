// alt_com_load_shed_step @ 09e7fa  (288 bytes)

/* Idle surge-damping helper (called by 09e68e state 2/3): double-filters ALT_MON duty (0xE02B/C),
   trims voltage setpoint 0xE42C on positive duty spikes (clamped 0xF2142..0xF2140 = 12.6..14.45 V)
    */

void alt_com_load_shed_step(void)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  undefined2 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  bVar2 = v_alt_shed_filt2;
  uVar6 = v_alt_mon_duty_raw;
  uVar5 = v_alt_shed_filt1;
  uVar7 = lib_sub_u16_sat_s16(uVar6,uVar5);
  uVar7 = lib_muldiv_s16_u16_u16_trunc_sat(uVar7,DAT_0f17f6,0x400);
  uVar6 = v_alt_shed_filt1;
  uVar7 = lib_add_u16_s16_sat_u16(uVar6,uVar7);
  uVar5 = lib_u16_to_u8_sat(uVar7);
  v_alt_shed_filt1 = uVar5;
  uVar6 = v_alt_shed_filt2;
  uVar7 = lib_sub_u16_sat_s16(uVar5,uVar6);
  uVar7 = lib_muldiv_s16_u16_u16_trunc_sat(uVar7,DAT_0f17f6,0x400);
  uVar6 = v_alt_shed_filt2;
  uVar7 = lib_add_u16_s16_sat_u16(uVar6,uVar7);
  uVar6 = lib_u16_to_u8_sat(uVar7);
  v_alt_shed_filt2 = uVar6;
  bVar3 = v_alt_shed_filt2;
  if (bVar2 < bVar3) {
    uVar8 = lib_sub_sat_u8(uVar6,bVar2);
    iVar1 = (uint)(uVar8 & 0xff) * (uint)DAT_0f17f4;
    uVar7 = lib_div_u32_u16_rnd_sat((short)iVar1,(short)((uint)iVar1 >> 0x10),DAT_0f1e1a);
    DAT_00e42e = uVar7;
  }
  else {
    DAT_00e42e = 0;
  }
  uVar8 = DAT_00e42e;
  if (uVar8 < DAT_0f213e) {
    uVar7 = v_alt_com_tgt_u16;
    uVar7 = lib_sub_sat_u16(uVar7,DAT_0f213e);
    v_alt_com_shed_cmd = uVar7;
  }
  else {
    uVar8 = DAT_00e42e;
    if (DAT_0f213c < uVar8) {
      uVar7 = v_alt_com_tgt_u16;
      uVar7 = lib_sub_sat_u16(uVar7,DAT_0f213c);
      v_alt_com_shed_cmd = uVar7;
    }
    else {
      uVar4 = v_alt_com_tgt_u16;
      uVar7 = DAT_00e42e;
      uVar7 = lib_sub_sat_u16(uVar4,uVar7);
      v_alt_com_shed_cmd = uVar7;
    }
  }
  uVar8 = v_alt_com_shed_cmd;
  if (uVar8 < c_alt_volt_cmd_min) {
    v_alt_com_shed_cmd = c_alt_volt_cmd_min;
  }
  else {
    uVar8 = v_alt_com_shed_cmd;
    if (c_alt_volt_cmd_max < uVar8) {
      v_alt_com_shed_cmd = c_alt_volt_cmd_max;
    }
  }
  return;
}


/* ---- disassembly ----
09e7fa  mov [-r0],r9
09e7fc  mov [-r0],r8
09e7fe  mov [-r0],r7
09e800  mov [-r0],r6
09e802  sub r0,#0x2
09e804  movb [r0],0xe02c
09e808  movbz r12,0xe026
09e80c  movbz r13,0xe02b
09e810  calls 0x098ffa
09e814  mov r8,r4
09e816  mov r12,r8
09e818  mov r13,0x17f6
09e81c  mov r14,#0x400
09e820  calls 0x098b66
09e824  mov r8,r4
09e826  movbz r12,0xe02b
09e82a  mov r13,r8
09e82c  calls 0x0984de
09e830  mov r12,r4
09e832  calls 0x098fac
09e836  movb 0xe02b,RL4
09e83a  movbz r12,RL4
09e83c  movbz r13,0xe02c
09e840  calls 0x098ffa
09e844  mov r9,r4
09e846  mov r12,r9
09e848  mov r13,0x17f6
09e84c  mov r14,#0x400
09e850  calls 0x098b66
09e854  mov r9,r4
09e856  movbz r12,0xe02c
09e85a  mov r13,r9
09e85c  calls 0x0984de
09e860  mov r12,r4
09e862  calls 0x098fac
09e866  movb 0xe02c,RL4
09e86a  movb RL5,[r0]
09e86c  cmpb RL5,0xe02c
09e870  jmpr cc_NC,0x09e89c
09e872  movbz r12,RL4
09e874  movbz r13,RL5
09e876  calls 0x099064
09e87a  movbz r6,RL4
09e87c  mov r4,0x17f4
09e880  mulu r6,r4
09e882  mov r7,0xfe0c
09e886  mov r6,0xfe0e
09e88a  mov r12,r6
09e88c  mov r13,r7
09e88e  movbz r14,0x1e1a
09e892  calls 0x09888e
09e896  mov 0xe42e,r4
09e89a  jmpr cc_UC,0x09e8a0
09e89c  LAB_09e89c: mov 0xe42e,0xff1c
09e8a0  LAB_09e8a0: mov r4,0xe42e
09e8a4  cmp r4,0x213e
09e8a8  jmpr cc_NC,0x09e8bc
09e8aa  mov r12,0xe430
09e8ae  mov r13,0x213e
09e8b2  calls 0x09909e
09e8b6  mov 0xe42c,r4
09e8ba  jmpr cc_UC,0x09e8e8
09e8bc  LAB_09e8bc: mov r4,0xe42e
09e8c0  cmp r4,0x213c
09e8c4  jmpr cc_ULE,0x09e8d8
09e8c6  mov r12,0xe430
09e8ca  mov r13,0x213c
09e8ce  calls 0x09909e
09e8d2  mov 0xe42c,r4
09e8d6  jmpr cc_UC,0x09e8e8
09e8d8  LAB_09e8d8: mov r12,0xe430
09e8dc  mov r13,0xe42e
09e8e0  calls 0x09909e
09e8e4  mov 0xe42c,r4
09e8e8  LAB_09e8e8: mov r4,0xe42c
09e8ec  cmp r4,0x2142
09e8f0  jmpr cc_NC,0x09e8fc
09e8f2  mov r5,0x2142
09e8f6  mov 0xe42c,r5
09e8fa  jmpr cc_UC,0x09e90e
09e8fc  LAB_09e8fc: mov r4,0xe42c
09e900  cmp r4,0x2140
09e904  jmpr cc_ULE,0x09e90e
09e906  mov r5,0x2140
09e90a  mov 0xe42c,r5
09e90e  LAB_09e90e: add r0,#0x2
09e910  mov r6,[r0+]
09e912  mov r7,[r0+]
09e914  mov r8,[r0+]
09e916  mov r9,[r0+]
09e918  rets
*/

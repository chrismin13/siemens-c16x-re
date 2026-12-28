// ac_pressure_sensor @ 0aeff6  (184 bytes)

/* A/C pressure sensor every 10 ms (task 0x4E, only with A/C 0xFD74.11 and pressure sensor 0xFD76.6
   fitted): 0xC74D = straight line from ADC 13 to 243 (cal 0x703E5, 0x703E3; ADC 0xF996 / 4) to 5 to
   170 (cal 0x700E2, 0x700E1). ADC below 3 (cal 0x703E6) is fault 0x14 symptom 3, above 250 (cal
   0x703E4) symptom 1; while the fault is active 0xC74D = 0 (0af098). The fault is only reported
   with 0xFD74.6 */

void ac_pressure_sensor(void)

{
  ushort uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  
  uVar3 = 0;
  if ((DAT_00fd74 & 0x800) == 0) {
    v_ac_pressure = 0;
  }
  else if ((DAT_00fd76 & 0x40) != 0) {
    uVar1 = (DAT_00f996 & 0x3ff) >> 2;
    DAT_00c74e = (byte)uVar1;
    if (DAT_00c74e < c_ac_p_adc_flt_lo) {
      uVar3 = 3;
    }
    else if (c_ac_p_adc_flt_hi < DAT_00c74e) {
      uVar3 = 1;
    }
    else if (DAT_00c74e < c_ac_p_adc_lo) {
      v_ac_pressure = c_ac_p_val_lo;
    }
    else if (c_ac_p_adc_hi < DAT_00c74e) {
      v_ac_pressure = c_ac_p_val_hi;
    }
    else {
      uVar2 = lib_muldiv_u16_rnd_sat
                        (uVar1 - c_ac_p_adc_lo,(ushort)c_ac_p_val_hi - (ushort)c_ac_p_val_lo,
                         (ushort)c_ac_p_adc_hi - (ushort)c_ac_p_adc_lo);
      v_ac_pressure = lib_add_sat_u8(uVar2,c_ac_p_val_lo);
    }
    if ((DAT_00fd74 & 0x40) == 0) {
      uVar3 = 0;
    }
    obd_fault_report_deb(0x14,uVar3);
    uVar1 = DAT_00fda0 & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
    if ((DAT_00fda0 & 0x10) != 0x10) {
      DAT_00fda0 = uVar1;
      return;
    }
    v_ac_pressure = 0;
    DAT_00fda0 = uVar1;
    return;
  }
  obd_dtc_clear(0x14);
  return;
}


/* ---- disassembly ----
0aeff6  mov [-r0],r6
0aeff8  movb RL6,#0x0
0aeffa  jnb 0xfd74.0xb,0x0af09e
0aeffe  jnb 0xfd76.0x6,0x0af0a2
0af002  mov r12,0xf996
0af006  and r12,#0x3ff
0af00a  shr r12,#0x2
0af00c  mov r1,r12
0af00e  movb 0xc74e,RL1
0af012  cmpb RL1,0x3e6
0af016  jmpr cc_NC,0x0af01c
0af018  movb RL6,#0x3
0af01a  jmpr cc_UC,0x0af082
0af01c  LAB_0af01c: movb RL1,0xc74e
0af020  cmpb RL1,0x3e4
0af024  jmpr cc_ULE,0x0af02a
0af026  movb RL6,#0x1
0af028  jmpr cc_UC,0x0af082
0af02a  LAB_0af02a: movb RL1,0xc74e
0af02e  cmpb RL1,0x3e5
0af032  jmpr cc_NC,0x0af03e
0af034  movb RL2,0xe2
0af038  movb 0xc74d,RL2
0af03c  jmpr cc_UC,0x0af082
0af03e  LAB_0af03e: movb RL1,0xc74e
0af042  cmpb RL1,0x3e3
0af046  jmpr cc_ULE,0x0af052
0af048  movb RL2,0xe1
0af04c  movb 0xc74d,RL2
0af050  jmpr cc_UC,0x0af082
0af052  LAB_0af052: movbz r12,0xc74e
0af056  movbz r13,0x3e5
0af05a  sub r12,r13
0af05c  movbz r13,0xe1
0af060  movbz r14,0xe2
0af064  sub r13,r14
0af066  movbz r14,0x3e3
0af06a  movbz r15,0x3e5
0af06e  sub r14,r15
0af070  calls 0x0a461a
0af074  mov r12,r4
0af076  movbz r13,0xe2
0af07a  calls 0x0a42ce
0af07e  movb 0xc74d,RL4
0af082  LAB_0af082: jb 0xfd74.0x6,0x0af088
0af086  movb RL6,#0x0
0af088  LAB_0af088: mov r12,#0x14
0af08c  movbz r13,RL6
0af08e  calls 0x0b6b68
0af092  bmov 0xfda0.0x4,0xfd9c.0x1
0af096  jmpr cc_NN,0x0af0aa
0af098  movb 0xc74d,0xff1c
0af09c  jmpr cc_UC,0x0af0aa
0af09e  LAB_0af09e: movb 0xc74d,0xff1c
0af0a2  LAB_0af0a2: mov r12,#0x14
0af0a6  calls 0x0b75cc
0af0aa  LAB_0af0aa: mov r6,[r0+]
0af0ac  rets
*/

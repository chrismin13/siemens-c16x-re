// tq_alt_load_calc_10ms @ 0d7878  (154 bytes)

/* 10 ms (task 0x30 0d2940) Smart Charge alternator torque load lookup: selects 8x6 u16 RPM x
   field-duty map 93a3c/93a48/93a54 (0xF632E/8E/EE) by alt type 0xE38C + offset 0xE414 -> 0xD338 &
   negative drag 0xD336 */

void tq_alt_load_calc_10ms(void)

{
  short sVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  char cVar4;
  undefined2 uVar5;
  ushort uVar6;
  undefined2 unaff_r9;
  
  uVar6 = v_tq_flags_a;
  if ((uVar6 & 8) != 0) {
    cVar4 = DAT_00e38c;
    if (cVar4 == '\0') {
      uVar3 = v_alt_ref_rpm_u8;
      uVar2 = v_alt_mon_duty_filt;
      unaff_r9 = lib_map2d_u16_x8y8(0x7a3c,uVar3,uVar2);
    }
    else {
      cVar4 = DAT_00e38c;
      if (cVar4 == '\x01') {
        uVar3 = v_alt_ref_rpm_u8;
        uVar2 = v_alt_mon_duty_filt;
        unaff_r9 = lib_map2d_u16_x8y8(0x7a48,uVar3,uVar2);
      }
      else {
        cVar4 = DAT_00e38c;
        if (cVar4 == '\x02') {
          uVar3 = v_alt_ref_rpm_u8;
          uVar2 = v_alt_mon_duty_filt;
          unaff_r9 = lib_map2d_u16_x8y8(0x7a54,uVar3,uVar2);
        }
      }
    }
    uVar5 = v_alt_tq_duty_ofs;
    uVar6 = lib_add_u16_s16_sat_u16(unaff_r9,uVar5);
    if (uVar6 < 0x7fff) {
      v_tq_alt_load_pos = uVar6;
    }
    else {
      v_tq_alt_load_pos = 0x7fff;
    }
  }
  uVar6 = v_tq_flags_a;
  if ((uVar6 & 0x10) != 0) {
    cVar4 = DAT_00e340;
    if (cVar4 == '\0') {
      sVar1 = v_tq_alt_load_pos;
      v_tq_alt_load_neg = -sVar1;
    }
    else {
      v_tq_alt_load_neg = 0;
    }
  }
  return;
}


/* ---- disassembly ----
0d7878  mov [-r0],r9
0d787a  jnb 0xfd80.0x3,0x0d78f2
0d787e  movb RL4,0xe38c
0d7882  cmpb RL4,#0x0
0d7884  jmpr cc_NE,0x0d789a
0d7886  mov r12,#0x7a3c
0d788a  movbz r13,0xe028
0d788e  movbz r14,0xe027
0d7892  calls 0x097e3e
0d7896  mov r9,r4
0d7898  jmpr cc_UC,0x0d78d0
0d789a  LAB_0d789a: movb RL4,0xe38c
0d789e  cmpb RL4,#0x1
0d78a0  jmpr cc_NE,0x0d78b6
0d78a2  mov r12,#0x7a48
0d78a6  movbz r13,0xe028
0d78aa  movbz r14,0xe027
0d78ae  calls 0x097e3e
0d78b2  mov r9,r4
0d78b4  jmpr cc_UC,0x0d78d0
0d78b6  LAB_0d78b6: movb RL4,0xe38c
0d78ba  cmpb RL4,#0x2
0d78bc  jmpr cc_NE,0x0d78d0
0d78be  mov r12,#0x7a54
0d78c2  movbz r13,0xe028
0d78c6  movbz r14,0xe027
0d78ca  calls 0x097e3e
0d78ce  mov r9,r4
0d78d0  LAB_0d78d0: mov r12,r9
0d78d2  mov r13,0xe414
0d78d6  calls 0x0984de
0d78da  mov r9,r4
0d78dc  cmp r9,#0x7fff
0d78e0  jmpr cc_C,0x0d78ec
0d78e2  mov r4,#0x7fff
0d78e6  mov 0xd338,r4
0d78ea  jmpr cc_UC,0x0d78f2
0d78ec  LAB_0d78ec: mov r4,r9
0d78ee  mov 0xd338,r4
0d78f2  LAB_0d78f2: jnb 0xfd80.0x4,0x0d790e
0d78f6  movb RL4,0xe340
0d78fa  cmpb RL4,#0x0
0d78fc  jmpr cc_NE,0x0d790a
0d78fe  mov r4,#0x0
0d7900  sub r4,0xd338
0d7904  mov 0xd336,r4
0d7908  jmpr cc_UC,0x0d790e
0d790a  LAB_0d790a: mov 0xd336,0xff1c
0d790e  LAB_0d790e: mov r9,[r0+]
0d7910  rets
*/

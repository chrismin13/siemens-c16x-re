// sens_pedal_diag @ 0ce0b4  (292 bytes)

/* task 0x40 (10 ms via timer 9): checks pedal 1/2 ADC range (0x39/0x3B P2120/P2125) and |P1-2*P2|
   vs map 0x92066 (0x3A); sets 0xFD66.1 if both failed */

void sens_pedal_diag(void)

{
  bool bVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  ushort uVar4;
  ushort uVar5;
  
  bVar1 = false;
  if ((DAT_00fda4 & 0x200) == 0) {
    uVar4 = lib_sub_sat_u8(c_ped1_min_u8,c_ped_diag_tol);
    if (v_pedal1_adc < (uVar4 & 0xff) * 4) {
      uVar3 = 2;
LAB_0ce0ee:
      bVar1 = true;
    }
    else {
      uVar4 = lib_add_sat_u8(c_ped1_max_u8,c_ped_diag_tol);
      if ((uVar4 & 0xff) * 4 < v_pedal1_adc) {
        uVar3 = 1;
        goto LAB_0ce0ee;
      }
      uVar3 = 0;
    }
    obd_fault_report_deb(0x39,uVar3);
    DAT_00fda4 = DAT_00fda4 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
  }
  if ((DAT_00fda4 & 0x800) == 0) {
    uVar4 = lib_sub_sat_u8(c_ped2_min_u8,c_ped_diag_tol);
    if (v_pedal2_adc < (uVar4 & 0xff) * 4) {
      uVar3 = 2;
LAB_0ce13c:
      bVar1 = true;
    }
    else {
      uVar4 = lib_add_sat_u8(c_ped2_max_u8,c_ped_diag_tol);
      if ((uVar4 & 0xff) * 4 < v_pedal2_adc) {
        uVar3 = 1;
        goto LAB_0ce13c;
      }
      uVar3 = 0;
    }
    obd_fault_report_deb(0x3b,uVar3);
    DAT_00fda4 = DAT_00fda4 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  }
  if (((v_eng_flags & 1) == 0) && ((DAT_00fda4 & 0x400) != 0)) {
    v_ped_start_cat_flags = v_ped_start_cat_flags | 4;
    goto LAB_0ce1c2;
  }
  if (((bVar1) || ((DAT_00fda4 & 0x200) != 0)) || ((DAT_00fda4 & 0x800) != 0)) {
LAB_0ce1ac:
    uVar2 = 0;
  }
  else {
    v_ped_adc_min = v_pedal1_adc;
    if (v_pedal2_adc * 2 <= v_pedal1_adc) {
      v_ped_adc_min = v_pedal2_adc << 1;
    }
    uVar4 = lib_absdiff_u16(v_pedal1_adc,v_pedal2_adc << 1);
    uVar5 = lib_map1d_u16_x16(0xa066,v_ped_adc_min);
    if (uVar4 <= uVar5) {
      v_ped_start_cat_flags = v_ped_start_cat_flags & 0xfffb;
      goto LAB_0ce1ac;
    }
    uVar2 = 4;
    v_ped_start_cat_flags = v_ped_start_cat_flags | 4;
  }
  obd_fault_report_deb(0x3a,uVar2);
  DAT_00fda4 = DAT_00fda4 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
LAB_0ce1c2:
  if (((DAT_00fda4 & 0x200) == 0) || ((DAT_00fda4 & 0x800) == 0)) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  v_ped_start_cat_flags = v_ped_start_cat_flags & 0xfffd | ((PSW & 0x40) >> 6) << 1;
  return;
}


/* ---- disassembly ----
0ce0b4  mov [-r0],r8
0ce0b6  mov r8,#0x0
0ce0b8  jb 0xfda4.0x9,0x0ce106
0ce0bc  movbz r12,0x3f4
0ce0c0  movbz r13,0x3f3
0ce0c4  calls 0x0a4e94
0ce0c8  movbz r12,RL4
0ce0ca  shl r12,#0x2
0ce0cc  cmp r12,0xe43e
0ce0d0  jmpr cc_ULE,0x0ce0d6
0ce0d2  movb RL1,#0x2
0ce0d4  jmpr cc_UC,0x0ce0ee
0ce0d6  LAB_0ce0d6: movbz r12,0x3f1
0ce0da  movbz r13,0x3f3
0ce0de  calls 0x0a42ce
0ce0e2  movbz r12,RL4
0ce0e4  shl r12,#0x2
0ce0e6  cmp r12,0xe43e
0ce0ea  jmpr cc_NC,0x0ce0f2
0ce0ec  movb RL1,#0x1
0ce0ee  LAB_0ce0ee: mov r8,#0x1
0ce0f0  jmpr cc_UC,0x0ce0f4
0ce0f2  LAB_0ce0f2: movb RL1,#0x0
0ce0f4  LAB_0ce0f4: mov [-r0],r1
0ce0f6  mov r12,#0x39
0ce0fa  mov r1,[r0+]
0ce0fc  movbz r13,RL1
0ce0fe  calls 0x0b6b68
0ce102  bmov 0xfda4.0x9,0xfd9c.0x1
0ce106  LAB_0ce106: jb 0xfda4.0xb,0x0ce154
0ce10a  movbz r12,0x3f5
0ce10e  movbz r13,0x3f3
0ce112  calls 0x0a4e94
0ce116  movbz r12,RL4
0ce118  shl r12,#0x2
0ce11a  cmp r12,0xe440
0ce11e  jmpr cc_ULE,0x0ce124
0ce120  movb RL1,#0x2
0ce122  jmpr cc_UC,0x0ce13c
0ce124  LAB_0ce124: movbz r12,0x3f2
0ce128  movbz r13,0x3f3
0ce12c  calls 0x0a42ce
0ce130  movbz r12,RL4
0ce132  shl r12,#0x2
0ce134  cmp r12,0xe440
0ce138  jmpr cc_NC,0x0ce140
0ce13a  movb RL1,#0x1
0ce13c  LAB_0ce13c: mov r8,#0x1
0ce13e  jmpr cc_UC,0x0ce142
0ce140  LAB_0ce140: movb RL1,#0x0
0ce142  LAB_0ce142: mov [-r0],r1
0ce144  mov r12,#0x3b
0ce148  mov r1,[r0+]
0ce14a  movbz r13,RL1
0ce14c  calls 0x0b6b68
0ce150  bmov 0xfda4.0xb,0xfd9c.0x1
0ce154  LAB_0ce154: jb 0xfdbe.0x0,0x0ce15c
0ce158  jb 0xfda4.0xa,0x0ce1c0
0ce15c  LAB_0ce15c: cmp r8,#0x0
0ce15e  jmpr cc_NE,0x0ce1ac
0ce160  jb 0xfda4.0x9,0x0ce1ac
0ce164  jb 0xfda4.0xb,0x0ce1ac
0ce168  mov r8,0xe440
0ce16c  shl r8,#0x1
0ce16e  cmp r8,0xe43e
0ce172  jmpr cc_ULE,0x0ce17a
0ce174  mov r8,0xe43e
0ce178  jmpr cc_UC,0x0ce180
0ce17a  LAB_0ce17a: mov r8,0xe440
0ce17e  shl r8,#0x1
0ce180  LAB_0ce180: mov 0xd77c,r8
0ce184  mov r12,0xe43e
0ce188  mov r13,0xe440
0ce18c  shl r13,#0x1
0ce18e  calls 0x0a4ea8
0ce192  mov r8,r4
0ce194  mov r12,#0xa066
0ce198  mov r13,0xd77c
0ce19c  calls 0x0a363a
0ce1a0  cmp r8,r4
0ce1a2  jmpr cc_ULE,0x0ce1aa
0ce1a4  movb RL1,#0x4
0ce1a6  bset 0xfd66.0x2
0ce1a8  jmpr cc_UC,0x0ce1ae
0ce1aa  LAB_0ce1aa: bclr 0xfd66.0x2
0ce1ac  LAB_0ce1ac: movb RL1,#0x0
0ce1ae  LAB_0ce1ae: mov r12,#0x3a
0ce1b2  mov r8,r1
0ce1b4  movbz r13,RL1
0ce1b6  calls 0x0b6b68
0ce1ba  bmov 0xfda4.0xa,0xfd9c.0x1
0ce1be  jmpr cc_UC,0x0ce1c2
0ce1c0  LAB_0ce1c0: bset 0xfd66.0x2
0ce1c2  LAB_0ce1c2: jnb 0xfda4.0x9,0x0ce1ce
0ce1c6  jnb 0xfda4.0xb,0x0ce1ce
0ce1ca  bset 0xff10.0x6
0ce1cc  jmpr cc_UC,0x0ce1d0
0ce1ce  LAB_0ce1ce: bclr 0xff10.0x6
0ce1d0  LAB_0ce1d0: bmov 0xfd66.0x1,0xff10.0x6
0ce1d4  mov r8,[r0+]
0ce1d6  rets
*/

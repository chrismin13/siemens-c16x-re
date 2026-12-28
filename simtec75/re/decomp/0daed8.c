// obd_outdiag_task @ 0daed8  (948 bytes)

/* Every 200 ms (task 0x3B): the round of checks on the ECU's outputs (injectors, pump, relays,
   heaters, fans) and its own memory (0dbbac). After each start (FD80.13) it restarts them all.
   Faults count only when CC0F has run out: 2 passes of waiting while cranking or with bad battery
   voltage, 1 or 5 after the main relay check (id 0x2A, P0685). Then runs 0da6cc, 0da954, 0dace2,
   0da74a and the starter check 0ce1d8 */

void obd_outdiag_task(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  undefined1 uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  
  if ((v_pwr_flags & 0x8000) == 0) {
    obd_starter_relay_diag();
    obd_spi_chip_diag();
  }
  if ((v_eng_fc_flags & 0x2000) != 0) {
    v_eng_fc_flags = v_eng_fc_flags & 0xdfff;
    obd_fault_report_deb(0x2a,0);
    DAT_00fda2 = DAT_00fda2 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
    DAT_00f970 = 0;
    DAT_00f968 = 0;
    DAT_00f96c = 0;
    v_odrvA_diag01 = 0;
    v_odrvA_diag00 = 0;
    v_odrvA_diag10 = 0;
    DAT_00e75c = 0;
    DAT_00e758 = 0;
    DAT_00e75a = 0;
    DAT_00e75e = 0;
    DAT_00e760 = 0;
    DAT_00e762 = 0;
    v_crk_flags3 = v_crk_flags3 & 0xffcf;
    DAT_00cc19 = 0;
    DAT_00cc1a = 0;
    DAT_00cc11 = 0x14;
    obd_fuel_pump_diag();
    obd_outputs_diag_a();
    obd_outputs_diag_b();
    obd_injector_diag();
    cool_fan_faults_heal();
    goto LAB_0db1be;
  }
  if (v_outdiag_div != '\0') {
    v_outdiag_div = v_outdiag_div + -1;
  }
  if ((((v_eng_flags & 2) != 0) || ((v_pwr_flags & 0x4000) == 0)) || ((v_pwr_flags & 0x8000) != 0))
  {
    DAT_00f970 = 0;
    DAT_00f968 = 0;
    DAT_00f96c = 0;
    v_odrvA_diag01 = 0;
    v_odrvA_diag00 = 0;
    v_odrvA_diag10 = 0;
    DAT_00e75c = 0;
    DAT_00e758 = 0;
    DAT_00e75a = 0;
    DAT_00e75e = 0;
    DAT_00e760 = 0;
    DAT_00e762 = 0;
    v_crk_flags3 = v_crk_flags3 & 0xffcf;
    DAT_00cc19 = 0;
    DAT_00cc1a = 0;
    v_outdiag_div = '\x02';
    goto LAB_0db1be;
  }
  if ((((v_eng_flags & 0x40) == 0) && (DAT_00cdc8 == '\0')) &&
     (((DAT_00c812 != '\0' && ((v_eng_flags & 1) != 0)) ||
      (((v_eng_flags & 1) == 0 ||
       (uVar8 = obd_fault_get_entry_ptr(0x2a), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ))))) {
    if ((v_odrvA_diag01 & v_odrvA_diag00 & 8) == 0) {
      if ((v_odrvA_diag01 & 8) == 0) {
        if ((((v_odrvA_diag00 | v_odrvA_diag10) & 8) != 0) || (((DAT_00e760 | DAT_00e75e) & 8) != 0)
           ) {
          uVar6 = 3;
          goto LAB_0daf7a;
        }
        uVar6 = 0;
      }
      else {
        uVar6 = 1;
LAB_0daf7a:
        v_outdiag_div = '\x05';
      }
      obd_fault_report_deb(0x2a,uVar6);
      DAT_00fda2 = DAT_00fda2 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
    }
    else {
      v_outdiag_div = '\x01';
    }
  }
  else {
    DAT_00cdc8 = '\0';
  }
  uVar5 = DAT_00f970;
  uVar4 = DAT_00f96c;
  uVar3 = DAT_00f968;
  uVar8 = v_odrvA_diag10;
  uVar10 = v_odrvA_diag00;
  uVar9 = v_odrvA_diag01;
  if ((v_outdiag_div == '\0') &&
     ((((DAT_00c812 != '\0' && ((v_eng_flags & 1) != 0)) || ((v_eng_flags & 1) == 0)) ||
      ((v_eng_fc_flags & 0x1000) != 0)))) {
    uVar1 = v_crk_flags3 & 0x20;
    uVar2 = v_crk_flags3 & 0x10;
    DAT_00f970 = DAT_00f970 & DAT_00e75c;
    DAT_00f968 = DAT_00f968 & DAT_00e758;
    DAT_00f96c = DAT_00f96c & DAT_00e75a;
    v_odrvA_diag10 = v_odrvA_diag10 & DAT_00e75e;
    v_odrvA_diag01 = v_odrvA_diag01 & DAT_00e762;
    v_odrvA_diag00 = v_odrvA_diag00 & DAT_00e760;
    if (DAT_00cc1a == '\0') {
      v_crk_flags3 = v_crk_flags3 & 0xffef;
    }
    else {
      v_crk_flags3 = v_crk_flags3 | 0x10;
    }
    if (DAT_00cc19 == '\0') {
      v_crk_flags3 = v_crk_flags3 & 0xffdf;
    }
    else {
      v_crk_flags3 = v_crk_flags3 | 0x20;
    }
    if (DAT_00cdc8 == '\0') {
      obd_outputs_diag_a();
      uVar7 = obd_fault_get_entry_ptr(0x2b);
      if (((*(char *)((uint3)(uVar7 & 0x3fff) + 0x70000) == '\0') && ((DAT_00fd82 & 0x80) != 0)) ||
         (((v_eng_fc_flags & 0x1000) != 0 || ((v_eng_flags & 0x40) != 0)))) {
        obd_injector_diag();
      }
      else {
        uVar8 = uVar8 & 0xaaff;
        uVar10 = uVar10 & 0xaaff;
        uVar9 = uVar9 & 0xaaff;
      }
    }
    else {
      DAT_00cdc8 = '\0';
    }
    if (DAT_00cdfd == '\0') {
      obd_outputs_diag_b();
      DAT_00fd82 = DAT_00fd82 & 0xff7f | ((v_out_cmd_flags & 0x4000) >> 0xe) << 7;
    }
    else {
      DAT_00cdfd = '\0';
    }
    obd_fuel_pump_diag();
    DAT_00f968 = 0;
    DAT_00f96c = 0;
    DAT_00f970 = 0;
    v_odrvA_diag01 = 0;
    v_odrvA_diag00 = 0;
    v_odrvA_diag10 = 0;
    v_crk_flags3 = v_crk_flags3 & 0xffcf;
    DAT_00e75c = uVar5;
    DAT_00e75a = uVar4;
    DAT_00e758 = uVar3;
    DAT_00cc19 = (char)(uVar1 >> 5);
    DAT_00cc1a = (char)(uVar2 >> 4);
    DAT_00e75e = uVar8;
    DAT_00e760 = uVar10;
    DAT_00e762 = uVar9;
  }
  else {
    DAT_00f968 = 0;
    DAT_00f96c = 0;
    DAT_00f970 = 0;
    v_odrvA_diag01 = 0;
    v_odrvA_diag00 = 0;
    v_odrvA_diag10 = 0;
    DAT_00e75c = 0;
    DAT_00e758 = 0;
    DAT_00e75a = 0;
    DAT_00e75e = 0;
    DAT_00e760 = 0;
    DAT_00e762 = 0;
    v_crk_flags3 = v_crk_flags3 & 0xffcf;
    DAT_00cc19 = 0;
    DAT_00cc1a = 0;
  }
LAB_0db1be:
  if (((DAT_00c812 != '\0') && ((v_eng_flags & 1) != 0)) || ((v_eng_flags & 1) == 0)) {
    if (((DAT_00fdcc & 0x2000) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x2e), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvA_toggle = v_odrvA_toggle | 0x2000;
    }
    if (((DAT_00fdd2 & 0x40) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x2d), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvB_toggle = v_odrvB_toggle | 0x40;
    }
    if (((DAT_00fdd2 & 0x200) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x35), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvB_toggle = v_odrvB_toggle | 0x200;
    }
    if (((DAT_00fdd2 & 0x2000) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x30), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvB_toggle = v_odrvB_toggle | 0x2000;
    }
    if (((DAT_00fdd2 & 0x10) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x33), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvB_toggle = v_odrvB_toggle | 0x10;
    }
    if (((DAT_00fdcc & 8) != 0) &&
       (uVar8 = obd_fault_get_entry_ptr(0x37), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ) {
      v_odrvA_toggle = v_odrvA_toggle | 8;
    }
    if (((((DAT_00fd76 & 0x200) == 0) && ((v_eng_flags & 0x40) == 0)) && ((DAT_00fdcc & 0x800) != 0)
        ) && (uVar8 = obd_fault_get_entry_ptr(0x2c),
             *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')) {
      v_odrvA_toggle = v_odrvA_toggle | 0x800;
    }
  }
  if ((((DAT_00c812 != '\0') && ((v_eng_flags & 1) != 0)) ||
      (((v_eng_flags & 1) == 0 ||
       (uVar8 = obd_fault_get_entry_ptr(0x2a), *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')
       ))) && (((DAT_00fdcc & 0x200) != 0 &&
               (uVar8 = obd_fault_get_entry_ptr(0x2a),
               *(char *)((uint3)(uVar8 & 0x3fff) + 0x70000) != '\0')))) {
    v_odrvA_toggle = v_odrvA_toggle | 0x200;
  }
  v_pwr_flags = v_pwr_flags & 0x7fff;
  return;
}


/* ---- disassembly ----
0daed8  mov [-r0],r9
0daeda  mov [-r0],r8
0daedc  mov [-r0],r7
0daede  mov [-r0],r6
0daee0  sub r0,#0x6
0daee2  jb 0xfd8a.0xf,0x0daeee
0daee6  calls 0x0ce1d8
0daeea  calls 0x0dbbac
0daeee  LAB_0daeee: jnb 0xfd80.0xd,0x0daef6
0daef2  jmpa cc_UC,0x0db156
0daef6  LAB_0daef6: movb RL6,0xcc0f
0daefa  jmpr cc_EQ,0x0daf00
0daefc  addb 0xcc0f,0xff1e
0daf00  LAB_0daf00: jnb 0xfdbe.0x1,0x0daf08
0daf04  jmpa cc_UC,0x0db112
0daf08  LAB_0daf08: jb 0xfd8a.0xe,0x0daf10
0daf0c  jmpa cc_UC,0x0db112
0daf10  LAB_0daf10: jnb 0xfd8a.0xf,0x0daf18
0daf14  jmpa cc_UC,0x0db112
0daf18  LAB_0daf18: jb 0xfdbe.0x6,0x0daf96
0daf1c  movb RL6,0xcdc8
0daf20  cmpb RL6,#0x0
0daf22  jmpa cc_NE,0x0daf96
0daf26  movb RL6,0xc812
0daf2a  jmpr cc_EQ,0x0daf30
0daf2c  jb 0xfdbe.0x0,0x0daf40
0daf30  LAB_0daf30: jnb 0xfdbe.0x0,0x0daf40
0daf34  mov r12,#0x2a
0daf38  calls 0x0b7484
0daf3c  movb RL6,[r4]
0daf3e  jmpr cc_EQ,0x0daf96
0daf40  LAB_0daf40: mov r8,0xf914
0daf44  and r8,0xf918
0daf48  jnb r8.0x3,0x0daf54
0daf4c  movb RL6,#0x1
0daf4e  movb 0xcc0f,RL6
0daf52  jmpr cc_UC,0x0daf9a
0daf54  LAB_0daf54: mov r8,0xf914
0daf58  jnb r8.0x3,0x0daf60
0daf5c  movb RL1,#0x1
0daf5e  jmpr cc_UC,0x0daf7a
0daf60  LAB_0daf60: mov r8,0xf918
0daf64  or r8,0xf91c
0daf68  jb r8.0x3,0x0daf78
0daf6c  mov r8,0xe760
0daf70  or r8,0xe75e
0daf74  jnb r8.0x3,0x0daf82
0daf78  LAB_0daf78: movb RL1,#0x3
0daf7a  LAB_0daf7a: movb RL6,#0x5
0daf7c  movb 0xcc0f,RL6
0daf80  jmpr cc_UC,0x0daf84
0daf82  LAB_0daf82: movb RL1,#0x0
0daf84  LAB_0daf84: mov r12,#0x2a
0daf88  mov r8,r1
0daf8a  movbz r13,RL1
0daf8c  calls 0x0b6b68
0daf90  bmov 0xfda2.0xa,0xfd9c.0x1
0daf94  jmpr cc_UC,0x0daf9a
0daf96  LAB_0daf96: movb 0xcdc8,0xff1c
0daf9a  LAB_0daf9a: movb RL6,0xcc0f
0daf9e  jmpa cc_NE,0x0db0d2
0dafa2  movb RL7,0xc812
0dafa6  jmpr cc_EQ,0x0dafac
0dafa8  jb 0xfdbe.0x0,0x0dafb8
0dafac  LAB_0dafac: jnb 0xfdbe.0x0,0x0dafb8
0dafb0  jb 0xfd80.0xc,0x0dafb8
0dafb4  jmpa cc_UC,0x0db0d2
0dafb8  LAB_0dafb8: mov [r0],0xf970
0dafbc  mov r8,0xf96c
0dafc0  mov [r0+#0x4],r8
0dafc4  mov r7,0xf968
0dafc8  mov r8,0xf91c
0dafcc  mov r9,0xf918
0dafd0  mov r6,0xf914
0dafd4  movb RL1,#0x0
0dafd6  bmov r1.0x0,0xfd90.0x5
0dafda  movb [r0+#0x3],RL1
0dafde  movb RL2,#0x0
0dafe0  bmov r2.0x0,0xfd90.0x4
0dafe4  movb [r0+#0x2],RL2
0dafe8  mov r12,0xe75c
0dafec  and 0xf970,r12
0daff0  mov r13,0xe758
0daff4  and 0xf968,r13
0daff8  mov r14,0xe75a
0daffc  and 0xf96c,r14
0db000  mov r15,0xe75e
0db004  and 0xf91c,r15
0db008  mov r3,0xe762
0db00c  and 0xf914,r3
0db010  mov r4,0xe760
0db014  and 0xf918,r4
0db018  movb RL5,0xcc1a
0db01c  jmpr cc_EQ,0x0db022
0db01e  bset 0xfd90.0x4
0db020  jmpr cc_UC,0x0db024
0db022  LAB_0db022: bclr 0xfd90.0x4
0db024  LAB_0db024: movb RL1,0xcc19
0db028  jmpr cc_EQ,0x0db02e
0db02a  bset 0xfd90.0x5
0db02c  jmpr cc_UC,0x0db030
0db02e  LAB_0db02e: bclr 0xfd90.0x5
0db030  LAB_0db030: movb RL1,0xcdc8
0db034  cmpb RL1,#0x0
0db036  jmpr cc_NE,0x0db068
0db038  calls 0x0da954
0db03c  mov r12,#0x2b
0db040  calls 0x0b7484
0db044  movb RL1,[r4]
0db046  jmpr cc_NE,0x0db04c
0db048  jb 0xfd82.0x7,0x0db054
0db04c  LAB_0db04c: jb 0xfd80.0xc,0x0db054
0db050  jnb 0xfdbe.0x6,0x0db05a
0db054  LAB_0db054: calls 0x0da74a
0db058  jmpr cc_UC,0x0db06c
0db05a  LAB_0db05a: and r8,#0xaaff
0db05e  and r9,#0xaaff
0db062  and r6,#0xaaff
0db066  jmpr cc_UC,0x0db06c
0db068  LAB_0db068: movb 0xcdc8,0xff1c
0db06c  LAB_0db06c: movb RL1,0xcdfd
0db070  cmpb RL1,#0x0
0db072  jmpr cc_NE,0x0db07e
0db074  calls 0x0dace2
0db078  bmov 0xfd82.0x7,0xfde8.0xe
0db07c  jmpr cc_UC,0x0db082
0db07e  LAB_0db07e: movb 0xcdfd,0xff1c
0db082  LAB_0db082: calls 0x0da6cc
0db086  mov 0xf968,0xff1c
0db08a  mov 0xf96c,0xff1c
0db08e  mov 0xf970,0xff1c
0db092  mov 0xf914,0xff1c
0db096  mov 0xf918,0xff1c
0db09a  mov 0xf91c,0xff1c
0db09e  bclr 0xfd90.0x5
0db0a0  bclr 0xfd90.0x4
0db0a2  mov 0xe75c,[r0]
0db0a6  mov r12,[r0+#0x4]
0db0aa  mov 0xe75a,r12
0db0ae  mov 0xe758,r7
0db0b2  mov 0xe75e,r8
0db0b6  mov 0xe760,r9
0db0ba  mov 0xe762,r6
0db0be  movb RL1,[r0+#0x3]
0db0c2  movb 0xcc19,RL1
0db0c6  movb RL2,[r0+#0x2]
0db0ca  movb 0xcc1a,RL2
0db0ce  jmpa cc_UC,0x0db1be
0db0d2  LAB_0db0d2: mov 0xf968,0xff1c
0db0d6  mov 0xf96c,0xff1c
0db0da  mov 0xf970,0xff1c
0db0de  mov 0xf914,0xff1c
0db0e2  mov 0xf918,0xff1c
0db0e6  mov 0xf91c,0xff1c
0db0ea  mov 0xe75c,0xff1c
0db0ee  mov 0xe758,0xff1c
0db0f2  mov 0xe75a,0xff1c
0db0f6  mov 0xe75e,0xff1c
0db0fa  mov 0xe760,0xff1c
0db0fe  mov 0xe762,0xff1c
0db102  bclr 0xfd90.0x5
0db104  bclr 0xfd90.0x4
0db106  movb 0xcc19,0xff1c
0db10a  movb 0xcc1a,0xff1c
0db10e  jmpa cc_UC,0x0db1be
0db112  LAB_0db112: mov 0xf970,0xff1c
0db116  mov 0xf968,0xff1c
0db11a  mov 0xf96c,0xff1c
0db11e  mov 0xf914,0xff1c
0db122  mov 0xf918,0xff1c
0db126  mov 0xf91c,0xff1c
0db12a  mov 0xe75c,0xff1c
0db12e  mov 0xe758,0xff1c
0db132  mov 0xe75a,0xff1c
0db136  mov 0xe75e,0xff1c
0db13a  mov 0xe760,0xff1c
0db13e  mov 0xe762,0xff1c
0db142  bclr 0xfd90.0x5
0db144  bclr 0xfd90.0x4
0db146  movb 0xcc19,0xff1c
0db14a  movb 0xcc1a,0xff1c
0db14e  movb RL6,#0x2
0db150  movb 0xcc0f,RL6
0db154  jmpr cc_UC,0x0db1be
0db156  LAB_0db156: bclr 0xfd80.0xd
0db158  mov r12,#0x2a
0db15c  mov r13,#0x0
0db15e  calls 0x0b6b68
0db162  bmov 0xfda2.0xa,0xfd9c.0x1
0db166  mov 0xf970,0xff1c
0db16a  mov 0xf968,0xff1c
0db16e  mov 0xf96c,0xff1c
0db172  mov 0xf914,0xff1c
0db176  mov 0xf918,0xff1c
0db17a  mov 0xf91c,0xff1c
0db17e  mov 0xe75c,0xff1c
0db182  mov 0xe758,0xff1c
0db186  mov 0xe75a,0xff1c
0db18a  mov 0xe75e,0xff1c
0db18e  mov 0xe760,0xff1c
0db192  mov 0xe762,0xff1c
0db196  bclr 0xfd90.0x5
0db198  bclr 0xfd90.0x4
0db19a  movb 0xcc19,0xff1c
0db19e  movb 0xcc1a,0xff1c
0db1a2  movb RL6,#0x14
0db1a6  movb 0xcc11,RL6
0db1aa  calls 0x0da6cc
0db1ae  calls 0x0da954
0db1b2  calls 0x0dace2
0db1b6  calls 0x0da74a
0db1ba  calls 0x0b6200
0db1be  LAB_0db1be: movb RL6,0xc812
0db1c2  jmpr cc_EQ,0x0db1c8
0db1c4  jb 0xfdbe.0x0,0x0db1cc
0db1c8  LAB_0db1c8: jb 0xfdbe.0x0,0x0db252
0db1cc  LAB_0db1cc: jnb 0xfdcc.0xd,0x0db1de
0db1d0  mov r12,#0x2e
0db1d4  calls 0x0b7484
0db1d8  movb RL6,[r4]
0db1da  jmpr cc_EQ,0x0db1de
0db1dc  bset 0xfdce.0xd
0db1de  LAB_0db1de: jnb 0xfdd2.0x6,0x0db1f0
0db1e2  mov r12,#0x2d
0db1e6  calls 0x0b7484
0db1ea  movb RL6,[r4]
0db1ec  jmpr cc_EQ,0x0db1f0
0db1ee  bset 0xfdd4.0x6
0db1f0  LAB_0db1f0: jnb 0xfdd2.0x9,0x0db202
0db1f4  mov r12,#0x35
0db1f8  calls 0x0b7484
0db1fc  movb RL6,[r4]
0db1fe  jmpr cc_EQ,0x0db202
0db200  bset 0xfdd4.0x9
0db202  LAB_0db202: jnb 0xfdd2.0xd,0x0db214
0db206  mov r12,#0x30
0db20a  calls 0x0b7484
0db20e  movb RL6,[r4]
0db210  jmpr cc_EQ,0x0db214
0db212  bset 0xfdd4.0xd
0db214  LAB_0db214: jnb 0xfdd2.0x4,0x0db226
0db218  mov r12,#0x33
0db21c  calls 0x0b7484
0db220  movb RL6,[r4]
0db222  jmpr cc_EQ,0x0db226
0db224  bset 0xfdd4.0x4
0db226  LAB_0db226: jnb 0xfdcc.0x3,0x0db238
0db22a  mov r12,#0x37
0db22e  calls 0x0b7484
0db232  movb RL6,[r4]
0db234  jmpr cc_EQ,0x0db238
0db236  bset 0xfdce.0x3
0db238  LAB_0db238: jb 0xfd76.0x9,0x0db252
0db23c  jb 0xfdbe.0x6,0x0db252
0db240  jnb 0xfdcc.0xb,0x0db252
0db244  mov r12,#0x2c
0db248  calls 0x0b7484
0db24c  movb RL6,[r4]
0db24e  jmpr cc_EQ,0x0db252
0db250  bset 0xfdce.0xb
0db252  LAB_0db252: movb RL6,0xc812
0db256  jmpr cc_EQ,0x0db25c
0db258  jb 0xfdbe.0x0,0x0db26c
0db25c  LAB_0db25c: jnb 0xfdbe.0x0,0x0db26c
0db260  mov r12,#0x2a
0db264  calls 0x0b7484
0db268  movb RL6,[r4]
0db26a  jmpr cc_EQ,0x0db27e
0db26c  LAB_0db26c: jnb 0xfdcc.0x9,0x0db27e
0db270  mov r12,#0x2a
0db274  calls 0x0b7484
0db278  movb RL6,[r4]
0db27a  jmpr cc_EQ,0x0db27e
0db27c  bset 0xfdce.0x9
0db27e  LAB_0db27e: bclr 0xfd8a.0xf
0db280  add r0,#0x6
0db282  mov r6,[r0+]
0db284  mov r7,[r0+]
0db286  mov r8,[r0+]
0db288  mov r9,[r0+]
0db28a  rets
*/

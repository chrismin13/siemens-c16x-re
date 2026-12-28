// can_lostcomm_monitor @ 0b22c6  (722 bytes)

/* task 0x60 (10 ms): U-code fault paths 0x52 U0009?,0x53 U0001,0x54 U0101 TCM,0x55 U0140 BCM,0x56
   U0121 ABS,0x57 U0402,0x58 U0415,0x59 P0501,0x5A P0564,0x5B U0424 */

void can_lostcomm_monitor(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  if ((v_can_flags & 0x1000) == 0) {
    obd_fault_report(0x53,1);
    v_flt_active_50 = v_flt_active_50 & 0xfff7 | ((v_flt_status_tmp & 2) >> 1) << 3;
    obd_dtc_clear(0x52);
    obd_dtc_clear(0x54);
    obd_dtc_clear(0x56);
    obd_dtc_clear(0x55);
    obd_dtc_clear(0x57);
    obd_dtc_clear(0x58);
    obd_dtc_clear(0x59);
    obd_dtc_clear(0x5a);
    obd_dtc_clear(0x5b);
    return;
  }
  obd_dtc_clear(0x53);
  if ((v_can_flags & 0x2000) != 0) {
    if ((DAT_00fd30 & 2) == 0) {
      if ((v_can_rx_flags & 0x10) == 0) {
        obd_fault_report_deb(0x54,0);
LAB_0b231a:
        v_flt_active_50 = v_flt_active_50 & 0xffef | ((v_flt_status_tmp & 2) >> 1) << 4;
      }
      else {
        DAT_00d152 = DAT_00d152 & 0xfdff;
        if ((v_can_flags & 0x8000) == 0) {
          obd_dtc_clear(0x54);
        }
        else {
          if ((v_eng_flags2 & 0x10) != 0) {
            obd_fault_report_deb(0x54,1);
            goto LAB_0b231a;
          }
          v_flt_active_50 = v_flt_active_50 | 0x10;
        }
      }
      if ((v_flt_active_50 & 0x10) != 0) {
        can_rx_init_a();
      }
    }
    if ((v_drv_misc_flags & 0x40) == 0) {
      if (DAT_00cefc == '\0') {
        DAT_00d152 = DAT_00d152 & 0xfbff;
        if ((v_can_rx_flags & 1) == 0) {
          obd_dtc_clear(0x56);
        }
        else {
          if ((v_eng_flags2 & 0x10) != 0) {
            obd_fault_report_deb(0x56,1);
            goto LAB_0b2368;
          }
          v_flt_active_50 = v_flt_active_50 | 0x40;
        }
      }
      else {
        DAT_00cefc = DAT_00cefc + -1;
        obd_fault_report_deb(0x56,0);
LAB_0b2368:
        v_flt_active_50 = v_flt_active_50 & 0xffbf | ((v_flt_status_tmp & 2) >> 1) << 6;
      }
      if ((v_flt_active_50 & 0x40) != 0) {
        can_esp_rx_defaults();
      }
    }
    if ((DAT_00fd34 & 1) == 0) {
      if ((v_can_rx_flags & 0x20) == 0) {
        obd_fault_report_deb(0x55,0);
LAB_0b23b0:
        v_flt_active_50 = v_flt_active_50 & 0xffdf | ((v_flt_status_tmp & 2) >> 1) << 5;
      }
      else {
        DAT_00d152 = DAT_00d152 & 0xdfff;
        if ((v_can_rx_flags & 2) == 0) {
          obd_dtc_clear(0x55);
        }
        else {
          if ((v_eng_flags2 & 0x10) != 0) {
            obd_fault_report_deb(0x55,1);
            goto LAB_0b23b0;
          }
          v_flt_active_50 = v_flt_active_50 | 0x20;
        }
      }
      if ((v_flt_active_50 & 0x20) != 0) {
        can_rx_init_b();
      }
    }
  }
  DAT_00c7ac = DAT_00d152._1_1_;
  DAT_00c7ad = (undefined1)DAT_00d152;
  uVar1 = v_flt_active_50;
  if ((v_can_flags & 0x2000) == 0) goto LAB_0b2516;
  if (((v_can_rx_flags & 2) == 0) || ((DAT_00fd74 & 0x1000) == 0)) {
    obd_dtc_clear(0x5b);
  }
  else {
    if ((DAT_00fd32 & 0x200) == 0) {
      obd_fault_report_deb(0x5b,0);
    }
    else {
      obd_fault_report_deb(0x5b,1);
    }
    v_flt_active_50 = v_flt_active_50 & 0xf7ff | ((v_flt_status_tmp & 2) >> 1) << 0xb;
  }
  if (((v_can_rx_flags & 2) == 0) || ((DAT_00fd74 & 0x100) == 0)) {
    obd_dtc_clear(0x5a);
  }
  else {
    if ((DAT_00fd34 & 2) == 0) {
      if ((DAT_00fd34 & 4) == 0) {
        if ((DAT_00fd32 & 0x10) == 0) {
          obd_fault_report_deb(0x5a,0);
        }
        else {
          obd_fault_report_deb(0x5a,3);
        }
      }
      else {
        obd_fault_report_deb(0x5a,2);
      }
    }
    else {
      obd_fault_report_deb(0x5a,1);
    }
    v_flt_active_50 = v_flt_active_50 & 0xfbff | ((v_flt_status_tmp & 2) >> 1) << 10;
  }
  if ((v_can_flags & 0x8000) == 0) {
    obd_dtc_clear(0x57);
  }
  else {
    if (DAT_00c77e == '\x01') {
      uVar2 = 1;
    }
    else if (DAT_00c77e == '\x02') {
      uVar2 = 2;
    }
    else {
      uVar2 = 0;
    }
    obd_fault_report_deb(0x57,uVar2);
    v_flt_active_50 = v_flt_active_50 & 0xff7f | ((v_flt_status_tmp & 2) >> 1) << 7;
  }
  if ((v_can_rx_flags & 1) == 0) {
    obd_dtc_clear(0x58);
    obd_dtc_clear(0x59);
    uVar1 = v_flt_active_50;
    goto LAB_0b2516;
  }
  if (v_esp_msg_error == '\x01') {
    uVar2 = 1;
  }
  else if (v_esp_msg_error == '\x02') {
    uVar2 = 2;
  }
  else {
    uVar2 = 0;
  }
  obd_fault_report_deb(0x58,uVar2);
  uVar1 = v_flt_active_50 & 0xfeff | ((v_flt_status_tmp & 2) >> 1) << 8;
  if (((v_eng_flags & 2) == 0) && ((v_eng_flags2 & 0x10) != 0)) {
    if (DAT_00d156 != 0) {
      DAT_00d156 = DAT_00d156 + -1;
    }
  }
  else {
    DAT_00d156 = 300;
  }
  if (DAT_00d156 != 0) goto LAB_0b2516;
  if ((v_flt_active_50 & 0x40) == 0) {
    if ((v_can_rx_flags & 0x2000) == 0) {
      if ((v_can_rx_flags & 0x8000) == 0) goto LAB_0b24f0;
      uVar2 = 2;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
LAB_0b24f0:
    uVar2 = 0;
  }
  v_flt_active_50 = uVar1;
  obd_fault_report_deb(0x59,uVar2);
  uVar1 = v_flt_active_50 & 0xfdff | ((v_flt_status_tmp & 2) >> 1) << 9;
LAB_0b2516:
  v_flt_active_50 = uVar1;
  if (v_can_busoff_hold == '\0') {
    if ((v_flt_active_50 & 4) == 0) {
      return;
    }
    obd_fault_report(0x52,0);
  }
  else {
    v_can_busoff_hold = v_can_busoff_hold + -1;
    obd_fault_report(0x52,1);
  }
  v_flt_active_50 = v_flt_active_50 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
0b22c6  jb 0xfd36.0xc,0x0b22ce
0b22ca  jmpa cc_UC,0x0b2540
0b22ce  LAB_0b22ce: mov r12,#0x53
0b22d2  calls 0x0b75cc
0b22d6  jb 0xfd36.0xd,0x0b22de
0b22da  jmpa cc_UC,0x0b23bc
0b22de  LAB_0b22de: jb 0xfd30.0x1,0x0b2326
0b22e2  jnb 0xfd38.0x4,0x0b2310
0b22e6  mov r12,#0xfdff
0b22ea  and 0xd152,r12
0b22ee  jnb 0xfd36.0xf,0x0b2306
0b22f2  jnb 0xfdc2.0x4,0x0b2302
0b22f6  mov r12,#0x54
0b22fa  mov r13,#0x1
0b22fc  calls 0x0b6b68
0b2300  jmpr cc_UC,0x0b231a
0b2302  LAB_0b2302: bset 0xfda8.0x4
0b2304  jmpr cc_UC,0x0b231e
0b2306  LAB_0b2306: mov r12,#0x54
0b230a  calls 0x0b75cc
0b230e  jmpr cc_UC,0x0b231e
0b2310  LAB_0b2310: mov r12,#0x54
0b2314  mov r13,#0x0
0b2316  calls 0x0b6b68
0b231a  LAB_0b231a: bmov 0xfda8.0x4,0xfd9c.0x1
0b231e  LAB_0b231e: jnb 0xfda8.0x4,0x0b2326
0b2322  calls 0x0b0c06
0b2326  LAB_0b2326: jb 0xfd3a.0x6,0x0b2374
0b232a  movb RL1,0xcefc
0b232e  jmpr cc_NE,0x0b235a
0b2330  mov r12,#0xfbff
0b2334  and 0xd152,r12
0b2338  jnb 0xfd38.0x0,0x0b2350
0b233c  jnb 0xfdc2.0x4,0x0b234c
0b2340  mov r12,#0x56
0b2344  mov r13,#0x1
0b2346  calls 0x0b6b68
0b234a  jmpr cc_UC,0x0b2368
0b234c  LAB_0b234c: bset 0xfda8.0x6
0b234e  jmpr cc_UC,0x0b236c
0b2350  LAB_0b2350: mov r12,#0x56
0b2354  calls 0x0b75cc
0b2358  jmpr cc_UC,0x0b236c
0b235a  LAB_0b235a: addb 0xcefc,0xff1e
0b235e  mov r12,#0x56
0b2362  mov r13,#0x0
0b2364  calls 0x0b6b68
0b2368  LAB_0b2368: bmov 0xfda8.0x6,0xfd9c.0x1
0b236c  LAB_0b236c: jnb 0xfda8.0x6,0x0b2374
0b2370  calls 0x0b2be0
0b2374  LAB_0b2374: jb 0xfd34.0x0,0x0b23bc
0b2378  jnb 0xfd38.0x5,0x0b23a6
0b237c  mov r12,#0xdfff
0b2380  and 0xd152,r12
0b2384  jnb 0xfd38.0x1,0x0b239c
0b2388  jnb 0xfdc2.0x4,0x0b2398
0b238c  mov r12,#0x55
0b2390  mov r13,#0x1
0b2392  calls 0x0b6b68
0b2396  caseD_cf: jmpr cc_UC,0x0b23b0
0b2398  LAB_0b2398: bset 0xfda8.0x5
0b239a  jmpr cc_UC,0x0b23b4
0b239c  LAB_0b239c: mov r12,#0x55
0b23a0  calls 0x0b75cc
0b23a4  jmpr cc_UC,0x0b23b4
0b23a6  LAB_0b23a6: mov r12,#0x55
0b23aa  mov r13,#0x0
0b23ac  calls 0x0b6b68
0b23b0  LAB_0b23b0: bmov 0xfda8.0x5,0xfd9c.0x1
0b23b4  LAB_0b23b4: jnb 0xfda8.0x5,0x0b23bc
0b23b8  calls 0x0b0f98
0b23bc  LAB_0b23bc: movb RL1,0xd153
0b23c0  movb 0xc7ac,RL1
0b23c4  movb RL2,0xd152
0b23c8  movb 0xc7ad,RL2
0b23cc  jb 0xfd36.0xd,0x0b23d4
0b23d0  jmpa cc_UC,0x0b2516
0b23d4  LAB_0b23d4: jnb 0xfd38.0x1,0x0b23fc
0b23d8  jnb 0xfd74.0xc,0x0b23fc
0b23dc  jnb 0xfd32.0x9,0x0b23ec
0b23e0  mov r12,#0x5b
0b23e4  mov r13,#0x1
0b23e6  calls 0x0b6b68
0b23ea  jmpr cc_UC,0x0b23f6
0b23ec  LAB_0b23ec: mov r12,#0x5b
0b23f0  mov r13,#0x0
0b23f2  calls 0x0b6b68
0b23f6  LAB_0b23f6: bmov 0xfda8.0xb,0xfd9c.0x1
0b23fa  jmpr cc_UC,0x0b2404
0b23fc  LAB_0b23fc: mov r12,#0x5b
0b2400  calls 0x0b75cc
0b2404  LAB_0b2404: jnb 0xfd38.0x1,0x0b244c
0b2408  jnb 0xfd74.0x8,0x0b244c
0b240c  jnb 0xfd34.0x1,0x0b241c
0b2410  mov r12,#0x5a
0b2414  mov r13,#0x1
0b2416  calls 0x0b6b68
0b241a  jmpr cc_UC,0x0b2446
0b241c  LAB_0b241c: jnb 0xfd34.0x2,0x0b242c
0b2420  mov r12,#0x5a
0b2424  mov r13,#0x2
0b2426  calls 0x0b6b68
0b242a  jmpr cc_UC,0x0b2446
0b242c  LAB_0b242c: jnb 0xfd32.0x4,0x0b243c
0b2430  mov r12,#0x5a
0b2434  mov r13,#0x3
0b2436  caseD_bb: calls 0x0b6b68
0b243a  jmpr cc_UC,0x0b2446
0b243c  LAB_0b243c: mov r12,#0x5a
0b2440  mov r13,#0x0
0b2442  calls 0x0b6b68
0b2446  LAB_0b2446: bmov 0xfda8.0xa,0xfd9c.0x1
0b244a  jmpr cc_UC,0x0b2454
0b244c  LAB_0b244c: mov r12,#0x5a
0b2450  calls 0x0b75cc
0b2454  LAB_0b2454: jnb 0xfd36.0xf,0x0b2484
0b2458  movb RL1,0xc77e
0b245c  cmpb RL1,#0x1
0b245e  caseD_b7: jmpr cc_EQ,0x0b2466
0b2460  cmpb RL1,#0x2
0b2462  jmpr cc_EQ,0x0b246a
0b2464  jmpr cc_UC,0x0b246e
0b2466  LAB_0b2466: movb RL1,#0x1
0b2468  jmpr cc_UC,0x0b2470
0b246a  LAB_0b246a: movb RL1,#0x2
0b246c  jmpr cc_UC,0x0b2470
0b246e  LAB_0b246e: movb RL1,#0x0
0b2470  LAB_0b2470: mov [-r0],r1
0b2472  mov r12,#0x57
0b2476  mov r1,[r0+]
0b2478  movbz r13,RL1
0b247a  calls 0x0b6b68
0b247e  bmov 0xfda8.0x7,0xfd9c.0x1
0b2482  jmpr cc_UC,0x0b248c
0b2484  LAB_0b2484: mov r12,#0x57
0b2488  calls 0x0b75cc
0b248c  LAB_0b248c: jnb 0xfd38.0x0,0x0b2506
0b2490  movb RL1,0xc7af
0b2494  cmpb RL1,#0x1
0b2496  jmpr cc_EQ,0x0b249e
0b2498  cmpb RL1,#0x2
0b249a  jmpr cc_EQ,0x0b24a2
0b249c  jmpr cc_UC,0x0b24a6
0b249e  LAB_0b249e: movb RL1,#0x1
0b24a0  jmpr cc_UC,0x0b24a8
0b24a2  LAB_0b24a2: movb RL1,#0x2
0b24a4  jmpr cc_UC,0x0b24a8
0b24a6  LAB_0b24a6: movb RL1,#0x0
0b24a8  LAB_0b24a8: mov [-r0],r1
0b24aa  mov r12,#0x58
0b24ae  mov r1,[r0+]
0b24b0  movbz r13,RL1
0b24b2  calls 0x0b6b68
0b24b6  bmov 0xfda8.0x8,0xfd9c.0x1
0b24ba  jb 0xfdbe.0x1,0x0b24c2
0b24be  jb 0xfdc2.0x4,0x0b24cc
0b24c2  LAB_0b24c2: mov r12,#0x12c
0b24c6  mov 0xd156,r12
0b24ca  jmpr cc_UC,0x0b24d6
0b24cc  LAB_0b24cc: mov r12,0xd156
0b24d0  jmpr cc_EQ,0x0b24d6
0b24d2  add 0xd156,0xff1e
0b24d6  LAB_0b24d6: mov r12,0xd156
0b24da  jmpr cc_NE,0x0b2516
0b24dc  jb 0xfda8.0x6,0x0b24f0
0b24e0  jnb 0xfd38.0xd,0x0b24e8
0b24e4  movb RL1,#0x1
0b24e6  jmpr cc_UC,0x0b24f2
0b24e8  LAB_0b24e8: jnb 0xfd38.0xf,0x0b24f0
0b24ec  movb RL1,#0x2
0b24ee  jmpr cc_UC,0x0b24f2
0b24f0  LAB_0b24f0: movb RL1,#0x0
0b24f2  LAB_0b24f2: mov [-r0],r1
0b24f4  mov r12,#0x59
0b24f8  mov r1,[r0+]
0b24fa  movbz r13,RL1
0b24fc  calls 0x0b6b68
0b2500  bmov 0xfda8.0x9,0xfd9c.0x1
0b2504  jmpr cc_UC,0x0b2516
0b2506  LAB_0b2506: mov r12,#0x58
0b250a  calls 0x0b75cc
0b250e  mov r12,#0x59
0b2512  calls 0x0b75cc
0b2516  LAB_0b2516: movb RL1,0xc7ae
0b251a  jmpr cc_NE,0x0b252c
0b251c  jnb 0xfda8.0x2,0x0b2596
0b2520  mov r12,#0x52
0b2524  mov r13,#0x0
0b2526  calls 0x0b6f98
0b252a  jmpr cc_UC,0x0b253a
0b252c  LAB_0b252c: addb 0xc7ae,0xff1e
0b2530  mov r12,#0x52
0b2534  mov r13,#0x1
0b2536  calls 0x0b6f98
0b253a  LAB_0b253a: bmov 0xfda8.0x2,0xfd9c.0x1
0b253e  rets
0b2540  LAB_0b2540: mov r12,#0x53
0b2544  mov r13,#0x1
0b2546  calls 0x0b6f98
0b254a  bmov 0xfda8.0x3,0xfd9c.0x1
0b254e  mov r12,#0x52
0b2552  calls 0x0b75cc
0b2556  mov r12,#0x54
0b255a  calls 0x0b75cc
0b255e  mov r12,#0x56
0b2562  calls 0x0b75cc
0b2566  mov r12,#0x55
0b256a  calls 0x0b75cc
0b256e  mov r12,#0x57
0b2572  calls 0x0b75cc
0b2576  caseD_d7: mov r12,#0x58
0b257a  calls 0x0b75cc
0b257e  mov r12,#0x59
0b2582  calls 0x0b75cc
0b2586  mov r12,#0x5a
0b258a  calls 0x0b75cc
0b258e  mov r12,#0x5b
0b2592  calls 0x0b75cc
0b2596  LAB_0b2596: rets
*/

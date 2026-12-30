// knk_isr_cc0_window @ 0ef540  (782 bytes)

/* vec 0x10 CC0IC (P2.0, bank 0xFC5C): knock window on P2.0 every 18 teeth; packs 5-byte
   TPIC8101/HIP9011 SPI frame 0x46.. (0xF4FD), kicks SSC0 + ADC0 + event 11 */

void knk_isr_cc0_window(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  ushort uVar9;
  ushort in_r2;
  ushort in_r3;
  short in_r4;
  short sVar10;
  undefined2 in_MDH;
  undefined2 in_MDL;
  undefined2 in_MDC;
  
  uVar9 = CCM0;
  CCM0 = uVar9 | 7;
  uVar9 = P2;
  if ((uVar9 & 1) == 0) {
    uVar9 = CCM0;
    if ((uVar9 & 8) != 0) {
      uVar9 = v_knk_win_start;
      puVar6 = (undefined1 *)(v_knk_base_tooth + 0x12);
      if ((undefined1 *)0x47 < puVar6) {
        puVar6 = (undefined1 *)(v_knk_base_tooth - 0x36);
      }
      v_knk_base_tooth = (byte)puVar6;
      puVar7 = puVar6 + ((uVar9 >> 4) - 1);
      if (0x47 < puVar7) {
        puVar7 = puVar6 + ((uVar9 >> 4) - 0x49);
      }
      CC0 = puVar7;
      uVar9 = CCM0;
      CCM0 = uVar9 & 0xfff9 | 0xf;
      uVar9 = P2;
      P2 = uVar9 & 0xfffe;
      uVar9 = T0;
      if (((uVar9 < 0x19) && (9 < uVar9)) &&
         ((((ushort)puVar6 & 0xff) != 0x1b ||
          ((v_knk_cyl_idx != '\x03' && (v_knk_cyl_idx != '\x01')))))) {
        FUN_0001a8();
      }
      v_knk_cyl_idx = v_knk_cyl_idx + 1;
      if (3 < v_knk_cyl_idx) {
        v_knk_cyl_idx = 0;
      }
      uVar2 = DAT_00fd94;
      uVar3 = v_ssc_job_flags;
      uVar9 = DAT_00fd94;
      DAT_00fd94 = uVar9 & 0xfffb | ((uVar3 & 0x80) >> 7) << 2;
      uVar9 = DAT_00fd94;
      uVar4 = v_ssc_job_flags;
      uVar3 = DAT_00fd94;
      DAT_00fd94 = uVar3 & 0xfff7 | ((uVar9 & 8) >> 3 | (uVar4 & 0x80) >> 7) << 3;
      uVar9 = DAT_00fd96;
      DAT_00fd96 = uVar9 | 0x1000;
      uVar9 = v_ssc_job_flags;
      v_ssc_job_flags = uVar9 & 0xff7f;
      uVar9 = v_ssc_job_flags;
      v_ssc_job_flags = uVar9 | 0x8000;
      __atomic(2);
      uVar9 = DAT_00fd98;
      if ((uVar9 & 0x800) == 0) {
        uVar9 = SSCTIC;
        SSCTIC = uVar9 & 0xff3f | 0xc0;
      }
      uVar9 = v_adc_inj_req;
      v_adc_inj_req = uVar9 | 0x8000;
      __atomic(3);
      uVar9 = DAT_00fda4;
      if ((uVar9 & 0x80) == 0) {
        uVar9 = DAT_00fda4;
        DAT_00fda4 = uVar9 | 0x80;
        uVar9 = ADEIC;
        ADEIC = uVar9 | 0x80;
      }
      uVar3 = v_sched_evt_ovf;
      uVar9 = v_os_event_pend;
      uVar4 = v_sched_evt_ovf;
      v_sched_evt_ovf = uVar4 & 0xf7ff | uVar3 & 0x800 | uVar9 & 0x800;
      uVar2 = v_os_event_pend;
      uVar3 = v_sched_evt_en;
      uVar9 = v_os_event_pend;
      v_os_event_pend = uVar9 & 0xf7ff | uVar3 & 0x800;
      v_knk_spi_frame = 0x46;
      DAT_00f4fe = v_knk_ic_bank_sel & 0x1f | 0xe0;
      DAT_00f4ff = v_knk_ic_bp_active & 0x3f;
      DAT_00f500 = v_knk_ic_gain_active & 0x3f | 0x80;
      DAT_00f501 = v_knk_ic_int_active & 0x1f | 0xc0;
      return;
    }
    sVar10 = CC15;
    sVar1 = T0;
    sVar5 = CC0;
    if (sVar1 == sVar5) {
      uVar9 = DAT_00fd94;
      DAT_00fd94 = uVar9 & 0xffdf;
    }
    else {
      uVar9 = DAT_00fd94;
      DAT_00fd94 = uVar9 | 0x20;
      sVar10 = CC15;
    }
    sVar5 = CC15;
    sVar1 = v_crk_prev_stamp;
    puVar6 = (undefined1 *)(sVar5 - sVar1);
    sVar1 = CC15;
    if ((sVar5 == sVar1) && (0x4b < puVar6)) {
      v_crk_tooth_per_sh = puVar6;
    }
    else {
      puVar6 = (undefined1 *)v_crk_tooth_per_sh;
    }
    *(undefined2 *)(puVar6 + -2) = in_MDC;
    *(undefined2 *)(puVar6 + -4) = in_MDH;
    *(undefined2 *)(puVar6 + -6) = in_MDL;
    uVar9 = DAT_00fd94;
    if ((uVar9 & 0x10) == 0) {
      in_r2 = in_r2 & 0xf;
      uVar9 = DAT_00fd94;
      if ((uVar9 & 0x20) == 0) {
        in_r2 = in_r2 + 0x10;
      }
    }
    puVar7 = (undefined1 *)(undefined1 *)((uint)in_r2 * ZEXT24(puVar6 + -6));
    if ((short)((uint)in_r2 * ZEXT24(puVar6 + -6) >> 0x10) != 0) {
      puVar7 = (undefined1 *)0xffff;
    }
    uVar9 = (ushort)puVar7 >> 4;
    uVar3 = DAT_00fd94;
    if ((uVar3 & 0x10) != 0) {
      uVar3 = DAT_00fd94;
      DAT_00fd94 = uVar3 & 0xffef;
      sVar10 = CC0;
    }
    CC0 = uVar9 + sVar10;
    uVar3 = CCM0;
    CCM0 = uVar3 & 0xfff2 | 0xf;
    puVar6 = (undefined1 *)T1;
    if ((undefined1 *)(uVar9 + sVar10 + 6) != puVar6 &&
        -1 < (short)((uVar9 + sVar10 + 6) - (short)puVar6)) {
      return;
    }
    uVar9 = P2;
    P2 = uVar9 | 1;
    uVar9 = CC0IC;
    CC0IC = uVar9 | 0x80;
    return;
  }
  uVar9 = CCM0;
  if ((uVar9 & 8) == 0) {
    uVar9 = DAT_00fd94;
    if ((uVar9 & 0x10) == 0) {
      sVar10 = CC15;
      sVar1 = T0;
      sVar5 = CC0;
      if (sVar1 == sVar5) {
        uVar9 = DAT_00fd94;
        DAT_00fd94 = uVar9 & 0xffdf;
      }
      else {
        uVar9 = DAT_00fd94;
        DAT_00fd94 = uVar9 | 0x20;
        sVar10 = CC15;
      }
      sVar5 = CC15;
      sVar1 = v_crk_prev_stamp;
      puVar6 = (undefined1 *)(sVar5 - sVar1);
      sVar1 = CC15;
      if ((sVar5 == sVar1) && (0x4b < puVar6)) {
        v_crk_tooth_per_sh = puVar6;
      }
      else {
        puVar6 = (undefined1 *)v_crk_tooth_per_sh;
      }
      *(undefined2 *)(puVar6 + -2) = in_MDC;
      *(undefined2 *)(puVar6 + -4) = in_MDH;
      *(undefined2 *)(puVar6 + -6) = in_MDL;
      uVar9 = DAT_00fd94;
      if ((uVar9 & 0x10) == 0) {
        in_r3 = in_r3 & 0xf;
        uVar9 = DAT_00fd94;
        if ((uVar9 & 0x20) == 0) {
          in_r3 = in_r3 + 0x10;
        }
      }
      puVar7 = (undefined1 *)(undefined1 *)((uint)in_r3 * ZEXT24(puVar6 + -6));
      if ((short)((uint)in_r3 * ZEXT24(puVar6 + -6) >> 0x10) != 0) {
        puVar7 = (undefined1 *)0xffff;
      }
      uVar9 = DAT_00fd94;
      if ((uVar9 & 0x10) != 0) {
        uVar9 = DAT_00fd94;
        DAT_00fd94 = uVar9 & 0xffef;
        sVar10 = CC0;
      }
      CC0 = ((ushort)puVar7 >> 4) + sVar10;
      puVar8 = (undefined1 *)(((ushort)puVar7 >> 4) + sVar10 + 6);
      uVar9 = CCM0;
      CCM0 = uVar9 & 0xfff2 | 0xf;
    }
    else {
      uVar9 = in_r3 - in_r2;
      sVar1 = CC15;
      sVar10 = v_crk_prev_stamp;
      puVar6 = (undefined1 *)(sVar1 - sVar10);
      sVar10 = CC15;
      if ((sVar1 == sVar10) && (0x4b < puVar6)) {
        v_crk_tooth_per_sh = puVar6;
      }
      else {
        puVar6 = (undefined1 *)v_crk_tooth_per_sh;
      }
      *(undefined2 *)(puVar6 + -2) = in_MDC;
      *(undefined2 *)(puVar6 + -4) = in_MDH;
      *(undefined2 *)(puVar6 + -6) = in_MDL;
      uVar3 = DAT_00fd94;
      if ((uVar3 & 0x10) == 0) {
        uVar9 = uVar9 & 0xf;
        uVar3 = DAT_00fd94;
        if ((uVar3 & 0x20) == 0) {
          uVar9 = uVar9 + 0x10;
        }
      }
      puVar7 = (undefined1 *)(undefined1 *)((uint)uVar9 * ZEXT24(puVar6 + -6));
      if ((short)((uint)uVar9 * ZEXT24(puVar6 + -6) >> 0x10) != 0) {
        puVar7 = (undefined1 *)0xffff;
      }
      uVar9 = DAT_00fd94;
      if ((uVar9 & 0x10) != 0) {
        uVar9 = DAT_00fd94;
        DAT_00fd94 = uVar9 & 0xffef;
        in_r4 = CC0;
      }
      CC0 = ((ushort)puVar7 >> 4) + in_r4;
      puVar8 = (undefined1 *)(((ushort)puVar7 >> 4) + in_r4 + 6);
      uVar9 = CCM0;
      CCM0 = uVar9 & 0xfff2 | 0xf;
    }
    puVar6 = (undefined1 *)T1;
    if (puVar8 != puVar6 && -1 < (short)puVar8 - (short)puVar6) {
      return;
    }
    uVar9 = P2;
    P2 = uVar9 & 0xfffe;
    uVar9 = CC0IC;
    CC0IC = uVar9 | 0x80;
    return;
  }
  sVar10 = (ushort)v_knk_base_tooth + (in_r3 >> 4);
  puVar6 = (undefined1 *)(sVar10 - 1);
  if ((undefined1 *)0x47 < puVar6) {
    puVar6 = (undefined1 *)(sVar10 + -0x49);
  }
  puVar7 = (undefined1 *)T0;
  if (puVar7 < puVar6) {
    if (0x23 < (ushort)((short)puVar6 - (short)puVar7)) goto LAB_0ef584;
  }
  else if (-0x25 < (short)puVar6 - (short)puVar7) {
LAB_0ef584:
    uVar9 = DAT_00fd94;
    DAT_00fd94 = uVar9 | 0x10;
    uVar9 = CC0IC;
    CC0IC = uVar9 | 0x80;
    goto LAB_0ef5aa;
  }
  uVar9 = CCM0;
  CCM0 = uVar9 & 0xfff9 | 0xf;
  CC0 = puVar6;
  puVar7 = (undefined1 *)T0;
  if (puVar7 < puVar6) {
    if ((ushort)((short)puVar6 - (short)puVar7) < 0x24) goto LAB_0ef5aa;
  }
  else if ((short)puVar6 - (short)puVar7 < -0x24) goto LAB_0ef5aa;
  uVar9 = CC0IC;
  CC0IC = uVar9 | 0x80;
LAB_0ef5aa:
  uVar9 = CCM0;
  CCM0 = uVar9 & 0xfff9 | 0xf;
  return;
}


/* ---- disassembly ----
0ef540  bfldl 0xff52,#0x0,#0x7
0ef544  scxt 0xfe10,#0xfc5c
0ef548  nop
0ef54a  jb 0xffc0.0x0,0x0ef552
0ef54e  jmpa cc_UC,0x0ef6bc
0ef552  LAB_0ef552: jnb 0xff52.0x3,0x0ef5b2
0ef556  movbz r0,0xf42a
0ef55a  mov r1,r3
0ef55c  shr r1,#0x4
0ef55e  add r0,r1
0ef560  sub r0,#0x1
0ef562  cmp r0,#0x48
0ef566  jmpr cc_C,0x0ef56c
0ef568  sub r0,#0x48
0ef56c  LAB_0ef56c: mov r1,r0
0ef56e  sub r0,0xfe50
0ef572  jmpr cc_ULE,0x0ef57c
0ef574  cmp r0,#0x24
0ef578  jmpr cc_C,0x0ef58a
0ef57a  jmpr cc_UC,0x0ef584
0ef57c  LAB_0ef57c: cmp r0,#0xffdc
0ef580  jmpr cc_SLT,0x0ef58a
0ef582  jmpr cc_UC,0x0ef584
0ef584  LAB_0ef584: bset 0xfd94.0x4
0ef586  bset 0xff78.0x7
0ef588  jmpr cc_UC,0x0ef5aa
0ef58a  LAB_0ef58a: bfldl 0xff52,#0x6,#0xf
0ef58e  mov 0xfe80,r1
0ef592  sub r1,0xfe50
0ef596  jmpr cc_ULE,0x0ef5a0
0ef598  cmp r1,#0x24
0ef59c  jmpr cc_C,0x0ef5aa
0ef59e  jmpr cc_UC,0x0ef5a8
0ef5a0  LAB_0ef5a0: cmp r1,#0xffdc
0ef5a4  jmpr cc_SLT,0x0ef5aa
0ef5a6  jmpr cc_UC,0x0ef5a8
0ef5a8  LAB_0ef5a8: bset 0xff78.0x7
0ef5aa  LAB_0ef5aa: bfldl 0xff52,#0x6,#0xf
0ef5ae  jmpa cc_UC,0x0ef6b8
0ef5b2  LAB_0ef5b2: jnb 0xfd94.0x4,0x0ef628
0ef5b6  mov r1,r3
0ef5b8  sub r1,r2
0ef5ba  mov r5,0xfe9e
0ef5be  mov r0,r5
0ef5c0  nop
0ef5c2  nop
0ef5c4  sub r0,0xd508
0ef5c8  sub r5,0xfe9e
0ef5cc  jmpr cc_NE,0x0ef5da
0ef5ce  cmp r0,#0x4c
0ef5d2  jmpr cc_C,0x0ef5da
0ef5d4  mov 0xf984,r0
0ef5d8  jmpr cc_UC,0x0ef5de
0ef5da  LAB_0ef5da: mov r0,0xf984
0ef5de  LAB_0ef5de: scxt 0xff0e,#0x0
0ef5e2  push 0xfe0c
0ef5e4  push 0xfe0e
0ef5e6  mov r1,r1
0ef5e8  jb 0xfd94.0x4,0x0ef5f8
0ef5ec  and r1,#0xf
0ef5f0  jb 0xfd94.0x5,0x0ef5f8
0ef5f4  add r1,#0x10
0ef5f8  LAB_0ef5f8: mulu r1,r0
0ef5fa  cmp 0xfe0c,#0x0
0ef5fe  jmpr cc_EQ,0x0ef606
0ef600  mov r0,#0xffff
0ef604  jmpr cc_UC,0x0ef60a
0ef606  LAB_0ef606: mov r0,0xfe0e
0ef60a  LAB_0ef60a: shr r0,#0x4
0ef60c  jbc 0xfd94.0x4,0x0ef614
0ef610  add r0,r4
0ef612  jmpr cc_UC,0x0ef618
0ef614  LAB_0ef614: add r0,0xfe80
0ef618  LAB_0ef618: mov 0xfe80,r0
0ef61c  pop 0xfe0e
0ef61e  pop 0xfe0c
0ef620  pop 0xff0e
0ef622  bfldl 0xff52,#0xd,#0xf
0ef626  jmpr cc_UC,0x0ef6ac
0ef628  LAB_0ef628: mov r4,0xfe9e
0ef62c  mov r1,0xfe50
0ef630  sub r1,0xfe80
0ef634  jmpr cc_NE,0x0ef63a
0ef636  bclr 0xfd94.0x5
0ef638  jmpr cc_UC,0x0ef640
0ef63a  LAB_0ef63a: bset 0xfd94.0x5
0ef63c  mov r4,0xfe9e
0ef640  LAB_0ef640: mov r5,0xfe9e
0ef644  mov r0,r5
0ef646  nop
0ef648  nop
0ef64a  sub r0,0xd508
0ef64e  sub r5,0xfe9e
0ef652  jmpr cc_NE,0x0ef660
0ef654  cmp r0,#0x4c
0ef658  jmpr cc_C,0x0ef660
0ef65a  mov 0xf984,r0
0ef65e  jmpr cc_UC,0x0ef664
0ef660  LAB_0ef660: mov r0,0xf984
0ef664  LAB_0ef664: scxt 0xff0e,#0x0
0ef668  push 0xfe0c
0ef66a  push 0xfe0e
0ef66c  mov r1,r3
0ef66e  jb 0xfd94.0x4,0x0ef67e
0ef672  and r1,#0xf
0ef676  jb 0xfd94.0x5,0x0ef67e
0ef67a  add r1,#0x10
0ef67e  LAB_0ef67e: mulu r1,r0
0ef680  cmp 0xfe0c,#0x0
0ef684  jmpr cc_EQ,0x0ef68c
0ef686  mov r0,#0xffff
0ef68a  jmpr cc_UC,0x0ef690
0ef68c  LAB_0ef68c: mov r0,0xfe0e
0ef690  LAB_0ef690: shr r0,#0x4
0ef692  jbc 0xfd94.0x4,0x0ef69a
0ef696  add r0,r4
0ef698  jmpr cc_UC,0x0ef69e
0ef69a  LAB_0ef69a: add r0,0xfe80
0ef69e  LAB_0ef69e: mov 0xfe80,r0
0ef6a2  pop 0xfe0e
0ef6a4  pop 0xfe0c
0ef6a6  pop 0xff0e
0ef6a8  bfldl 0xff52,#0xd,#0xf
0ef6ac  LAB_0ef6ac: sub r0,0xfe52
0ef6b0  cmp r0,#0x0
0ef6b2  jmpr cc_SGT,0x0ef6b8
0ef6b4  bclr 0xffc0.0x0
0ef6b6  bset 0xff78.0x7
0ef6b8  LAB_0ef6b8: jmpa cc_UC,0x0ef84a
0ef6bc  LAB_0ef6bc: jb 0xff52.0x3,0x0ef6c4
0ef6c0  jmpa cc_UC,0x0ef7ba
0ef6c4  LAB_0ef6c4: mov r2,0xf786
0ef6c8  mov r3,0xf788
0ef6cc  movbz r0,0xf42a
0ef6d0  add r0,#0x12
0ef6d4  cmp r0,#0x48
0ef6d8  jmpr cc_C,0x0ef6de
0ef6da  sub r0,#0x48
0ef6de  LAB_0ef6de: movb 0xf42a,RL0
0ef6e2  mov r1,r2
0ef6e4  shr r1,#0x4
0ef6e6  add r0,r1
0ef6e8  sub r0,#0x1
0ef6ea  cmp r0,#0x48
0ef6ee  jmpr cc_C,0x0ef6f4
0ef6f0  sub r0,#0x48
0ef6f4  LAB_0ef6f4: mov r1,r0
0ef6f6  mov 0xfe80,r1
0ef6fa  bfldl 0xff52,#0x6,#0xf
0ef6fe  bclr 0xffc0.0x0
0ef700  mov r0,0xfe50
0ef704  cmp r0,#0x19
0ef708  jmpr cc_NC,0x0ef72a
0ef70a  cmp r0,#0x9
0ef70e  jmpr cc_ULE,0x0ef72a
0ef710  movbz r0,0xf42a
0ef714  cmp r0,#0x1b
0ef718  jmpr cc_EQ,0x0ef71c
0ef71a  jmpr cc_UC,0x0ef728
0ef71c  LAB_0ef71c: movbz r0,0xf429
0ef720  cmp r0,#0x3
0ef722  jmpr cc_EQ,0x0ef72a
0ef724  cmp r0,#0x1
0ef726  jmpr cc_EQ,0x0ef72a
0ef728  LAB_0ef728: trap #0x0001a8
0ef72a  LAB_0ef72a: movb RL0,0xf429
0ef72e  addb RL0,#0x1
0ef730  cmpb RL0,#0x4
0ef732  jmpr cc_C,0x0ef736
0ef734  movb RL0,#0x0
0ef736  LAB_0ef736: movb 0xf429,RL0
0ef73a  bmov 0xfd94.0x2,0xfdbc.0x7
0ef73e  bor 0xfd94.0x3,0xfdbc.0x7
0ef742  movb RL0,0xf4f8
0ef746  andb RL0,#0x0
0ef748  orb RL0,#0x46
0ef74c  movb 0xf4fd,RL0
0ef750  movb RL0,0xf4f9
0ef754  andb RL0,#0x1f
0ef758  orb RL0,#0xe0
0ef75c  movb 0xf4fe,RL0
0ef760  movb RL0,0xf4fa
0ef764  andb RL0,#0x3f
0ef768  orb RL0,#0x0
0ef76a  movb 0xf4ff,RL0
0ef76e  movb RL0,0xf4fb
0ef772  andb RL0,#0x3f
0ef776  orb RL0,#0x80
0ef77a  movb 0xf500,RL0
0ef77e  movb RL0,0xf4fc
0ef782  andb RL0,#0x1f
0ef786  orb RL0,#0xc0
0ef78a  movb 0xf501,RL0
0ef78e  bset 0xfd96.0xc
0ef790  bclr 0xfdbc.0x7
0ef792  bset 0xfdbc.0xf
0ef794  atomic #0x2
0ef796  jb 0xfd98.0xb,0x0ef79e
0ef79a  bfldl 0xff72,#0xc0,#0xc0
0ef79e  LAB_0ef79e: mov r0,#0x8000
0ef7a2  or 0xf924,r0
0ef7a6  atomic #0x3
0ef7a8  jb 0xfda4.0x7,0x0ef7b0
0ef7ac  bset 0xfda4.0x7
0ef7ae  bset 0xff9a.0x7
0ef7b0  LAB_0ef7b0: bor 0xfd04.0xb,0xfd00.0xb
0ef7b4  bmov 0xfd00.0xb,0xfd02.0xb
0ef7b8  jmpr cc_UC,0x0ef84a
0ef7ba  LAB_0ef7ba: mov r4,0xfe9e
0ef7be  mov r1,0xfe50
0ef7c2  sub r1,0xfe80
0ef7c6  jmpr cc_NE,0x0ef7cc
0ef7c8  bclr 0xfd94.0x5
0ef7ca  jmpr cc_UC,0x0ef7d2
0ef7cc  LAB_0ef7cc: bset 0xfd94.0x5
0ef7ce  mov r4,0xfe9e
0ef7d2  LAB_0ef7d2: mov r5,0xfe9e
0ef7d6  mov r0,r5
0ef7d8  nop
0ef7da  nop
0ef7dc  sub r0,0xd508
0ef7e0  sub r5,0xfe9e
0ef7e4  jmpr cc_NE,0x0ef7f2
0ef7e6  cmp r0,#0x4c
0ef7ea  jmpr cc_C,0x0ef7f2
0ef7ec  mov 0xf984,r0
0ef7f0  jmpr cc_UC,0x0ef7f6
0ef7f2  LAB_0ef7f2: mov r0,0xf984
0ef7f6  LAB_0ef7f6: scxt 0xff0e,#0x0
0ef7fa  push 0xfe0c
0ef7fc  push 0xfe0e
0ef7fe  mov r1,r2
0ef800  jb 0xfd94.0x4,0x0ef810
0ef804  and r1,#0xf
0ef808  jb 0xfd94.0x5,0x0ef810
0ef80c  add r1,#0x10
0ef810  LAB_0ef810: mulu r1,r0
0ef812  cmp 0xfe0c,#0x0
0ef816  jmpr cc_EQ,0x0ef81e
0ef818  mov r0,#0xffff
0ef81c  jmpr cc_UC,0x0ef822
0ef81e  LAB_0ef81e: mov r0,0xfe0e
0ef822  LAB_0ef822: shr r0,#0x4
0ef824  jbc 0xfd94.0x4,0x0ef82c
0ef828  add r0,r4
0ef82a  jmpr cc_UC,0x0ef830
0ef82c  LAB_0ef82c: add r0,0xfe80
0ef830  LAB_0ef830: mov 0xfe80,r0
0ef834  pop 0xfe0e
0ef836  pop 0xfe0c
0ef838  pop 0xff0e
0ef83a  bfldl 0xff52,#0xd,#0xf
0ef83e  sub r0,0xfe52
0ef842  cmp r0,#0x0
0ef844  jmpr cc_SGT,0x0ef84a
0ef846  bset 0xffc0.0x0
0ef848  bset 0xff78.0x7
0ef84a  LAB_0ef84a: pop 0xfe10
0ef84c  reti
*/

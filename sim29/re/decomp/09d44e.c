// ac_relay_diag_cb @ 09d44e  (578 bytes)

/* WARNING: Removing unreachable block (ram,0x09d64c) */
/* WARNING: Removing unreachable block (ram,0x09d638) */
/* WARNING: Removing unreachable block (ram,0x09d644) */
/* WARNING: Removing unreachable block (ram,0x09d64a) */
/* WARNING: Removing unreachable block (ram,0x09d640) */
/* WARNING: Removing unreachable block (ram,0x09d652) */
/* WARNING: Removing unreachable block (ram,0x09d670) */
/* WARNING: Removing unreachable block (ram,0x09d4ea) */
/* WARNING: Removing unreachable block (ram,0x09d4d4) */
/* Smart-driver electrical diagnostic & auto-detection for A/C clutch relay (v_odrvA ch5 0x20 -> DTC
   0x56 P0647/P0646/P0645 via 0ae28c, record 0x92678, cal 0xF1707/0xF175D) */

ushort ac_relay_diag_cb(void)

{
  undefined2 uVar1;
  ushort uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  
  ac_relay_diag_inhibit_cp();
  uVar4 = DAT_00f860;
  if (((((uVar4 & 0x20) == 0) && (uVar5 = v_diag_hist_flags, (uVar5 & 1) == 0)) &&
      (uVar5 = v_mon_flags_fd18, (uVar5 & 2) == 0)) &&
     ((uVar5 = v_mon_flags_fd18, (uVar5 & 0x2000) == 0 &&
      (uVar5 = DAT_00fdaa, (uVar5 & 0x4000) != 0)))) {
    uVar5 = v_mon_flags_fd18;
    if ((uVar5 & 8) == 0) {
      uVar5 = DAT_00fd96;
      DAT_00fd96 = uVar5 | 0x8000;
    }
    else {
      uVar5 = DAT_00fd96;
      if ((uVar5 & 0x8000) == 0) {
        uVar5 = v_adc_mrel_avg;
        if (uVar5 < DAT_0f214c) {
          uVar5 = v_mon_flags_fd18;
          v_mon_flags_fd18 = uVar5 & 0xfffd;
        }
        else {
          uVar5 = DAT_00fd98;
          if ((uVar5 & 1) == 0) {
            uVar5 = v_mon_flags_fd18;
            v_mon_flags_fd18 = uVar5 | 4;
          }
          else {
            uVar5 = DAT_00fd98;
            DAT_00fd98 = uVar5 & 0xfffe;
            uVar5 = v_mon_flags_fd18;
            v_mon_flags_fd18 = uVar5 & 0xfffb;
          }
          uVar5 = v_mon_flags_fd18;
          v_mon_flags_fd18 = uVar5 | 2;
        }
      }
      else {
        uVar5 = v_mon_flags_fd18;
        v_mon_flags_fd18 = uVar5 & 0xfffd;
      }
    }
    uVar2 = DAT_00fd96;
    uVar5 = v_mon_flags_fd18;
    v_mon_flags_fd18 = uVar5 & 0xfff7 | (uVar2 >> 0xf) << 3;
  }
  if ((uVar4 & 0x20) == 0) {
    uVar4 = v_mon_flags_fd18;
    if (((uVar4 & 2) != 0) && (uVar4 = v_mon_flags_fd18, (uVar4 & 4) == 0)) {
      uVar4 = PSW;
      uVar5 = PSW;
      PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
      uVar4 = PSW;
      if ((uVar4 & 0x40) == 0) {
        *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) =
             *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
        if ((*(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) & 0x200) == 0) {
          obd_fault_report_deb(0x56,0x10,1,1,1);
          uVar4 = PSW;
          cVar3 = (char)((uVar4 & 0x40) >> 6);
        }
        else {
          cVar3 = '\0';
        }
        uVar1 = PSW;
        uVar4 = PSW;
        uVar5 = PSW;
        PSW = uVar5 & 0xffbf | ((uVar4 & 8) >> 3 ^ 1) << 6;
        uVar1 = v_mon_flags_fd18;
        uVar5 = PSW;
        uVar4 = v_mon_flags_fd18;
        v_mon_flags_fd18 = uVar4 & 0xfffe | (uVar5 & 0x40) >> 6;
        return (short)cVar3;
      }
    }
    uVar4 = v_diag_hist_flags;
    if (((uVar4 & 1) == 0) ||
       ((uVar4 = DAT_00fdaa, (uVar4 & 0x4000) != 0 &&
        (((uVar4 = v_tq_revlim_ac_flags, (uVar4 & 0x8000) != 0 ||
          (uVar4 = DAT_00f85e, (uVar4 & 0x20) != 0)) &&
         (uVar4 = v_mon_flags_fd18, (uVar4 & 0x2000) == 0)))))) {
      uVar5 = 0x10;
      uVar4 = v_diag_hist_flags;
      if (((uVar4 & 1) != 0) && (uVar4 = DAT_00f85e, (uVar4 & 0x20) != 0)) {
        uVar4 = DAT_00f858;
        if ((uVar4 & 0x20) == 0) {
          uVar4 = DAT_00f85a;
          if (((uVar4 & 0x20) != 0) || (uVar4 = DAT_00f85c, (uVar4 & 0x20) != 0)) {
            uVar5 = 0x12;
            uVar4 = DAT_00f85a;
            DAT_00f85a = uVar4 & 0xffdf;
            uVar4 = DAT_00f85c;
            DAT_00f85c = uVar4 & 0xffdf;
          }
        }
        else {
          uVar5 = 0x11;
          uVar4 = DAT_00f858;
          DAT_00f858 = uVar4 & 0xffdf;
        }
      }
    }
    else {
      uVar4 = DAT_00f858;
      DAT_00f858 = uVar4 & 0xffdf;
      uVar4 = DAT_00f85a;
      DAT_00f85a = uVar4 & 0xffdf;
      uVar4 = DAT_00f85c;
      DAT_00f85c = uVar4 & 0xffdf;
      uVar5 = 0;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar5 >> 4) << 4;
    if (uVar5 >> 4 == 0) {
      uVar4 = *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((uVar5 & 0xf) != 0)) {
        obd_fault_report_deb(0x56,uVar5,DAT_0f1707,DAT_0f175d,1);
        uVar4 = PSW;
        cVar3 = (char)((uVar4 & 0x40) >> 6);
      }
      else {
        cVar3 = '\0';
      }
      uVar4 = (ushort)cVar3;
    }
    uVar1 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar1 = v_mon_flags_fd18;
    uVar2 = PSW;
    uVar5 = v_mon_flags_fd18;
    v_mon_flags_fd18 = uVar5 & 0xfffe | (uVar2 & 0x40) >> 6;
  }
  else {
    *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) & 0xffef;
    uVar4 = *(ushort *)((uint3)((ushort)PTR_DAT_092678 & 0x3fff) + 0xf0000) >> 8 & 1;
    uVar1 = PSW;
    uVar5 = PSW;
    uVar2 = PSW;
    PSW = uVar2 & 0xffbf | ((uVar5 & 8) >> 3 ^ 1) << 6;
    uVar1 = v_mon_flags_fd18;
    uVar2 = PSW;
    uVar5 = v_mon_flags_fd18;
    v_mon_flags_fd18 = uVar5 & 0xfffe | (uVar2 & 0x40) >> 6;
  }
  return uVar4;
}


/* ---- disassembly ----
09d44e  mov [-r0],r9
09d450  mov [-r0],r6
09d452  calls 0x09d890
09d456  mov r6,0xf860
09d45a  and r6,#0x20
09d45e  cmp r6,#0x0
09d460  jmpr cc_NE,0x09d4a2
09d462  jb 0xfdf2.0x0,0x09d4a2
09d466  jb 0xfd18.0x1,0x09d4a2
09d46a  jb 0xfd18.0xd,0x09d4a2
09d46e  jnb 0xfdaa.0xe,0x09d4a2
09d472  jb 0xfd18.0x3,0x09d47a
09d476  bset 0xfd96.0xf
09d478  jmpr cc_UC,0x09d49e
09d47a  LAB_09d47a: jb 0xfd96.0xf,0x09d49c
09d47e  mov r4,0xfb50
09d482  cmp r4,0x214c
09d486  jmpr cc_NC,0x09d48c
09d488  bclr 0xfd18.0x1
09d48a  jmpr cc_UC,0x09d49e
09d48c  LAB_09d48c: jnb 0xfd98.0x0,0x09d496
09d490  bclr 0xfd98.0x0
09d492  bclr 0xfd18.0x2
09d494  jmpr cc_UC,0x09d498
09d496  LAB_09d496: bset 0xfd18.0x2
09d498  LAB_09d498: bset 0xfd18.0x1
09d49a  jmpr cc_UC,0x09d49e
09d49c  LAB_09d49c: bclr 0xfd18.0x1
09d49e  LAB_09d49e: bmov 0xfd18.0x3,0xfd96.0xf
09d4a2  LAB_09d4a2: cmp r6,#0x0
09d4a4  jmpa cc_NE,0x09d624
09d4a8  jnb 0xfd18.0x1,0x09d528
09d4ac  jb 0xfd18.0x2,0x09d528
09d4b0  mov r4,0x6678
09d4b4  mov r5,[r4]
09d4b6  shr r5,#0x5
09d4b8  and r5,#0x1
09d4ba  cmp r5,#0x0
09d4bc  bmovn 0xff10.0x6,0xff10.0x3
09d4c0  jb 0xff10.0x6,0x09d528
09d4c4  mov r9,#0x10
09d4c8  mov r5,[r4]
09d4ca  bfldl r5,#0x10,#0x10
09d4ce  mov [r4],r5
09d4d0  mov r4,#0x1
09d4d2  cmp r4,#0x0
09d4d4  jmpr cc_EQ,0x09d50e
09d4d6  jmpr cc_UC,0x09d4d8
09d4d8  LAB_09d4d8: mov r4,0x6678
09d4dc  mov r5,[r4]
09d4de  jnb r5.0x9,0x09d4f0
09d4e2  jmpr cc_UC,0x09d4e4
09d4e4  LAB_09d4e4: mov r4,#0x1
09d4e6  cmp r4,#0x0
09d4e8  jmpr cc_NE,0x09d4ec
09d4ea  jmpr cc_UC,0x09d4f0
09d4ec  LAB_09d4ec: movb RL4,#0x0
09d4ee  jmpr cc_UC,0x09d50a
09d4f0  LAB_09d4f0: mov r4,#0x1
09d4f2  mov [-r0],r4
09d4f4  mov r12,#0x56
09d4f8  mov r13,r9
09d4fa  mov r14,r4
09d4fc  mov r15,r4
09d4fe  calls 0x0ae28c
09d502  add r0,#0x2
09d504  movb RL4,#0x0
09d506  bmov r4.0x0,0xff10.0x6
09d50a  LAB_09d50a: movbs r4,RL4
09d50c  jmpr cc_UC,0x09d51a
09d50e  LAB_09d50e: mov r4,0x6678
09d512  mov r5,[r4]
09d514  shr r5,#0x8
09d516  and r5,#0x1
09d518  mov r4,r5
09d51a  LAB_09d51a: cmp r4,#0x0
09d51c  bmovn 0xff10.0x6,0xff10.0x3
09d520  bmov 0xfd18.0x0,0xff10.0x6
09d524  jmpa cc_UC,0x09d68a
09d528  LAB_09d528: jnb 0xfdf2.0x0,0x09d544
09d52c  jnb 0xfdaa.0xe,0x09d59c
09d530  jb 0xfd14.0xf,0x09d540
09d534  mov r4,0xf85e
09d538  and r4,#0x20
09d53c  cmp r4,#0x0
09d53e  jmpr cc_EQ,0x09d59c
09d540  LAB_09d540: jb 0xfd18.0xd,0x09d59c
09d544  LAB_09d544: mov r9,#0x10
09d548  jnb 0xfdf2.0x0,0x09d5ae
09d54c  mov r4,0xf85e
09d550  and r4,#0x20
09d554  cmp r4,#0x0
09d556  jmpr cc_EQ,0x09d5ae
09d558  mov r4,0xf858
09d55c  and r4,#0x20
09d560  cmp r4,#0x0
09d562  jmpr cc_EQ,0x09d572
09d564  mov r9,#0x11
09d568  mov r4,#0xffdf
09d56c  and 0xf858,r4
09d570  jmpr cc_UC,0x09d5ae
09d572  LAB_09d572: mov r4,0xf85a
09d576  and r4,#0x20
09d57a  cmp r4,#0x0
09d57c  jmpr cc_NE,0x09d58a
09d57e  mov r4,0xf85c
09d582  and r4,#0x20
09d586  cmp r4,#0x0
09d588  jmpr cc_EQ,0x09d5ae
09d58a  LAB_09d58a: mov r9,#0x12
09d58e  mov r4,#0xffdf
09d592  and 0xf85a,r4
09d596  and 0xf85c,r4
09d59a  jmpr cc_UC,0x09d5ae
09d59c  LAB_09d59c: mov r4,#0xffdf
09d5a0  and 0xf858,r4
09d5a4  and 0xf85a,r4
09d5a8  and 0xf85c,r4
09d5ac  mov r9,#0x0
09d5ae  LAB_09d5ae: mov r4,#0x10
09d5b2  and r4,r9
09d5b4  shr r4,#0x4
09d5b6  mov r5,0x6678
09d5ba  and r4,#0x1
09d5bc  shl r4,#0x4
09d5be  mov r2,[r5]
09d5c0  and r2,#0xffef
09d5c4  or r2,r4
09d5c6  shr r4,#0x4
09d5c8  mov [r5],r2
09d5ca  cmp r4,#0x0
09d5cc  jmpr cc_EQ,0x09d60c
09d5ce  jmpr cc_UC,0x09d5d0
09d5d0  LAB_09d5d0: mov r4,0x6678
09d5d4  mov r5,[r4]
09d5d6  jnb r5.0x9,0x09d5ea
09d5da  jmpr cc_UC,0x09d5dc
09d5dc  LAB_09d5dc: mov r4,#0xf
09d5de  and r4,r9
09d5e0  cmp r4,#0x0
09d5e2  jmpr cc_NE,0x09d5ea
09d5e4  jmpr cc_UC,0x09d5e6
09d5e6  LAB_09d5e6: movb RL4,#0x0
09d5e8  jmpr cc_UC,0x09d608
09d5ea  LAB_09d5ea: mov r4,#0x1
09d5ec  mov [-r0],r4
09d5ee  mov r12,#0x56
09d5f2  mov r13,r9
09d5f4  movbz r14,0x1707
09d5f8  movbz r15,0x175d
09d5fc  calls 0x0ae28c
09d600  add r0,#0x2
09d602  movb RL4,#0x0
09d604  bmov r4.0x0,0xff10.0x6
09d608  LAB_09d608: movbs r4,RL4
09d60a  jmpr cc_UC,0x09d618
09d60c  LAB_09d60c: mov r4,0x6678
09d610  mov r5,[r4]
09d612  shr r5,#0x8
09d614  and r5,#0x1
09d616  mov r4,r5
09d618  LAB_09d618: cmp r4,#0x0
09d61a  bmovn 0xff10.0x6,0xff10.0x3
09d61e  bmov 0xfd18.0x0,0xff10.0x6
09d622  jmpr cc_UC,0x09d68a
09d624  LAB_09d624: mov r9,#0x0
09d626  mov r4,0x6678
09d62a  mov r5,[r4]
09d62c  and r5,#0xffef
09d630  mov [r4],r5
09d632  mov r4,#0x0
09d634  cmp r4,#0x0
09d636  jmpr cc_EQ,0x09d674
09d638  jmpr cc_UC,0x09d63a
09d63a  LAB_09d63a: mov r4,0x6678
09d63e  mov r5,[r4]
09d640  jnb r5.0x9,0x09d652
09d644  jmpr cc_UC,0x09d646
09d646  LAB_09d646: mov r4,#0x1
09d648  cmp r4,#0x0
09d64a  jmpr cc_NE,0x09d64e
09d64c  jmpr cc_UC,0x09d652
09d64e  LAB_09d64e: movb RL4,#0x0
09d650  jmpr cc_UC,0x09d670
09d652  LAB_09d652: mov r4,#0x1
09d654  mov [-r0],r4
09d656  mov r12,#0x56
09d65a  mov r13,r9
09d65c  movbz r14,0x1707
09d660  movbz r15,0x175d
09d664  calls 0x0ae28c
09d668  add r0,#0x2
09d66a  movb RL4,#0x0
09d66c  bmov r4.0x0,0xff10.0x6
09d670  LAB_09d670: movbs r4,RL4
09d672  jmpr cc_UC,0x09d680
09d674  LAB_09d674: mov r4,0x6678
09d678  mov r5,[r4]
09d67a  shr r5,#0x8
09d67c  and r5,#0x1
09d67e  mov r4,r5
09d680  LAB_09d680: cmp r4,#0x0
09d682  bmovn 0xff10.0x6,0xff10.0x3
09d686  bmov 0xfd18.0x0,0xff10.0x6
09d68a  LAB_09d68a: mov r6,[r0+]
09d68c  mov r9,[r0+]
09d68e  rets
*/

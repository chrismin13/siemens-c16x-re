// cat_diag_steady_state @ 0cdcda  (442 bytes)

/* WARNING: Removing unreachable block (ram,0x0cde38) */
/* WARNING: Removing unreachable block (ram,0x0cde3e) */
/* WARNING: Removing unreachable block (ram,0x0cde3c) */
/* Called by lam_task_1f_ctrl_adapt (0c4a30): checks steady-state RPM (0xD1D8), load (0xD1DA),
   lambda integrator ([bank+0x168]), air mass (>0xF1B7A), and stability score -> 0xFDB4.8 */

void cat_diag_steady_state(void)

{
  short sVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  ushort uVar5;
  ushort uVar6;
  bool bVar7;
  
  sVar1 = v_lam_bank_ptr;
  uVar6 = v_eng_state_flags;
  if ((((uVar6 & 0x100) == 0) && (uVar6 = v_eng_state_flags, (uVar6 & 0x200) == 0)) &&
     (uVar6 = DAT_00fdaa, (uVar6 & 0x1000) != 0)) {
    uVar6 = sVar1 + 0x168;
    uVar4 = lib_lerp_s16(*(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000),
                         *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000),DAT_0f1b14);
    *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = uVar4;
    uVar5 = lib_absdiff_s16(*(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000),
                            *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000));
    bVar7 = uVar5 < DAT_0f1b1a;
    if (bVar7) {
      uVar6 = v_lam_purge_flags;
      v_lam_purge_flags = uVar6 | 0x200;
    }
    else {
      *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
           *(undefined2 *)((uint3)(sVar1 + 8U & 0x3fff) + 0xf0000);
      uVar6 = v_lam_purge_flags;
      v_lam_purge_flags = uVar6 & 0xfdff;
    }
    uVar6 = v_lam_flags_a;
    if ((uVar6 & 8) == 0) {
      uVar2 = DAT_00d1d8;
      uVar4 = v_rpm_u16;
      uVar4 = lib_lerp_u16(uVar2,uVar4,DAT_0f1c98);
      DAT_00d1d8 = uVar4;
      uVar2 = DAT_00d1da;
      uVar4 = v_air_charge;
      uVar4 = lib_lerp_u16(uVar2,uVar4,DAT_0f1b56);
      DAT_00d1da = uVar4;
      uVar4 = v_rpm_u16;
      uVar2 = DAT_00d1d8;
      uVar6 = lib_absdiff_u16(uVar4,uVar2);
      if (uVar6 < DAT_0f1cc0) {
        uVar6 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar6 | 0x40;
      }
      else {
        uVar4 = v_rpm_u16;
        DAT_00d1d8 = uVar4;
        uVar6 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar6 & 0xffbf;
      }
      uVar4 = v_air_charge;
      uVar2 = DAT_00d1da;
      uVar6 = lib_absdiff_u16(uVar4,uVar2);
      if (uVar6 < DAT_0f1b6a) {
        uVar6 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar6 | 0x80;
      }
      else {
        uVar4 = v_air_charge;
        DAT_00d1da = uVar4;
        uVar6 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar6 & 0xff7f;
      }
    }
    if (((bVar7) && (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x80) != 0)) &&
       (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x40) != 0)) {
      uVar6 = sVar1 + 0x16e;
      if (*(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000) <= DAT_0f1b7a) {
        uVar4 = v_air_maf_pi_ref;
        uVar4 = lib_mul_u16_shr16(uVar4,0x199);
        uVar4 = lib_add_sat_u16(*(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000),uVar4);
        *(undefined2 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = uVar4;
        if (*(ushort *)((uint3)(uVar6 & 0x3fff) + 0xf0000) <= DAT_0f1b7a) {
          bVar7 = false;
        }
      }
    }
    else {
      *(undefined2 *)((uint3)(sVar1 + 0x16eU & 0x3fff) + 0xf0000) = 0;
    }
    if (((bVar7) && (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x40) != 0)) &&
       (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x80) != 0)) {
      uVar3 = DAT_00e33c;
      uVar5 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar1 + 0x16aU & 0x3fff) + 0xf0000),uVar3);
      uVar6 = sVar1 + 0x16c;
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) + '\x01';
      if (DAT_0f2038 < *(byte *)((uint3)(uVar6 & 0x3fff) + 0xf0000)) {
        *(undefined1 *)((uint3)(uVar6 & 0x3fff) + 0xf0000) = 0;
        uVar5 = lib_sub_sat_u16(uVar5,DAT_0f2035);
      }
      if (DAT_0f2048 < DAT_0f2046) {
        if (DAT_0f2046 < uVar5) {
          bVar7 = false;
        }
      }
      else {
        bVar7 = true;
      }
      *(ushort *)((uint3)(sVar1 + 0x16aU & 0x3fff) + 0xf0000) = uVar5;
    }
    else {
      *(undefined2 *)((uint3)(sVar1 + 0x16aU & 0x3fff) + 0xf0000) = 0;
      *(undefined1 *)((uint3)(sVar1 + 0x16cU & 0x3fff) + 0xf0000) = 0;
    }
    if (((bVar7) && (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x40) != 0)) &&
       (uVar6 = v_mon_flags_fd5c, (uVar6 & 0x80) != 0)) {
      uVar6 = v_lam_purge_flags;
      v_lam_purge_flags = uVar6 | 0x100;
    }
    else {
      uVar6 = v_lam_purge_flags;
      v_lam_purge_flags = uVar6 & 0xfeff;
    }
  }
  else {
    uVar4 = v_rpm_u16;
    DAT_00d1d8 = uVar4;
    uVar4 = v_air_charge;
    DAT_00d1da = uVar4;
    uVar4 = DAT_00ce30;
    DAT_00cf90 = uVar4;
  }
  return;
}


/* ---- disassembly ----
0cdcda  mov [-r0],r9
0cdcdc  mov [-r0],r8
0cdcde  mov [-r0],r7
0cdce0  mov [-r0],r6
0cdce2  mov r8,0xd008
0cdce6  jnb 0xfd30.0x8,0x0cdcee
0cdcea  jmpa cc_UC,0x0cde72
0cdcee  LAB_0cdcee: jnb 0xfd30.0x9,0x0cdcf6
0cdcf2  jmpa cc_UC,0x0cde72
0cdcf6  LAB_0cdcf6: jb 0xfdaa.0xc,0x0cdcfe
0cdcfa  jmpa cc_UC,0x0cde72
0cdcfe  LAB_0cdcfe: mov r6,r8
0cdd00  add r6,#0x168
0cdd04  mov r12,[r6]
0cdd06  mov r4,r8
0cdd08  add r4,#0x8
0cdd0c  mov r13,[r4]
0cdd0e  mov r14,0x1b14
0cdd12  calls 0x0985e2
0cdd16  mov [r6],r4
0cdd18  mov r12,[r8+#0x8]
0cdd1c  mov r13,[r6]
0cdd1e  calls 0x09905a
0cdd22  mov r7,r4
0cdd24  cmp r7,0x1b1a
0cdd28  jmpr cc_NC,0x0cdd30
0cdd2a  bset r9.0x0
0cdd2c  bset 0xfdb4.0x9
0cdd2e  jmpr cc_UC,0x0cdd3a
0cdd30  LAB_0cdd30: mov r4,[r8+#0x8]
0cdd34  mov [r6],r4
0cdd36  bclr r9.0x0
0cdd38  bclr 0xfdb4.0x9
0cdd3a  LAB_0cdd3a: jb 0xfd4a.0x3,0x0cdda6
0cdd3e  mov r12,0xd1d8
0cdd42  mov r13,0xd198
0cdd46  mov r14,0x1c98
0cdd4a  calls 0x098580
0cdd4e  mov 0xd1d8,r4
0cdd52  mov r12,0xd1da
0cdd56  mov r13,0xd046
0cdd5a  mov r14,0x1b56
0cdd5e  calls 0x098580
0cdd62  mov 0xd1da,r4
0cdd66  mov r12,0xd198
0cdd6a  mov r13,0xd1d8
0cdd6e  calls 0x099070
0cdd72  cmp r4,0x1cc0
0cdd76  jmpr cc_NC,0x0cdd7c
0cdd78  bset 0xfd5c.0x6
0cdd7a  jmpr cc_UC,0x0cdd86
0cdd7c  LAB_0cdd7c: mov r4,0xd198
0cdd80  mov 0xd1d8,r4
0cdd84  bclr 0xfd5c.0x6
0cdd86  LAB_0cdd86: mov r12,0xd046
0cdd8a  mov r13,0xd1da
0cdd8e  calls 0x099070
0cdd92  cmp r4,0x1b6a
0cdd96  jmpr cc_NC,0x0cdd9c
0cdd98  bset 0xfd5c.0x7
0cdd9a  jmpr cc_UC,0x0cdda6
0cdd9c  LAB_0cdd9c: mov r4,0xd046
0cdda0  mov 0xd1da,r4
0cdda4  bclr 0xfd5c.0x7
0cdda6  LAB_0cdda6: jnb r9.0x0,0x0cdde2
0cddaa  jnb 0xfd5c.0x7,0x0cdde2
0cddae  jnb 0xfd5c.0x6,0x0cdde2
0cddb2  mov r6,r8
0cddb4  add r6,#0x16e
0cddb8  mov r4,[r6]
0cddba  cmp r4,0x1b7a
0cddbe  jmpr cc_UGT,0x0cdde8
0cddc0  mov r12,0xd0da
0cddc4  mov r13,#0x199
0cddc8  calls 0x098c20
0cddcc  mov r13,r4
0cddce  mov r12,[r6]
0cddd0  calls 0x09854e
0cddd4  mov [r6],r4
0cddd6  mov r4,[r6]
0cddd8  cmp r4,0x1b7a
0cdddc  jmpr cc_UGT,0x0cdde8
0cddde  bclr r9.0x0
0cdde0  jmpr cc_UC,0x0cdde8
0cdde2  LAB_0cdde2: mov r4,#0x0
0cdde4  mov [r8+#0x16e],r4
0cdde8  LAB_0cdde8: jnb r9.0x0,0x0cde52
0cddec  jnb 0xfd5c.0x6,0x0cde52
0cddf0  jnb 0xfd5c.0x7,0x0cde52
0cddf4  mov r6,r8
0cddf6  add r6,#0x16a
0cddfa  mov r12,[r6]
0cddfc  movbz r13,0xe33c
0cde00  calls 0x09854e
0cde04  mov r7,r4
0cde06  mov r1,r8
0cde08  add r1,#0x16c
0cde0c  movb RL4,[r1]
0cde0e  addb RL4,#0x1
0cde10  movb [r1],RL4
0cde12  movb RL4,[r1]
0cde14  cmpb RL4,0x2038
0cde18  jmpr cc_ULE,0x0cde2a
0cde1a  movb RL4,#0x0
0cde1c  movb [r1],RL4
0cde1e  mov r12,r7
0cde20  movbz r13,0x2035
0cde24  calls 0x09909e
0cde28  mov r7,r4
0cde2a  LAB_0cde2a: mov r4,0x2048
0cde2e  cmp r4,0x2046
0cde32  jmpr cc_NC,0x0cde4c
0cde34  jb r9.0x0,0x0cde42
0cde38  cmp r7,0x2048
0cde3c  jmpr cc_UGT,0x0cde4e
0cde3e  bset r9.0x0
0cde40  jmpr cc_UC,0x0cde4e
0cde42  LAB_0cde42: cmp r7,0x2046
0cde46  jmpr cc_ULE,0x0cde4e
0cde48  bclr r9.0x0
0cde4a  jmpr cc_UC,0x0cde4e
0cde4c  LAB_0cde4c: bset r9.0x0
0cde4e  LAB_0cde4e: mov [r6],r7
0cde50  jmpr cc_UC,0x0cde5e
0cde52  LAB_0cde52: mov r4,#0x0
0cde54  mov [r8+#0x16a],r4
0cde58  movb RL4,#0x0
0cde5a  movb [r8+#0x16c],RL4
0cde5e  LAB_0cde5e: jnb r9.0x0,0x0cde6e
0cde62  jnb 0xfd5c.0x6,0x0cde6e
0cde66  jnb 0xfd5c.0x7,0x0cde6e
0cde6a  bset 0xfdb4.0x8
0cde6c  jmpr cc_UC,0x0cde8a
0cde6e  LAB_0cde6e: bclr 0xfdb4.0x8
0cde70  jmpr cc_UC,0x0cde8a
0cde72  LAB_0cde72: mov r4,0xd198
0cde76  mov 0xd1d8,r4
0cde7a  mov r5,0xd046
0cde7e  mov 0xd1da,r5
0cde82  mov r2,0xce30
0cde86  mov 0xcf90,r2
0cde8a  LAB_0cde8a: mov r6,[r0+]
0cde8c  mov r7,[r0+]
0cde8e  mov r8,[r0+]
0cde90  mov r9,[r0+]
0cde92  rets
*/

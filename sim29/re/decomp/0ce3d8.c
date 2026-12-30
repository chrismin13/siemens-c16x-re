// lam_trim_diag_20ms @ 0ce3d8  (398 bytes)

/* Task 0x2F (10 ms, toggles 0xFD5C.11 -> 20 ms): sums STFT/2 + LTFT_add/2 + LTFT_mul (0xCE2C/46/3C)
   vs rich/lean limits 0xF1B0E/0xF1B12, reports DTC 0x72 (P0171/P0172) via 0ae4fc + IUPR 0b1518 */

void lam_trim_diag_20ms(void)

{
  byte bVar1;
  ushort uVar2;
  undefined2 uVar3;
  short sVar4;
  short sVar5;
  char cVar6;
  ushort uVar7;
  bool bVar8;
  
  uVar7 = v_mon_flags_fd5c;
  if ((uVar7 & 0x800) != 0) {
    uVar7 = v_ign_flags_a;
    if ((((((uVar7 & 0x80) == 0) && (bVar1 = DAT_00c283, bVar1 < DAT_0f1dd5)) &&
         (uVar7 = v_ign_flags_a, (uVar7 & 0x100) == 0)) &&
        ((bVar1 = v_rpm_u8, DAT_0f1cff < bVar1 && (bVar1 = v_air_charge._1_1_, DAT_0f1ba4 < bVar1)))
        ) && ((bVar1 = v_ect, DAT_0f1f55 < bVar1 &&
              ((uVar7 = v_air_p_ambient, DAT_0f1808 < uVar7 && (bVar1 = v_iat, DAT_0f200e < bVar1)))
              ))) {
      bVar8 = true;
    }
    else {
      bVar8 = false;
    }
    uVar7 = 0;
    if (((bVar8) && (uVar2 = v_mon_flags_fd5c, (uVar2 & 0x200) == 0)) &&
       (uVar2 = v_lam_bank1_struct, (uVar2 & 1) != 0)) {
      sVar5 = v_lam_pi_out;
      sVar4 = v_lam_ltft_mult;
      uVar3 = DAT_00ce3c;
      sVar5 = lib_add3_sat_s16(sVar5 >> 1,sVar4 >> 1,uVar3);
      if (sVar5 < c_lam_trim_rich_lim) {
        if (c_lam_trim_lean_lim < sVar5) {
          uVar7 = 0x90;
          cVar6 = '\0';
        }
        else {
          cVar6 = '\x01';
          uVar7 = DAT_00d1e0;
          if (DAT_0f1eee < uVar7) {
            uVar7 = v_mon_flags_fd5c;
            v_mon_flags_fd5c = uVar7 | 0x400;
            uVar7 = 0x71;
          }
          else {
            sVar5 = DAT_00d1e0;
            DAT_00d1e0 = sVar5 + 1;
            uVar7 = 0x91;
            cVar6 = '\x01';
          }
        }
      }
      else {
        cVar6 = '\x02';
        uVar7 = DAT_00d1de;
        if (DAT_0f1eea < uVar7) {
          uVar7 = v_mon_flags_fd5c;
          v_mon_flags_fd5c = uVar7 | 0x400;
          uVar7 = 0x72;
        }
        else {
          sVar5 = DAT_00d1de;
          DAT_00d1de = sVar5 + 1;
          uVar7 = 0x92;
        }
      }
      if ((cVar6 != '\0') && (uVar2 = DAT_00d1e2, uVar2 == DAT_0f1ef2)) {
        DAT_00d1e4 = DAT_0f1ef2;
      }
      if (((cVar6 != '\0') || (uVar2 = DAT_00d1e2, uVar2 < DAT_0f1ef2)) &&
         (sVar5 = DAT_00d1e2, sVar5 != 0)) {
        DAT_00d1e2 = sVar5 + -1;
      }
      sVar5 = DAT_00d1e4;
      if (sVar5 == 0) {
        DAT_00d1e4 = DAT_0f1ef2;
        uVar2 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar2 | 0x400;
        uVar7 = uVar7 | 0x20;
      }
      else {
        DAT_00d1e4 = sVar5 + -1;
        uVar2 = v_mon_flags_fd5c;
        v_mon_flags_fd5c = uVar2 & 0xfbff;
      }
      sVar5 = DAT_00d1e2;
      if ((sVar5 == 0) && (cVar6 == '\0')) {
        DAT_00d1de = 0;
        DAT_00d1e0 = 0;
        DAT_00d1e2 = DAT_0f1ef2;
      }
    }
    else {
      uVar2 = v_mon_flags_fd5c;
      v_mon_flags_fd5c = uVar2 & 0xfbff;
      uVar2 = v_eng_state_flags;
      if ((uVar2 & 0x100) != 0) {
        DAT_00d1de = 0;
        DAT_00d1e0 = 0;
        DAT_00d1e2 = DAT_0f1ef2;
        DAT_00d1e4 = DAT_0f1ef2;
      }
    }
    obd_fault_report_imm(0x72,uVar7,1);
    uVar3 = v_mon_flags_fd5c;
    uVar2 = PSW;
    uVar7 = v_mon_flags_fd5c;
    v_mon_flags_fd5c = uVar7 & 0xfdff | ((uVar2 & 0x40) >> 6) << 9;
    uVar7 = v_eng_state_flags;
    if ((uVar7 & 0x100) == 0) {
      obd_simcond_fuel_eval();
    }
  }
  uVar7 = v_mon_flags_fd5c;
  uVar2 = v_mon_flags_fd5c;
  v_mon_flags_fd5c = uVar2 & 0xf7ff | ((uVar7 & 0x800) >> 0xb ^ 1) << 0xb;
  return;
}


/* ---- disassembly ----
0ce3d8  mov [-r0],r9
0ce3da  mov [-r0],r8
0ce3dc  mov [-r0],r7
0ce3de  mov [-r0],r6
0ce3e0  jb 0xfd5c.0xb,0x0ce3e8
0ce3e4  jmpa cc_UC,0x0ce558
0ce3e8  LAB_0ce3e8: jb 0xfd38.0x7,0x0ce430
0ce3ec  movb RL4,0xc283
0ce3f0  cmpb RL4,0x1dd5
0ce3f4  jmpr cc_NC,0x0ce430
0ce3f6  jb 0xfd38.0x8,0x0ce430
0ce3fa  movb RL5,0xe2c0
0ce3fe  cmpb RL5,0x1cff
0ce402  jmpr cc_ULE,0x0ce430
0ce404  movb RL3,0xd047
0ce408  cmpb RL3,0x1ba4
0ce40c  jmpr cc_ULE,0x0ce430
0ce40e  movb RL2,0xe30e
0ce412  cmpb RL2,0x1f55
0ce416  jmpr cc_ULE,0x0ce430
0ce418  mov r4,0xd0d8
0ce41c  cmp r4,0x1808
0ce420  jmpr cc_ULE,0x0ce430
0ce422  movb RL4,0xe311
0ce426  cmpb RL4,0x200e
0ce42a  jmpr cc_ULE,0x0ce430
0ce42c  bset r9.0x0
0ce42e  jmpr cc_UC,0x0ce432
0ce430  LAB_0ce430: bclr r9.0x0
0ce432  LAB_0ce432: mov r8,#0x0
0ce434  movb RL6,#0x0
0ce436  jb r9.0x0,0x0ce43e
0ce43a  jmpa cc_UC,0x0ce522
0ce43e  LAB_0ce43e: jnb 0xfd5c.0x9,0x0ce446
0ce442  jmpa cc_UC,0x0ce522
0ce446  LAB_0ce446: mov r4,0xce28
0ce44a  and r4,#0x1
0ce44c  cmp r4,#0x0
0ce44e  jmpr cc_EQ,0x0ce522
0ce450  mov r12,0xce2c
0ce454  ashr r12,#0x1
0ce456  mov r13,0xce46
0ce45a  ashr r13,#0x1
0ce45c  mov r14,0xce3c
0ce460  calls 0x0984f2
0ce464  mov r7,r4
0ce466  cmp r7,0x1b0e
0ce46a  jmpr cc_SLT,0x0ce48a
0ce46c  movb RL6,#0x2
0ce46e  mov r4,0xd1de
0ce472  cmp r4,0x1eea
0ce476  jmpr cc_ULE,0x0ce480
0ce478  bset 0xfd5c.0xa
0ce47a  mov r8,#0x72
0ce47e  jmpr cc_UC,0x0ce4b2
0ce480  LAB_0ce480: sub 0xd1de,0xff1e
0ce484  mov r8,#0x92
0ce488  jmpr cc_UC,0x0ce4b2
0ce48a  LAB_0ce48a: cmp r7,0x1b12
0ce48e  jmpr cc_SGT,0x0ce4ae
0ce490  movb RL6,#0x1
0ce492  mov r4,0xd1e0
0ce496  cmp r4,0x1eee
0ce49a  jmpr cc_ULE,0x0ce4a4
0ce49c  bset 0xfd5c.0xa
0ce49e  mov r8,#0x71
0ce4a2  jmpr cc_UC,0x0ce4b2
0ce4a4  LAB_0ce4a4: sub 0xd1e0,0xff1e
0ce4a8  mov r8,#0x91
0ce4ac  jmpr cc_UC,0x0ce4b2
0ce4ae  LAB_0ce4ae: mov r8,#0x90
0ce4b2  LAB_0ce4b2: cmpb RL6,#0x0
0ce4b4  jmpr cc_EQ,0x0ce4c8
0ce4b6  mov r4,0xd1e2
0ce4ba  cmp r4,0x1ef2
0ce4be  jmpr cc_NE,0x0ce4c8
0ce4c0  mov r5,0x1ef2
0ce4c4  mov 0xd1e4,r5
0ce4c8  LAB_0ce4c8: cmpb RL6,#0x0
0ce4ca  jmpr cc_NE,0x0ce4d6
0ce4cc  mov r4,0xd1e2
0ce4d0  cmp r4,0x1ef2
0ce4d4  jmpr cc_NC,0x0ce4e4
0ce4d6  LAB_0ce4d6: mov r4,0xd1e2
0ce4da  cmp r4,#0x0
0ce4dc  jmpr cc_ULE,0x0ce4e4
0ce4de  sub r4,#0x1
0ce4e0  mov 0xd1e2,r4
0ce4e4  LAB_0ce4e4: mov r4,0xd1e4
0ce4e8  cmp r4,#0x0
0ce4ea  jmpr cc_ULE,0x0ce4f6
0ce4ec  sub r4,#0x1
0ce4ee  mov 0xd1e4,r4
0ce4f2  bclr 0xfd5c.0xa
0ce4f4  jmpr cc_UC,0x0ce504
0ce4f6  LAB_0ce4f6: mov r4,0x1ef2
0ce4fa  mov 0xd1e4,r4
0ce4fe  bset 0xfd5c.0xa
0ce500  or r8,#0x20
0ce504  LAB_0ce504: mov r4,0xd1e2
0ce508  cmp r4,#0x0
0ce50a  jmpr cc_NE,0x0ce540
0ce50c  cmpb RL6,#0x0
0ce50e  jmpr cc_NE,0x0ce540
0ce510  mov 0xd1de,0xff1c
0ce514  mov 0xd1e0,0xff1c
0ce518  mov r5,0x1ef2
0ce51c  mov 0xd1e2,r5
0ce520  jmpr cc_UC,0x0ce540
0ce522  LAB_0ce522: bclr 0xfd5c.0xa
0ce524  jnb 0xfd30.0x8,0x0ce540
0ce528  mov 0xd1de,0xff1c
0ce52c  mov 0xd1e0,0xff1c
0ce530  mov r4,0x1ef2
0ce534  mov 0xd1e2,r4
0ce538  mov r5,0x1ef2
0ce53c  mov 0xd1e4,r5
0ce540  LAB_0ce540: mov r12,#0x72
0ce544  mov r13,r8
0ce546  mov r14,#0x1
0ce548  calls 0x0ae4fc
0ce54c  bmov 0xfd5c.0x9,0xff10.0x6
0ce550  jb 0xfd30.0x8,0x0ce558
0ce554  calls 0x0b1518
0ce558  LAB_0ce558: bxor 0xfd5c.0xb,0xfd1e.0x0
0ce55c  mov r6,[r0+]
0ce55e  mov r7,[r0+]
0ce560  mov r8,[r0+]
0ce562  mov r9,[r0+]
0ce564  rets
*/

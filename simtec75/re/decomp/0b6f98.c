// obd_fault_report @ 0b6f98  (688 bytes)

/* immediate fault report (id, sym 1..8/0) via table 0x90E90 -> 40-byte cal record, MIL bit 0x80 via
   obd_fault_mil_cond / 0xE24E.3 */

void obd_fault_report(ushort param_1,byte param_2)

{
  short sVar1;
  short *psVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  undefined1 extraout_RH1;
  ushort uVar6;
  undefined1 extraout_RH1_00;
  byte bVar7;
  byte bVar8;
  char cVar9;
  ushort uVar10;
  byte bVar11;
  
  v_flt_status_tmp = 0;
  psVar2 = (short *)((param_1 & 0xff) * 8 + 0x8e90);
  sVar1 = *(short *)((uint3)((ushort)psVar2 & 0x3fff) + 0x70000);
  if (param_2 == 0) {
    bVar7 = obd_fault_symptom_flags(param_1 & 0xff);
  }
  else {
    bVar7 = *(byte *)((uint3)(sVar1 + 0xf + (ushort)param_2 & 0x3fff) + 0x70000);
    if ((bVar7 & 1) == 0) {
      param_2 = 0;
    }
  }
  bVar8 = obd_fault_find_slot(param_1 & 0xff);
  uVar6 = CONCAT11(extraout_RH1,bVar8);
  uVar3 = (param_1 & 0xff) * 2 + 0xe24e;
  bVar11 = *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000);
  if ((bVar11 & 0x20) == 0) {
    if (((bVar7 & 1) != 0) &&
       ((bVar11 = bVar11 | 0x20, param_2 == 0 ||
        (uVar10 = obd_fault_symptom_flags(param_1 & 0xff), (uVar10 & 8) == 0)))) {
      uVar10 = ((param_1 & 0xff) >> 4) * 2 + 0xe1d0;
      *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
           *(ushort *)((uint3)(uVar10 & 0x3fff) + 0x70000) & ~(1 << (param_1 & 0xf));
    }
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) = bVar11;
  }
  if (((((v_eng_flags & 0x40) != 0) && ((bVar7 & 0x10) == 0)) || ((DAT_00fd2a & 2) != 0)) ||
     ((v_flt_count <= bVar8 && (param_2 == 0)))) {
    uVar3 = (param_1 & 0xff) + 0xc81d;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 0xdb;
    goto LAB_0b723a;
  }
  if (v_flt_count <= bVar8) {
    bVar8 = obd_fault_alloc_slot(param_1 & 0xff,param_2);
    uVar6 = CONCAT11(extraout_RH1_00,bVar8);
    if (v_flt_count <= bVar8) {
      if (param_2 == 0) {
        return;
      }
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
      DAT_00fd46 = DAT_00fd46 | 0x1000;
      v_flt_status_tmp = v_flt_status_tmp | 2;
      return;
    }
  }
  sVar5 = (uVar6 & 0xff) * 0x20;
  v_flt_status_tmp = (ushort)*(byte *)((uint3)(sVar5 + 0xd1feU & 0x3fff) + 0x70000);
  if (param_2 == 0) {
    uVar10 = (param_1 & 0xff) + 0xc81d;
    *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) & 0xdb;
    if (((v_obd_dc_flags & 2) != 0) && ((bVar11 & 0x20) != 0)) {
      *(undefined1 *)((uint3)(sVar5 + 0xd201U & 0x3fff) + 0x70000) = 0;
      *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(sVar5 + 0xd1ffU & 0x3fff) + 0x70000) & 0xfe;
    }
    if (*(char *)((uint3)(sVar5 + 0xd200U & 0x3fff) + 0x70000) == '\0') goto LAB_0b723a;
    if (((v_flt_status_tmp & 2) == 0) && ((v_flt_status_tmp & 0x10) == 0)) {
      obd_fault_delete_slot(uVar6 & 0xff);
      goto LAB_0b723a;
    }
    if ((v_flt_status_tmp & 2) != 0) {
      DAT_00fd46 = DAT_00fd46 | 0x1000;
      uVar6 = v_flt_status_tmp & 0xfffd;
      if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 8) == 0) {
        uVar6 = v_flt_status_tmp & 0xff7d;
      }
      v_flt_status_tmp = uVar6;
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
    }
    *(undefined1 *)((uint3)(sVar5 + 0xd200U & 0x3fff) + 0x70000) = 0;
  }
  else {
    *(undefined1 *)((uint3)(sVar5 + 0xd200U & 0x3fff) + 0x70000) =
         *(undefined1 *)((uint3)(sVar1 + 3U & 0x3fff) + 0x70000);
    if ((v_flt_status_tmp & 0x10) == 0) {
      v_flt_status_tmp = v_flt_status_tmp | 0x5a;
LAB_0b712e:
      v_obd_mon_inhibit = v_obd_mon_inhibit | 0x80;
      DAT_00fd46 = DAT_00fd46 | 0x1000;
      uVar10 = sVar5 + 0xd202;
      if (*(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) != -1) {
        *(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar10 & 0x3fff) + 0x70000) + '\x01';
      }
    }
    else if ((v_flt_status_tmp & 2) == 0) {
      v_flt_status_tmp = v_flt_status_tmp | 0x42;
      goto LAB_0b712e;
    }
    if ((v_obd_dc_flags & 0x20) != 0) {
      obd_fault_test_status_upd(param_1 & 0xff,param_2);
    }
    if (((((v_obd_dc_flags & 2) != 0) && ((bVar7 & 0x22) == 0x22)) && ((bVar11 & 0x20) != 0)) &&
       (uVar10 = sVar5 + 0xd1ff, (*(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) & 1) == 0)) {
      uVar4 = sVar5 + 0xd201;
      if (*(byte *)((uint3)(uVar4 & 0x3fff) + 0x70000) <
          *(byte *)((uint3)(sVar1 + 7U & 0x3fff) + 0x70000)) {
        *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
             *(char *)((uint3)(uVar4 & 0x3fff) + 0x70000) + '\x01';
      }
      *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) =
           *(byte *)((uint3)(uVar10 & 0x3fff) + 0x70000) | 1;
    }
    cVar9 = obd_fault_mil_cond(uVar6 & 0xff,uVar6);
    if ((cVar9 == '\0') && ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) & 8) == 0)) {
      v_flt_status_tmp = v_flt_status_tmp & 0xff7f;
    }
    else {
      v_flt_status_tmp = v_flt_status_tmp | 0x80;
    }
    if ((bVar7 & 8) == 0) {
      *(undefined1 *)((uint3)(sVar5 + 0xd203U & 0x3fff) + 0x70000) = c_flt_aging_cycles;
    }
    else {
      *(undefined1 *)((uint3)(sVar5 + 0xd203U & 0x3fff) + 0x70000) = c_flt_aging_cycles_b;
    }
    if (*(byte *)((uint3)(sVar5 + 0xd1fcU & 0x3fff) + 0x70000) != param_2) {
      *(byte *)((uint3)(sVar5 + 0xd1fcU & 0x3fff) + 0x70000) = param_2;
      *(undefined1 *)((uint3)(sVar5 + 0xd1fdU & 0x3fff) + 0x70000) =
           *(undefined1 *)((uint3)(*psVar2 + 7 + (ushort)param_2 & 0x3fff) + 0x70000);
    }
    uVar3 = (param_1 & 0xff) + 0xc81d;
    *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
         *(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) | 0x24;
  }
  *(byte *)((uint3)(sVar5 + 0xd1feU & 0x3fff) + 0x70000) =
       (byte)v_flt_status_tmp & 0xda | (&v_flt_id_flags)[param_1 & 0xff] & 0x25;
LAB_0b723a:
  obd_fault_count_active();
  return;
}


/* ---- disassembly ----
0b6f98  mov [-r0],r9
0b6f9a  mov [-r0],r8
0b6f9c  mov [-r0],r7
0b6f9e  mov [-r0],r6
0b6fa0  mov r2,r12
0b6fa2  mov r3,r13
0b6fa4  mov 0xfd9c,0xff1c
0b6fa8  mov r8,#0x8e90
0b6fac  movbz r12,RL2
0b6fae  shl r12,#0x3
0b6fb0  add r8,r12
0b6fb2  mov r9,[r8]
0b6fb4  cmpb RL3,#0x0
0b6fb6  jmpr cc_EQ,0x0b6fcc
0b6fb8  mov r12,r9
0b6fba  add r12,#0xf
0b6fbe  movbz r13,RL3
0b6fc0  add r12,r13
0b6fc2  movb RL7,[r12]
0b6fc4  jb r7.0x0,0x0b6fdc
0b6fc8  movb RL3,#0x0
0b6fca  jmpr cc_UC,0x0b6fdc
0b6fcc  LAB_0b6fcc: mov [-r0],r3
0b6fce  mov r6,r2
0b6fd0  movbz r12,RL2
0b6fd2  calls 0x0b74aa
0b6fd6  movb RL7,RL4
0b6fd8  mov r3,[r0+]
0b6fda  mov r2,r6
0b6fdc  LAB_0b6fdc: mov [-r0],r3
0b6fde  mov r6,r2
0b6fe0  movbz r12,RL2
0b6fe2  calls 0x0b7412
0b6fe6  movb RL1,RL4
0b6fe8  mov r3,[r0+]
0b6fea  mov r2,r6
0b6fec  mov r13,#0xe24e
0b6ff0  movbz r12,RL2
0b6ff2  shl r12,#0x1
0b6ff4  add r13,r12
0b6ff6  movb RL6,[r13]
0b6ff8  jb r6.0x5,0x0b7040
0b6ffc  jnb r7.0x0,0x0b703e
0b7000  bset r6.0x5
0b7002  cmpb RL3,#0x0
0b7004  jmpr cc_EQ,0x0b7020
0b7006  mov [-r0],r2
0b7008  mov [-r0],r3
0b700a  mov [-r0],r1
0b700c  mov [-r0],r13
0b700e  movbz r12,RL2
0b7010  calls 0x0b74aa
0b7014  mov r13,[r0+]
0b7016  mov r1,[r0+]
0b7018  mov r3,[r0+]
0b701a  mov r2,[r0+]
0b701c  jb r4.0x3,0x0b703e
0b7020  LAB_0b7020: mov r12,#0xe1d0
0b7024  movbz r4,RL2
0b7026  shr r4,#0x4
0b7028  shl r4,#0x1
0b702a  add r12,r4
0b702c  mov r14,[r12]
0b702e  movb RL4,RL2
0b7030  and r4,#0xf
0b7034  mov r15,#0x1
0b7036  shl r15,r4
0b7038  cpl r15
0b703a  and r14,r15
0b703c  mov [r12],r14
0b703e  LAB_0b703e: movb [r13],RL6
0b7040  LAB_0b7040: jnb 0xfdbe.0x6,0x0b704c
0b7044  jb r7.0x4,0x0b704c
0b7048  jmpa cc_UC,0x0b722a
0b704c  LAB_0b704c: jnb 0xfd2a.0x1,0x0b7054
0b7050  jmpa cc_UC,0x0b722a
0b7054  LAB_0b7054: cmpb RL1,0xc81a
0b7058  jmpr cc_C,0x0b7060
0b705a  cmpb RL3,#0x0
0b705c  jmpa cc_EQ,0x0b722a
0b7060  LAB_0b7060: cmpb RL1,0xc81a
0b7064  jmpr cc_C,0x0b7092
0b7066  mov [-r0],r2
0b7068  mov [-r0],r3
0b706a  mov [-r0],r13
0b706c  movbz r12,RL2
0b706e  movbz r13,RL3
0b7070  calls 0x0b7850
0b7074  movb RL1,RL4
0b7076  mov r13,[r0+]
0b7078  mov r3,[r0+]
0b707a  mov r2,[r0+]
0b707c  cmpb RL1,0xc81a
0b7080  jmpr cc_C,0x0b7092
0b7082  cmpb RL3,#0x0
0b7084  jmpa cc_EQ,0x0b723e
0b7088  bset 0xfd46.0xc
0b708a  bset 0xfd9c.0x1
0b708c  bset 0xfd44.0x7
0b708e  jmpa cc_UC,0x0b723e
0b7092  LAB_0b7092: mov r12,#0xd1fa
0b7096  movbz r14,RL1
0b7098  shl r14,#0x5
0b709a  add r12,r14
0b709c  mov r15,r12
0b709e  add r15,#0x4
0b70a0  movb RL4,[r15]
0b70a2  movbz r14,RL4
0b70a4  mov 0xfd9c,r14
0b70a8  cmpb RL3,#0x0
0b70aa  jmpr cc_NE,0x0b710c
0b70ac  mov r8,#0xc81d
0b70b0  movbz r9,RL2
0b70b2  add r8,r9
0b70b4  movb RL7,[r8]
0b70b6  andb RL7,#0xdb
0b70ba  movb [r8],RL7
0b70bc  jnb 0xfd60.0x1,0x0b70d4
0b70c0  jnb r6.0x5,0x0b70d4
0b70c4  movb RL6,#0x0
0b70c6  movb [r12+#0x7],RL6
0b70ca  mov r8,r12
0b70cc  add r8,#0x5
0b70ce  movb RL7,[r8]
0b70d0  bclr r7.0x0
0b70d2  movb [r8],RL7
0b70d4  LAB_0b70d4: mov r14,r12
0b70d6  add r14,#0x6
0b70d8  movb RL6,[r14]
0b70da  jmpa cc_EQ,0x0b723a
0b70de  jb 0xfd9c.0x1,0x0b70e6
0b70e2  jnb 0xfd9c.0x4,0x0b7100
0b70e6  LAB_0b70e6: jnb 0xfd9c.0x1,0x0b70f8
0b70ea  bset 0xfd46.0xc
0b70ec  bclr 0xfd9c.0x1
0b70ee  movb RL6,[r13]
0b70f0  jb r6.0x3,0x0b70f6
0b70f4  bclr 0xfd9c.0x7
0b70f6  LAB_0b70f6: bset 0xfd44.0x7
0b70f8  LAB_0b70f8: movb RL6,#0x0
0b70fa  movb [r14],RL6
0b70fc  jmpa cc_UC,0x0b7210
0b7100  LAB_0b7100: mov r8,r1
0b7102  movbz r12,RL1
0b7104  calls 0x0b7964
0b7108  jmpa cc_UC,0x0b723a
0b710c  LAB_0b710c: movb RL4,[r9+#0x3]
0b7110  movbz r14,RL4
0b7112  mov r4,r14
0b7114  movb [r12+#0x6],RL4
0b7118  jb 0xfd9c.0x4,0x0b7126
0b711c  bset 0xfd9c.0x1
0b711e  bset 0xfd9c.0x4
0b7120  bset 0xfd9c.0x6
0b7122  bset 0xfd9c.0x3
0b7124  jmpr cc_UC,0x0b712e
0b7126  LAB_0b7126: jb 0xfd9c.0x1,0x0b7146
0b712a  bset 0xfd9c.0x1
0b712c  bset 0xfd9c.0x6
0b712e  LAB_0b712e: bset 0xfd44.0x7
0b7130  bset 0xfd46.0xc
0b7132  mov r14,r12
0b7134  add r14,#0x8
0b7138  movb RL4,[r14]
0b713a  cmpb RL4,#0xff
0b713e  jmpr cc_NC,0x0b7146
0b7140  movb RL4,[r14]
0b7142  addb RL4,#0x1
0b7144  movb [r14],RL4
0b7146  LAB_0b7146: jnb 0xfd60.0x5,0x0b716a
0b714a  mov [-r0],r3
0b714c  mov [-r0],r1
0b714e  mov [-r0],r2
0b7150  mov [-r0],r13
0b7152  mov [-r0],r15
0b7154  mov [-r0],r12
0b7156  movbz r12,RL2
0b7158  movbz r13,RL3
0b715a  calls 0x0c8c7a
0b715e  mov r12,[r0+]
0b7160  mov r15,[r0+]
0b7162  mov r13,[r0+]
0b7164  mov r2,[r0+]
0b7166  mov r1,[r0+]
0b7168  mov r3,[r0+]
0b716a  LAB_0b716a: jnb 0xfd60.0x1,0x0b71a2
0b716e  movb RL4,RL7
0b7170  and r4,#0x22
0b7174  cmp r4,#0x22
0b7178  jmpr cc_NE,0x0b71a2
0b717a  jnb r6.0x5,0x0b71a2
0b717e  mov r14,r12
0b7180  add r14,#0x5
0b7182  movb RL6,[r14]
0b7184  jb r6.0x0,0x0b71a2
0b7188  mov r10,r12
0b718a  add r10,#0x7
0b718c  movb RL6,[r10]
0b718e  movb RL4,[r9+#0x7]
0b7192  cmpb RL6,RL4
0b7194  jmpr cc_NC,0x0b719c
0b7196  movb RL6,[r10]
0b7198  addb RL6,#0x1
0b719a  movb [r10],RL6
0b719c  LAB_0b719c: movb RL6,[r14]
0b719e  bset r6.0x0
0b71a0  movb [r14],RL6
0b71a2  LAB_0b71a2: mov r9,r2
0b71a4  mov r6,r3
0b71a6  mov [-r0],r1
0b71a8  mov [-r0],r15
0b71aa  mov [-r0],r13
0b71ac  mov [-r0],r12
0b71ae  movbz r12,RL1
0b71b0  calls 0x0b7720
0b71b4  mov r12,[r0+]
0b71b6  mov r13,[r0+]
0b71b8  mov r15,[r0+]
0b71ba  add r0,#0x2
0b71bc  mov r3,r6
0b71be  mov r2,r9
0b71c0  cmpb RL4,#0x0
0b71c2  jmpr cc_NE,0x0b71ca
0b71c4  movb RL6,[r13]
0b71c6  jnb r6.0x3,0x0b71ce
0b71ca  LAB_0b71ca: bset 0xfd9c.0x7
0b71cc  jmpr cc_UC,0x0b71d0
0b71ce  LAB_0b71ce: bclr 0xfd9c.0x7
0b71d0  LAB_0b71d0: jnb r7.0x3,0x0b71de
0b71d4  movb RL6,0x2cd
0b71d8  movb [r12+#0x9],RL6
0b71dc  jmpr cc_UC,0x0b71e6
0b71de  LAB_0b71de: movb RL6,0x2cc
0b71e2  movb [r12+#0x9],RL6
0b71e6  LAB_0b71e6: mov r13,r12
0b71e8  add r13,#0x2
0b71ea  movb RL6,[r13]
0b71ec  cmpb RL6,RL3
0b71ee  jmpr cc_EQ,0x0b7200
0b71f0  movb [r13],RL3
0b71f2  mov r8,[r8]
0b71f4  add r8,#0x7
0b71f6  movbz r9,RL3
0b71f8  add r8,r9
0b71fa  movb RL6,[r8]
0b71fc  movb [r12+#0x3],RL6
0b7200  LAB_0b7200: mov r8,#0xc81d
0b7204  movbz r9,RL2
0b7206  add r8,r9
0b7208  movb RL6,[r8]
0b720a  orb RL6,#0x24
0b720e  movb [r8],RL6
0b7210  LAB_0b7210: movbz r8,RL2
0b7212  movb RL6,[r8+#0xc81d]
0b7216  and r6,#0x25
0b721a  mov r8,0xfd9c
0b721e  and r8,#0xda
0b7222  or r8,r6
0b7224  mov r6,r8
0b7226  movb [r15],RL6
0b7228  jmpr cc_UC,0x0b723a
0b722a  LAB_0b722a: mov r8,#0xc81d
0b722e  movbz r9,RL2
0b7230  add r8,r9
0b7232  movb RL6,[r8]
0b7234  andb RL6,#0xdb
0b7238  movb [r8],RL6
0b723a  LAB_0b723a: calls 0x0b79d4
0b723e  LAB_0b723e: mov r6,[r0+]
0b7240  mov r7,[r0+]
0b7242  mov r8,[r0+]
0b7244  mov r9,[r0+]
0b7246  rets
*/

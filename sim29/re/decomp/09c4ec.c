// cool_byp_diag_cb @ 09c4ec  (270 bytes)

/* Smart-driver electrical diagnostic for coolant bypass valve (v_odrvA ch3 0x08 -> DTC 0x59
   P2680/P2678 via 0ae28c, record 0x92696, cal 0xF171A/0xF1770) */

ushort cool_byp_diag_cb(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  
  cool_byp_diag_en_clr();
  uVar6 = DAT_00f860;
  if ((uVar6 & 8) == 0) {
    uVar6 = v_tq_revlim_ac_flags;
    if ((((uVar6 & 0x10) == 0) && (uVar6 = DAT_00fdaa, (uVar6 & 0x4000) != 0)) &&
       ((uVar6 = v_obd_byp_clutch_flags, (uVar6 & 0x40) != 0 ||
        (uVar6 = DAT_00f85e, (uVar6 & 8) != 0)))) {
      bVar7 = 0x10;
      uVar6 = DAT_00f85e;
      if ((uVar6 & 8) != 0) {
        uVar6 = DAT_00f858;
        if ((uVar6 & 8) == 0) {
          uVar6 = DAT_00f85a;
          if (((uVar6 & 8) != 0) || (uVar6 = DAT_00f85c, (uVar6 & 8) != 0)) {
            bVar7 = 0x12;
            uVar6 = DAT_00f85a;
            DAT_00f85a = uVar6 & 0xfff7;
            uVar6 = DAT_00f85c;
            DAT_00f85c = uVar6 & 0xfff7;
          }
        }
        else {
          bVar7 = 0x11;
          uVar6 = DAT_00f858;
          DAT_00f858 = uVar6 & 0xfff7;
        }
      }
    }
    else {
      bVar7 = 0;
      uVar6 = DAT_00f85a;
      DAT_00f85a = uVar6 & 0xfff7;
      uVar6 = DAT_00f85c;
      DAT_00f85c = uVar6 & 0xfff7;
      uVar6 = DAT_00f858;
      DAT_00f858 = uVar6 & 0xfff7;
    }
  }
  else {
    bVar7 = 0;
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar7 & 0xf) != 0)) {
      obd_fault_report_deb(0x59,bVar7,DAT_0f171a,DAT_0f1770,1);
      uVar6 = PSW;
      cVar5 = (char)((uVar6 & 0x40) >> 6);
    }
    else {
      cVar5 = '\0';
    }
    uVar6 = (ushort)cVar5;
  }
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_tq_revlim_ac_flags;
  uVar4 = PSW;
  uVar3 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar3 & 0xfff7 | ((uVar4 & 0x40) >> 6) << 3;
  return uVar6;
}


/* ---- disassembly ----
09c4ec  mov [-r0],r6
09c4ee  calls 0x09c5fa
09c4f2  mov r4,0xf860
09c4f6  and r4,#0x8
09c4fa  cmp r4,#0x0
09c4fc  jmpr cc_NE,0x09c57e
09c4fe  jb 0xfd14.0x4,0x09c56a
09c502  jnb 0xfdaa.0xe,0x09c56a
09c506  jb 0xfd12.0x6,0x09c516
09c50a  mov r4,0xf85e
09c50e  and r4,#0x8
09c512  cmp r4,#0x0
09c514  jmpr cc_EQ,0x09c56a
09c516  LAB_09c516: movb RL6,#0x10
09c51a  mov r4,0xf85e
09c51e  and r4,#0x8
09c522  cmp r4,#0x0
09c524  jmpr cc_EQ,0x09c580
09c526  mov r4,0xf858
09c52a  and r4,#0x8
09c52e  cmp r4,#0x0
09c530  jmpr cc_EQ,0x09c540
09c532  movb RL6,#0x11
09c536  mov r4,#0xfff7
09c53a  and 0xf858,r4
09c53e  jmpr cc_UC,0x09c580
09c540  LAB_09c540: mov r4,0xf85a
09c544  and r4,#0x8
09c548  cmp r4,#0x0
09c54a  jmpr cc_NE,0x09c558
09c54c  mov r4,0xf85c
09c550  and r4,#0x8
09c554  cmp r4,#0x0
09c556  jmpr cc_EQ,0x09c580
09c558  LAB_09c558: movb RL6,#0x12
09c55c  mov r4,#0xfff7
09c560  and 0xf85a,r4
09c564  and 0xf85c,r4
09c568  jmpr cc_UC,0x09c580
09c56a  LAB_09c56a: movb RL6,#0x0
09c56c  mov r4,#0xfff7
09c570  and 0xf85a,r4
09c574  and 0xf85c,r4
09c578  and 0xf858,r4
09c57c  jmpr cc_UC,0x09c580
09c57e  LAB_09c57e: movb RL6,#0x0
09c580  LAB_09c580: movbz r4,RL6
09c582  and r4,#0x10
09c586  ashr r4,#0x4
09c588  mov r5,0x6696
09c58c  and r4,#0x1
09c58e  shl r4,#0x4
09c590  mov r2,[r5]
09c592  and r2,#0xffef
09c596  or r2,r4
09c598  shr r4,#0x4
09c59a  mov [r5],r2
09c59c  cmp r4,#0x0
09c59e  jmpr cc_EQ,0x09c5e0
09c5a0  jmpr cc_UC,0x09c5a2
09c5a2  LAB_09c5a2: mov r4,0x6696
09c5a6  mov r5,[r4]
09c5a8  jnb r5.0x9,0x09c5be
09c5ac  jmpr cc_UC,0x09c5ae
09c5ae  LAB_09c5ae: movbz r4,RL6
09c5b0  and r4,#0xf
09c5b4  cmp r4,#0x0
09c5b6  jmpr cc_NE,0x09c5be
09c5b8  jmpr cc_UC,0x09c5ba
09c5ba  LAB_09c5ba: movb RL4,#0x0
09c5bc  jmpr cc_UC,0x09c5dc
09c5be  LAB_09c5be: mov r4,#0x1
09c5c0  mov [-r0],r4
09c5c2  mov r12,#0x59
09c5c6  movbz r13,RL6
09c5c8  movbz r14,0x171a
09c5cc  movbz r15,0x1770
09c5d0  calls 0x0ae28c
09c5d4  add r0,#0x2
09c5d6  movb RL4,#0x0
09c5d8  bmov r4.0x0,0xff10.0x6
09c5dc  LAB_09c5dc: movbs r4,RL4
09c5de  jmpr cc_UC,0x09c5ec
09c5e0  LAB_09c5e0: mov r4,0x6696
09c5e4  mov r5,[r4]
09c5e6  shr r5,#0x8
09c5e8  and r5,#0x1
09c5ea  mov r4,r5
09c5ec  LAB_09c5ec: cmp r4,#0x0
09c5ee  bmovn 0xff10.0x6,0xff10.0x3
09c5f2  bmov 0xfd14.0x3,0xff10.0x6
09c5f6  mov r6,[r0+]
09c5f8  rets
*/

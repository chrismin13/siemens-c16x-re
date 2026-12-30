// sys_wdm_qa_actual_tq @ 0cc92a  (296 bytes)

/* Level-3 WDM Q/A self-test actual-torque model (copy of mon_tq_actual 0961b0): uses DO-NOT-EDIT
   maps 0x935C4/0x935D0/0x935B8 and scalar 0xF1A8F -> 0xE29C (S75 0c76ba) */

void sys_wdm_qa_actual_tq(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  ushort uVar7;
  char cVar8;
  short sVar9;
  ushort uVar10;
  
  uVar7 = v_wdm_qa_flags_a;
  if ((uVar7 & 1) != 0) {
    cVar6 = DAT_00e294;
    cVar8 = c_wdm_qa_ign_max;
    if (cVar6 <= c_wdm_qa_ign_max) {
      cVar8 = cVar6;
    }
    uVar3 = DAT_00e290;
    uVar1 = DAT_00e292;
    uVar3 = lib_map2d_u8_x8y8(0x75c4,uVar3,uVar1);
    bVar4 = lib_add_u8_s8_sat_u8(uVar3,(short)cVar8);
    DAT_00e2a1 = bVar4;
    uVar7 = 0;
    sVar9 = 0;
    do {
      bVar5 = DAT_00e293;
      uVar7 = uVar7 + bVar5;
      sVar9 = sVar9 + 1;
    } while (sVar9 < 4);
    bVar5 = ~(byte)(uVar7 >> 2);
    if (bVar4 < bVar5) {
      cVar6 = '\0';
    }
    else {
      cVar6 = bVar4 - bVar5;
    }
    uVar3 = lib_map1d_u8_x8(0x75d0,cVar6);
    DAT_00e29d = uVar3;
    bVar4 = DAT_00e290;
    if (bVar4 < 2) {
      bVar5 = 0;
      DAT_00e2a0 = 0;
    }
    else {
      cVar6 = '\0';
      bVar4 = DAT_00e488;
      for (uVar7 = bVar4 & 0xf; uVar7 != 0; uVar7 = uVar7 >> 1) {
        if ((uVar7 & 1) != 0) {
          cVar6 = cVar6 + '\x01';
        }
      }
      bVar4 = cVar6 << 5;
      DAT_00e29e = bVar4;
      uVar10 = 4;
      bVar5 = DAT_00e297;
      uVar7 = DAT_00e486;
      for (uVar7 = (bVar5 | uVar7) & 0xf; uVar7 != 0; uVar7 = uVar7 >> 1) {
        if (((uVar7 & 1) != 0) && (0 < (short)uVar10)) {
          uVar10 = uVar10 - 1;
        }
      }
      bVar5 = (byte)((uVar10 & 0x1ff) << 5);
      DAT_00e29f = bVar5;
      if (bVar5 <= bVar4) {
        bVar5 = bVar4;
      }
      DAT_00e2a0 = bVar5;
    }
    uVar2 = DAT_00e29d;
    uVar3 = DAT_00e290;
    uVar1 = DAT_00e292;
    uVar3 = lib_map2d_u8_x8y8(0x75b8,uVar3,uVar1);
    DAT_00e2a4 = uVar3;
    uVar3 = lib_mul_u8_shr7_sat(uVar3,uVar2);
    uVar3 = lib_mul_u8_shr7_sat(uVar3,bVar5);
    v_wdm_qa_tq_act = uVar3;
  }
  return;
}


/* ---- disassembly ----
0cc92a  mov [-r0],r9
0cc92c  mov [-r0],r8
0cc92e  mov [-r0],r7
0cc930  mov [-r0],r6
0cc932  jb 0xfdb8.0x0,0x0cc93a
0cc936  jmpa cc_UC,0x0cca48
0cc93a  LAB_0cc93a: movbs r9,0xe294
0cc93e  movbs r1,0x1a8f
0cc942  cmp r9,r1
0cc944  jmpr cc_SLE,0x0cc948
0cc946  mov r9,r1
0cc948  LAB_0cc948: mov r12,#0x75c4
0cc94c  movbz r13,0xe290
0cc950  movbz r14,0xe292
0cc954  calls 0x0978a6
0cc958  movbz r12,RL4
0cc95a  mov r4,r9
0cc95c  movbs r13,RL4
0cc95e  calls 0x098516
0cc962  movb RL6,RL4
0cc964  movb 0xe2a1,RL6
0cc968  mov r8,#0x0
0cc96a  mov r9,#0x0
0cc96c  LAB_0cc96c: movbz r4,0xe293
0cc970  add r8,r4
0cc972  add r9,#0x1
0cc974  cmp r9,#0x4
0cc976  jmpr cc_SLT,0x0cc96c
0cc978  mov r4,r8
0cc97a  shr r4,#0x2
0cc97c  cpl r4
0cc97e  movb RL7,RL4
0cc980  cmpb RL7,RL6
0cc982  jmpr cc_ULE,0x0cc988
0cc984  movb RL6,#0x0
0cc986  jmpr cc_UC,0x0cc98a
0cc988  LAB_0cc988: subb RL6,RL7
0cc98a  LAB_0cc98a: mov r12,#0x75d0
0cc98e  movbz r13,RL6
0cc990  calls 0x0979ca
0cc994  movb RL6,RL4
0cc996  movb 0xe29d,RL6
0cc99a  movb RL4,0xe290
0cc99e  cmpb RL4,#0x1
0cc9a0  jmpr cc_ULE,0x0cca0c
0cc9a2  movb RL7,#0x0
0cc9a4  movbz r8,0xe488
0cc9a8  and r8,#0xf
0cc9ac  jmpr cc_UC,0x0cc9ba
0cc9ae  LAB_0cc9ae: mov r4,#0x1
0cc9b0  and r4,r8
0cc9b2  cmp r4,#0x0
0cc9b4  jmpr cc_EQ,0x0cc9b8
0cc9b6  addb RL7,#0x1
0cc9b8  LAB_0cc9b8: shr r8,#0x1
0cc9ba  LAB_0cc9ba: cmp r8,#0x0
0cc9bc  jmpr cc_NE,0x0cc9ae
0cc9be  movbz r4,RL7
0cc9c0  shl r4,#0x7
0cc9c2  shr r4,#0x2
0cc9c4  movb RL7,RL4
0cc9c6  movb 0xe29e,RL4
0cc9ca  mov r9,#0x4
0cc9cc  movbz r8,0xe297
0cc9d0  or r8,0xe486
0cc9d4  and r8,#0xf
0cc9d8  jmpr cc_UC,0x0cc9ea
0cc9da  LAB_0cc9da: mov r4,#0x1
0cc9dc  and r4,r8
0cc9de  cmp r4,#0x0
0cc9e0  jmpr cc_EQ,0x0cc9e8
0cc9e2  cmp r9,#0x0
0cc9e4  jmpr cc_SLE,0x0cc9e8
0cc9e6  sub r9,#0x1
0cc9e8  LAB_0cc9e8: shr r8,#0x1
0cc9ea  LAB_0cc9ea: cmp r8,#0x0
0cc9ec  jmpr cc_NE,0x0cc9da
0cc9ee  mov r8,r9
0cc9f0  shl r8,#0x7
0cc9f2  shr r8,#0x2
0cc9f4  mov r4,r8
0cc9f6  movb RL6,RL4
0cc9f8  movb 0xe29f,RL4
0cc9fc  cmpb RL6,RL7
0cc9fe  jmpr cc_ULE,0x0cca06
0cca00  jmpr cc_UC,0x0cca02
0cca02  LAB_0cca02: movb RL7,RL6
0cca04  jmpr cc_UC,0x0cca06
0cca06  LAB_0cca06: movb 0xe2a0,RL7
0cca0a  jmpr cc_UC,0x0cca14
0cca0c  LAB_0cca0c: movb RL4,#0x0
0cca0e  movb RL7,RL4
0cca10  movb 0xe2a0,RL4
0cca14  LAB_0cca14: movb RL6,0xe29d
0cca18  mov r12,#0x75b8
0cca1c  movbz r13,0xe290
0cca20  movbz r14,0xe292
0cca24  calls 0x0978a6
0cca28  movbz r8,RL4
0cca2a  mov r4,r8
0cca2c  movb 0xe2a4,RL4
0cca30  mov r5,r8
0cca32  movbz r12,RL5
0cca34  movbz r13,RL6
0cca36  calls 0x098bdc
0cca3a  movbz r12,RL4
0cca3c  movbz r13,RL7
0cca3e  calls 0x098bdc
0cca42  movb RL6,RL4
0cca44  movb 0xe29c,RL6
0cca48  LAB_0cca48: mov r6,[r0+]
0cca4a  mov r7,[r0+]
0cca4c  mov r8,[r0+]
0cca4e  mov r9,[r0+]
0cca50  rets
*/

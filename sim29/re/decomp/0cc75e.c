// sys_wdm_qa_perm_tq @ 0cc75e  (460 bytes)

/* WARNING: Removing unreachable block (ram,0x0cc8ea) */
/* Level-3 WDM Q/A self-test permitted-torque model (copy of mon_perm_tq 0970d2): uses DO-NOT-EDIT
   maps 0x935A0/0x935AC and scalars 0xF2215/17, 0xF19E0/E4, 0xF1F0C, 0xF1A44..48 -> 0xE484/0xE29B
   (S75 0c7516) */

void sys_wdm_qa_perm_tq(void)

{
  byte bVar1;
  undefined1 uVar2;
  short sVar3;
  undefined1 uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  char cVar10;
  int iVar11;
  int iVar12;
  ushort local_a;
  
  uVar5 = v_wdm_qa_flags_a;
  if ((uVar5 & 1) != 0) {
    uVar2 = DAT_00e290;
    uVar4 = v_wdm_qa_pedal;
    uVar5 = lib_map2d_u8_x8y8(0x75ac,uVar2,uVar4);
    uVar2 = DAT_00e290;
    uVar4 = v_wdm_qa_pedal;
    uVar6 = lib_map2d_u8_x8y8(0x75a0,uVar2,uVar4);
    uVar4 = DAT_00e299;
    bVar1 = DAT_00e298;
    if (c_wdm_qa_vss_hi < bVar1) {
      uVar4 = lib_add_sat_u8(uVar4,c_wdm_qa_blend_up);
    }
    bVar1 = DAT_00e298;
    if (bVar1 < c_wdm_qa_vss_lo) {
      uVar4 = lib_sub_sat_u8(uVar4,c_wdm_qa_blend_dn);
    }
    sVar7 = lib_mul_s16_u8_shr8((uVar5 & 0xff) - (uVar6 & 0xff),uVar4);
    uVar5 = lib_clamp_s16(sVar7 + (uVar6 & 0xff),0,0xff);
    local_a._0_1_ = (byte)uVar5;
    bVar1 = DAT_00e28f;
    if (uVar5 <= bVar1) {
      local_a._0_1_ = bVar1;
    }
    v_wdm_qa_dem_raw = (byte)local_a;
    uVar9 = DAT_00e480;
    uVar8 = DAT_00e47e;
    uVar8 = lib_sub_sat_s16(uVar9,uVar8);
    uVar9 = lib_mul_s16_u8_shr7_sat(uVar8,(byte)local_a);
    uVar8 = DAT_00e47e;
    uVar9 = lib_add_sat_s16(uVar9,uVar8);
    uVar8 = DAT_00e482;
    uVar9 = lib_add_sat_s16(uVar9,uVar8);
    uVar8 = DAT_00e47c;
    local_a = lib_sub_sat_s16(uVar9,uVar8);
    sVar7 = DAT_00e47a;
    sVar3 = DAT_00e47a;
    if ((short)(local_a - sVar3) < 0 != SBORROW2(local_a,sVar7)) {
      local_a = DAT_00e47a;
    }
    if ((short)local_a < 1) {
      local_a = 0;
    }
    else if ((short)local_a < 0x3fc0) {
      local_a = local_a >> 6;
    }
    else {
      local_a = 0xff;
    }
    uVar5 = v_wdm_qa_perm_tq;
    if (local_a * 0x100 < uVar5) {
      cVar10 = DAT_00e291;
      if (cVar10 == '\0') {
        uVar2 = DAT_00e29a;
        iVar11 = lib_rt_mul_32x32();
        iVar12 = lib_rt_mul_32x32((short)iVar11,(short)((uint)iVar11 >> 0x10));
        iVar11 = lib_rt_mul_32x32((short)(iVar11 + iVar12),(short)((uint)(iVar11 + iVar12) >> 0x10))
        ;
        iVar11 = lib_sub_sat_s32((short)(iVar11 >> 8),(short)((uint)(iVar11 >> 8) >> 0x10));
        iVar11 = iVar11 >> 6;
        uVar5 = (ushort)iVar11;
        if (iVar11 < 1) {
          uVar5 = 0;
        }
        else if ((-1 < iVar11) && ((0xffff < iVar11 || (uVar5 == 0xffff)))) {
          uVar5 = 0xffff;
        }
        cVar10 = '\0';
      }
      else {
        cVar10 = cVar10 + -1;
      }
    }
    else {
      uVar5 = local_a << 8;
      cVar10 = c_wdm_qa_hold_lim;
    }
    v_wdm_qa_perm_tq = uVar5;
    DAT_00e29a = (byte)local_a;
    DAT_00e291 = cVar10;
    DAT_00e299 = uVar4;
  }
  return;
}


/* ---- disassembly ----
0cc75e  mov [-r0],r9
0cc760  mov [-r0],r8
0cc762  mov [-r0],r7
0cc764  mov [-r0],r6
0cc766  sub r0,#0x2
0cc768  jb 0xfdb8.0x0,0x0cc770
0cc76c  jmpa cc_UC,0x0cc91e
0cc770  LAB_0cc770: mov r12,#0x75ac
0cc774  movbz r13,0xe290
0cc778  movbz r14,0xe28e
0cc77c  calls 0x0978a6
0cc780  movbz r4,RL4
0cc782  mov [r0],r4
0cc784  mov r12,#0x75a0
0cc788  movbz r13,0xe290
0cc78c  movbz r14,0xe28e
0cc790  calls 0x0978a6
0cc794  movbz r7,RL4
0cc796  movb RL6,0xe299
0cc79a  movb RL4,0xe298
0cc79e  cmpb RL4,0x2215
0cc7a2  jmpr cc_ULE,0x0cc7b0
0cc7a4  movbz r12,RL6
0cc7a6  movbz r13,0x19e4
0cc7aa  calls 0x09853e
0cc7ae  movb RL6,RL4
0cc7b0  LAB_0cc7b0: movb RL4,0xe298
0cc7b4  cmpb RL4,0x2217
0cc7b8  jmpr cc_NC,0x0cc7c6
0cc7ba  movbz r12,RL6
0cc7bc  movbz r13,0x19e0
0cc7c0  calls 0x099064
0cc7c4  movb RL6,RL4
0cc7c6  LAB_0cc7c6: mov r12,[r0]
0cc7c8  sub r12,r7
0cc7ca  movbz r13,RL6
0cc7cc  calls 0x098e22
0cc7d0  mov r12,r4
0cc7d2  add r12,r7
0cc7d4  mov r13,#0x0
0cc7d6  mov r14,#0xff
0cc7da  calls 0x0989e8
0cc7de  mov [r0],r4
0cc7e0  movbz r1,0xe28f
0cc7e4  cmp r4,r1
0cc7e6  jmpr cc_ULE,0x0cc7ec
0cc7e8  jmpr cc_UC,0x0cc7ea
0cc7ea  LAB_0cc7ea: jmpr cc_UC,0x0cc7ee
0cc7ec  LAB_0cc7ec: mov [r0],r1
0cc7ee  LAB_0cc7ee: movb RL4,[r0]
0cc7f0  movb 0xe29b,RL4
0cc7f4  mov r12,0xe480
0cc7f8  mov r13,0xe47e
0cc7fc  calls 0x09904a
0cc800  mov r12,r4
0cc802  movb RL4,[r0]
0cc804  movbz r13,RL4
0cc806  calls 0x098ab8
0cc80a  mov r12,r4
0cc80c  mov r13,0xe47e
0cc810  calls 0x0984b2
0cc814  mov r7,r4
0cc816  mov r12,r7
0cc818  mov r13,0xe482
0cc81c  calls 0x0984b2
0cc820  mov r12,r4
0cc822  mov r13,0xe47c
0cc826  calls 0x09904a
0cc82a  mov [r0],r4
0cc82c  cmp r4,0xe47a
0cc830  jmpr cc_SGE,0x0cc838
0cc832  mov r5,0xe47a
0cc836  mov [r0],r5
0cc838  LAB_0cc838: mov r1,[r0]
0cc83a  cmp r1,#0x0
0cc83c  jmpr cc_SLE,0x0cc852
0cc83e  cmp r1,#0x3fc0
0cc842  jmpr cc_SGE,0x0cc84a
0cc844  shr r1,#0x6
0cc846  mov [r0],r1
0cc848  jmpr cc_UC,0x0cc856
0cc84a  LAB_0cc84a: mov r4,#0xff
0cc84e  mov [r0],r4
0cc850  jmpr cc_UC,0x0cc856
0cc852  LAB_0cc852: mov r4,#0x0
0cc854  mov [r0],r4
0cc856  LAB_0cc856: mov r8,0xe484
0cc85a  mov r9,#0x0
0cc85c  mov r4,[r0]
0cc85e  shl r4,#0x8
0cc860  mov r5,r8
0cc862  cmp r4,r5
0cc864  jmpr cc_C,0x0cc87a
0cc866  mov r8,[r0]
0cc868  mov r9,#0x0
0cc86a  mov r4,r8
0cc86c  shl r8,#0x8
0cc86e  shl r9,#0x8
0cc870  shr r4,#0x8
0cc872  or r9,r4
0cc874  movbz r7,0x1f0c
0cc878  jmpr cc_UC,0x0cc908
0cc87a  LAB_0cc87a: movbz r7,0xe291
0cc87e  mov r4,r7
0cc880  cmpb RL4,#0x0
0cc882  jmpr cc_ULE,0x0cc888
0cc884  sub r7,#0x1
0cc886  jmpr cc_UC,0x0cc908
0cc888  LAB_0cc888: movbz r7,0xe29a
0cc88c  mov r4,0x1a44
0cc890  mov r5,r4
0cc892  ashr r5,#0xf
0cc894  mov r10,[r0]
0cc896  mov r11,#0x0
0cc898  calls 0x0df5ea
0cc89c  mov r12,r4
0cc89e  mov r13,r5
0cc8a0  mov r4,0x1a46
0cc8a4  mov r5,r4
0cc8a6  ashr r5,#0xf
0cc8a8  mov r10,r7
0cc8aa  mov r11,#0x0
0cc8ac  calls 0x0df5ea
0cc8b0  add r12,r4
0cc8b2  addc r13,r5
0cc8b4  mov r4,0x1a48
0cc8b8  mov r5,r4
0cc8ba  ashr r5,#0xf
0cc8bc  mov r10,r8
0cc8be  mov r11,r9
0cc8c0  calls 0x0df5ea
0cc8c4  mov r14,r4
0cc8c6  mov r15,r5
0cc8c8  mov r4,r15
0cc8ca  shr r14,#0x8
0cc8cc  ashr r15,#0x8
0cc8ce  shl r4,#0x8
0cc8d0  or r14,r4
0cc8d2  calls 0x0990ec
0cc8d6  mov r2,r5
0cc8d8  shr r4,#0x6
0cc8da  ashr r5,#0x6
0cc8dc  shl r2,#0xa
0cc8de  or r4,r2
0cc8e0  mov r8,r4
0cc8e2  mov r9,r5
0cc8e4  cmp r9,#0x0
0cc8e6  jmpr cc_SLT,0x0cc902
0cc8e8  jmpr cc_SGT,0x0cc8ee
0cc8ea  cmp r8,#0x0
0cc8ec  jmpr cc_ULE,0x0cc902
0cc8ee  LAB_0cc8ee: cmp r9,#0x0
0cc8f0  jmpr cc_SLT,0x0cc906
0cc8f2  jmpr cc_SGT,0x0cc8fa
0cc8f4  cmp r8,#0xffff
0cc8f8  jmpr cc_C,0x0cc906
0cc8fa  LAB_0cc8fa: mov r8,#0xffff
0cc8fe  mov r9,#0x0
0cc900  jmpr cc_UC,0x0cc906
0cc902  LAB_0cc902: mov r8,#0x0
0cc904  mov r9,#0x0
0cc906  LAB_0cc906: mov r7,#0x0
0cc908  LAB_0cc908: mov r4,r8
0cc90a  mov 0xe484,r4
0cc90e  movb RL4,[r0]
0cc910  movb 0xe29a,RL4
0cc914  mov r5,r7
0cc916  movb 0xe291,RL5
0cc91a  movb 0xe299,RL6
0cc91e  LAB_0cc91e: add r0,#0x2
0cc920  mov r6,[r0+]
0cc922  mov r7,[r0+]
0cc924  mov r8,[r0+]
0cc926  mov r9,[r0+]
0cc928  rets
*/

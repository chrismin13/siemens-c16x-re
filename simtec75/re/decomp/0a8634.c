// mon_perm_tq @ 0a8634  (640 bytes)

/* WARNING: Removing unreachable block (ram,0x0a87de) */
/* WARNING: Removing unreachable block (ram,0x0a87b6) */
/* WARNING: Removing unreachable block (ram,0x0a880c) */
/* WARNING: Removing unreachable block (ram,0x0a8888) */
/* WARNING: Removing unreachable block (ram,0x0a86c2) */
/* WARNING: Removing unreachable block (ram,0x0a886e) */
/* WARNING: Removing unreachable block (ram,0x0a88a2) */
/* CORRECTS mon_perm_tq in 04_0a5.tsv: 2-tap IIR on fall (b0=0x73A74=0, b1=0x73A76=2671,
   a1=0x73A78=-13713, /16384), giving 7+1=8 passes (320 ms) dead delay before falling with tau=224.8
   ms; target = max(ext 0xE134, floor 0xE136, min+(max-min)*demand/128 + idleP 0xE532 - loss 0xE5BE)
    */

void mon_perm_tq(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  undefined2 uVar4;
  short sVar5;
  ushort uVar6;
  short sVar7;
  short sVar8;
  int iVar9;
  
  v_mon_flow_cnt3 = v_mon_flow_cnt3 + '\a';
  if (v_mon_tq_permitted != ~DAT_00e5f2) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_perm_tq_b != (byte)~DAT_00cba0) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_perm_hold != (byte)~DAT_00cb9f) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if (v_mon_demand != (byte)~DAT_00cba1) {
    v_mon_status = v_mon_status | 0x80;
    DAT_00fdfe = DAT_00fdfe & 0xf7ff;
  }
  if ((v_mon_enable & 0x40) != 0) {
    bVar3 = lib_map2d_u8_x8y8(0x8a52,v_mon_rpm,v_mon_pedal_demand);
    if (bVar3 <= v_mon_cruise_tq) {
      bVar3 = v_mon_cruise_tq;
    }
    DAT_00cba1 = ~bVar3;
    v_mon_demand = bVar3;
    uVar4 = lib_sub_sat_s16(v_mon_tq_max,v_mon_tq_min);
    uVar4 = lib_mul_s16_u8_shr7_sat(uVar4,bVar3);
    uVar4 = lib_add_sat_s16(uVar4,v_mon_tq_min);
    uVar4 = lib_add_sat_s16(uVar4,v_mon_idle_tq_p);
    sVar5 = lib_sub_sat_s16(uVar4,v_mon_tq_loss);
    sVar7 = v_mon_tq_ext_inc;
    if (v_mon_tq_ext_inc <= sVar5) {
      sVar7 = sVar5;
    }
    uVar6 = lib_max_s16(sVar7,v_mon_tq_floor);
    if ((short)uVar6 < 1) {
      uVar6 = 0;
    }
    else if ((short)uVar6 < 0x3fc0) {
      uVar6 = uVar6 >> 6;
    }
    else {
      uVar6 = 0xff;
    }
    if (v_mon_tq_permitted != ~DAT_00e5f2) {
      v_mon_status = v_mon_status | 0x80;
      DAT_00fdfe = DAT_00fdfe & 0xf7ff;
    }
    if (uVar6 * 0x100 < v_mon_tq_permitted) {
      if (v_mon_perm_hold != (byte)~DAT_00cb9f) {
        v_mon_status = v_mon_status | 0x80;
        DAT_00fdfe = DAT_00fdfe & 0xf7ff;
      }
      if (v_mon_perm_hold == 0) {
        if (v_mon_perm_tq_b != (byte)~DAT_00cba0) {
          v_mon_status = v_mon_status | 0x80;
          DAT_00fdfe = DAT_00fdfe & 0xf7ff;
        }
        sVar7 = (short)c_mon_perm_decay_b0 >> 0xf;
        if ((short)c_mon_perm_decay_b0 < 0) {
          sVar7 = sVar7 * uVar6;
        }
        uVar1 = (ushort)((uint)c_mon_perm_decay_b0 * (uint)uVar6);
        sVar5 = (short)c_mon_perm_decay_a >> 0xf;
        if ((short)c_mon_perm_decay_a < 0) {
          sVar5 = sVar5 * (ushort)v_mon_perm_tq_b;
        }
        iVar9 = (uint)c_mon_perm_decay_a * (uint)(ushort)v_mon_perm_tq_b;
        uVar2 = (ushort)iVar9;
        sVar8 = (short)c_mon_perm_decay_b >> 0xf;
        if ((short)c_mon_perm_decay_b < 0) {
          sVar8 = sVar8 * v_mon_tq_permitted;
        }
        sVar8 = sVar8 + (short)((uint)c_mon_perm_decay_b * (uint)v_mon_tq_permitted >> 0x10);
        iVar9 = lib_sub_sat_s32(uVar1 + uVar2,
                                sVar7 + (short)((uint)c_mon_perm_decay_b0 * (uint)uVar6 >> 0x10) +
                                sVar5 + (short)((uint)iVar9 >> 0x10) + (ushort)CARRY2(uVar1,uVar2),
                                (ushort)((uint)c_mon_perm_decay_b * (uint)v_mon_tq_permitted) >> 8 |
                                sVar8 * 0x100,sVar8 >> 8);
        iVar9 = iVar9 >> 6;
        v_mon_tq_permitted = (ushort)iVar9;
        if (iVar9 < 1) {
          v_mon_tq_permitted = 0;
        }
        else if ((short)(ushort)(v_mon_tq_permitted != 0xffff) <= (short)((uint)iVar9 >> 0x10)) {
          v_mon_tq_permitted = 0xffff;
        }
        v_mon_perm_hold = 0;
      }
      else {
        v_mon_perm_hold = v_mon_perm_hold - 1;
      }
    }
    else {
      v_mon_tq_permitted = uVar6 << 8;
      v_mon_perm_hold = c_mon_perm_hold;
    }
    DAT_00e5f2 = ~v_mon_tq_permitted;
    v_mon_perm_tq_b = (byte)uVar6;
    DAT_00cba0 = ~v_mon_perm_tq_b;
    DAT_00cb9f = ~v_mon_perm_hold;
  }
  v_mon_flow_cnt3 = v_mon_flow_cnt3 * '\x02';
  return;
}


/* ---- disassembly ----
0a8634  mov [-r0],r9
0a8636  mov [-r0],r8
0a8638  movb RL1,#0x7
0a863a  addb 0xcf08,RL1
0a863e  mov r12,0xe5f0
0a8642  mov r13,0xe5f2
0a8646  cpl r13
0a8648  cmp r12,r13
0a864a  jmpr cc_EQ,0x0a8650
0a864c  bset 0xfd94.0x7
0a864e  bclr 0xfdfe.0xb
0a8650  LAB_0a8650: movb RL1,0xcb9d
0a8654  movb RL2,0xcba0
0a8658  cplb RL2
0a865a  cmpb RL1,RL2
0a865c  jmpr cc_EQ,0x0a8662
0a865e  bset 0xfd94.0x7
0a8660  bclr 0xfdfe.0xb
0a8662  LAB_0a8662: movb RL1,0xcb9e
0a8666  movb RL2,0xcb9f
0a866a  cplb RL2
0a866c  cmpb RL1,RL2
0a866e  jmpr cc_EQ,0x0a8674
0a8670  bset 0xfd94.0x7
0a8672  bclr 0xfdfe.0xb
0a8674  LAB_0a8674: movb RL1,0xcb9c
0a8678  movb RL2,0xcba1
0a867c  cplb RL2
0a867e  cmpb RL1,RL2
0a8680  jmpr cc_EQ,0x0a8686
0a8682  bset 0xfd94.0x7
0a8684  bclr 0xfdfe.0xb
0a8686  LAB_0a8686: jb 0xfd5c.0x6,0x0a868e
0a868a  jmpa cc_UC,0x0a88a6
0a868e  LAB_0a868e: mov r12,#0x8a52
0a8692  movbz r13,0xc1e6
0a8696  movbz r14,0xcabb
0a869a  calls 0x0a36bc
0a869e  movbz r9,RL4
0a86a0  movbz r8,0xc7cc
0a86a4  cmp r8,r9
0a86a6  jmpr cc_C,0x0a86ac
0a86a8  movbz r9,0xc7cc
0a86ac  LAB_0a86ac: mov r1,r9
0a86ae  movb 0xcb9c,RL1
0a86b2  mov r1,r9
0a86b4  cplb RL1
0a86b6  movb 0xcba1,RL1
0a86ba  mov r2,r9
0a86bc  cmpb RL2,0xcb9c
0a86c0  jmpr cc_EQ,0x0a86c6
0a86c2  bset 0xfd94.0x7
0a86c4  bclr 0xfdfe.0xb
0a86c6  LAB_0a86c6: mov r12,0xe5d0
0a86ca  mov r13,0xe5d6
0a86ce  calls 0x0a4e2a
0a86d2  mov r12,r4
0a86d4  mov r13,r9
0a86d6  calls 0x0a4996
0a86da  mov r12,r4
0a86dc  mov r13,0xe5d6
0a86e0  calls 0x0a4270
0a86e4  mov r8,r4
0a86e6  mov r12,r8
0a86e8  mov r13,0xe532
0a86ec  calls 0x0a4270
0a86f0  mov r12,r4
0a86f2  mov r13,0xe5be
0a86f6  calls 0x0a4e2a
0a86fa  mov r9,r4
0a86fc  cmp r9,0xe134
0a8700  jmpr cc_SGE,0x0a8706
0a8702  mov r9,0xe134
0a8706  LAB_0a8706: mov r12,r9
0a8708  mov r13,0xe136
0a870c  calls 0x0a4848
0a8710  mov r9,r4
0a8712  mov r12,r9
0a8714  cmp r12,#0x0
0a8716  jmpr cc_SLE,0x0a8728
0a8718  cmp r12,#0x3fc0
0a871c  jmpr cc_SGE,0x0a8722
0a871e  shr r9,#0x6
0a8720  jmpr cc_UC,0x0a872a
0a8722  LAB_0a8722: mov r9,#0xff
0a8726  jmpr cc_UC,0x0a872a
0a8728  LAB_0a8728: mov r9,#0x0
0a872a  LAB_0a872a: mov r12,0xe5f0
0a872e  mov r13,#0x0
0a8730  mov r8,0xe5f0
0a8734  mov r14,0xe5f2
0a8738  cpl r14
0a873a  cmp r8,r14
0a873c  jmpr cc_EQ,0x0a8742
0a873e  bset 0xfd94.0x7
0a8740  bclr 0xfdfe.0xb
0a8742  LAB_0a8742: mov r8,r9
0a8744  shl r8,#0x8
0a8746  cmp r12,r8
0a8748  jmpr cc_UGT,0x0a8760
0a874a  mov r12,r9
0a874c  mov r13,#0x0
0a874e  mov r8,r12
0a8750  shl r12,#0x8
0a8752  shl r13,#0x8
0a8754  shr r8,#0x8
0a8756  or r13,r8
0a8758  movbz r8,0x3a45
0a875c  jmpa cc_UC,0x0a885c
0a8760  LAB_0a8760: movbz r8,0xcb9e
0a8764  movb RL1,0xcb9e
0a8768  movb RL2,0xcb9f
0a876c  cplb RL2
0a876e  cmpb RL1,RL2
0a8770  jmpr cc_EQ,0x0a8776
0a8772  bset 0xfd94.0x7
0a8774  bclr 0xfdfe.0xb
0a8776  LAB_0a8776: mov r1,r8
0a8778  cmpb RL1,#0x0
0a877a  jmpr cc_ULE,0x0a8782
0a877c  sub r8,#0x1
0a877e  jmpa cc_UC,0x0a885c
0a8782  LAB_0a8782: movbz r8,0xcb9d
0a8786  movb RL1,0xcb9d
0a878a  movb RL2,0xcba0
0a878e  cplb RL2
0a8790  cmpb RL1,RL2
0a8792  jmpr cc_EQ,0x0a8798
0a8794  bset 0xfd94.0x7
0a8796  bclr 0xfdfe.0xb
0a8798  LAB_0a8798: mov r14,r12
0a879a  mov r15,r13
0a879c  mov r12,0x3a74
0a87a0  mov r13,r12
0a87a2  ashr r13,#0xf
0a87a4  mov r1,r9
0a87a6  mov r2,#0x0
0a87a8  or r13,r13
0a87aa  jmpr cc_EQ,0x0a87b2
0a87ac  mulu r13,r1
0a87ae  mov r13,0xfe0e
0a87b2  LAB_0a87b2: or r2,r2
0a87b4  jmpr cc_EQ,0x0a87bc
0a87b6  mulu r2,r12
0a87b8  add r13,0xfe0e
0a87bc  LAB_0a87bc: mulu r12,r1
0a87be  add r13,0xfe0c
0a87c2  mov r12,0xfe0e
0a87c6  mov r1,0x3a76
0a87ca  mov r2,r1
0a87cc  ashr r2,#0xf
0a87ce  mov r3,#0x0
0a87d0  or r2,r2
0a87d2  jmpr cc_EQ,0x0a87da
0a87d4  mulu r2,r8
0a87d6  mov r2,0xfe0e
0a87da  LAB_0a87da: or r3,r3
0a87dc  jmpr cc_EQ,0x0a87e4
0a87de  mulu r3,r1
0a87e0  add r2,0xfe0e
0a87e4  LAB_0a87e4: mulu r1,r8
0a87e6  add r2,0xfe0c
0a87ea  mov r1,0xfe0e
0a87ee  add r12,r1
0a87f0  addc r13,r2
0a87f2  mov r8,r14
0a87f4  mov r2,r15
0a87f6  mov r14,0x3a78
0a87fa  mov r15,r14
0a87fc  ashr r15,#0xf
0a87fe  or r15,r15
0a8800  jmpr cc_EQ,0x0a8808
0a8802  mulu r15,r8
0a8804  mov r15,0xfe0e
0a8808  LAB_0a8808: or r2,r2
0a880a  jmpr cc_EQ,0x0a8812
0a880c  mulu r2,r14
0a880e  add r15,0xfe0e
0a8812  LAB_0a8812: mulu r14,r8
0a8814  add r15,0xfe0c
0a8818  caseD_49: mov r14,0xfe0e
0a881c  mov r8,r15
0a881e  shr r14,#0x8
0a8820  ashr r15,#0x8
0a8822  shl r8,#0x8
0a8824  or r14,r8
0a8826  calls 0x0a4ef6
0a882a  mov r8,r5
0a882c  shr r4,#0x6
0a882e  ashr r5,#0x6
0a8830  shl r8,#0xa
0a8832  or r4,r8
0a8834  mov r12,r4
0a8836  mov r13,r5
0a8838  mov r8,r12
0a883a  mov r14,r13
0a883c  sub r8,#0x0
0a883e  subc r14,#0x0
0a8840  jmpr cc_SLE,0x0a8856
0a8842  mov r8,r12
0a8844  mov r14,r13
0a8846  sub r8,#0xffff
0a884a  subc r14,#0x0
0a884c  jmpr cc_SLT,0x0a885a
0a884e  mov r12,#0xffff
0a8852  mov r13,#0x0
0a8854  jmpr cc_UC,0x0a885a
0a8856  LAB_0a8856: mov r12,#0x0
0a8858  mov r13,#0x0
0a885a  LAB_0a885a: mov r8,#0x0
0a885c  LAB_0a885c: mov 0xe5f0,r12
0a8860  mov r14,r12
0a8862  cpl r14
0a8864  mov 0xe5f2,r14
0a8868  cmp r12,0xe5f0
0a886c  jmpr cc_EQ,0x0a8872
0a886e  bset 0xfd94.0x7
0a8870  bclr 0xfdfe.0xb
0a8872  LAB_0a8872: mov r1,r9
0a8874  movb 0xcb9d,RL1
0a8878  mov r1,r9
0a887a  cplb RL1
0a887c  movb 0xcba0,RL1
0a8880  mov r2,r9
0a8882  cmpb RL2,0xcb9d
0a8886  jmpr cc_EQ,0x0a888c
0a8888  bset 0xfd94.0x7
0a888a  bclr 0xfdfe.0xb
0a888c  LAB_0a888c: mov r1,r8
0a888e  movb 0xcb9e,RL1
0a8892  mov r1,r8
0a8894  cplb RL1
0a8896  movb 0xcb9f,RL1
0a889a  mov r2,r8
0a889c  cmpb RL2,0xcb9e
0a88a0  jmpr cc_EQ,0x0a88a6
0a88a2  bset 0xfd94.0x7
0a88a4  bclr 0xfdfe.0xb
0a88a6  LAB_0a88a6: movb RL1,0xcf08
0a88aa  addb 0xcf08,RL1
0a88ae  mov r8,[r0+]
0a88b0  mov r9,[r0+]
0a88b2  rets
*/

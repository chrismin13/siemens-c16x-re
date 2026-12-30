// fuel_tc_wallfilm_integrate @ 0dd620  (748 bytes)

/* called by 0dc790: integrates fast (0xD480) and slow (0xD47E) wall-film exponential branches (plus
   optional cam branches) into total transient fuel correction 0xD47C */

short fuel_tc_wallfilm_integrate(void)

{
  ushort uVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  short sVar7;
  undefined2 uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  
  sVar7 = v_fuel_tc_delta;
  if (sVar7 < 0) {
    sVar7 = v_fuel_tc_delta;
    uVar10 = -sVar7;
  }
  else {
    uVar10 = v_fuel_tc_delta;
  }
  uVar11 = DAT_00d48c;
  uVar2 = (uint)uVar10 * (uint)uVar11 >> 9;
  uVar10 = (ushort)uVar2;
  if ((short)(uVar2 >> 0x10) == 0) {
    uVar11 = (ushort)(uVar10 < 0x7fff) << 1 | (ushort)(uVar10 == 0x7fff) << 3;
  }
  else {
    uVar11 = 0;
  }
  if ((bool)((byte)(uVar11 >> 3) | (byte)(uVar11 >> 1) & 1)) {
    uVar11 = v_vss_tc_flags;
    if ((uVar11 & 0x800) == 0) {
      uVar10 = -uVar10;
    }
  }
  else {
    uVar10 = v_vss_tc_flags;
    if ((uVar10 & 0x800) == 0) {
      uVar10 = 0x8001;
    }
    else {
      uVar10 = 0x7fff;
    }
  }
  sVar7 = v_fuel_tc_fast;
  if (sVar7 < 0) {
    sVar7 = v_fuel_tc_fast;
    uVar11 = DAT_00d488;
    sVar7 = lib_mul_u16_shr16(-sVar7,~uVar11);
    uVar8 = lib_add_sat_s16(-sVar7,uVar10);
    v_fuel_tc_fast = uVar8;
  }
  else {
    uVar11 = DAT_00d488;
    uVar8 = lib_mul_u16_shr16(sVar7,~uVar11);
    uVar8 = lib_add_sat_s16(uVar8,uVar10);
    v_fuel_tc_fast = uVar8;
  }
  sVar7 = v_fuel_tc_delta;
  if (sVar7 < 0) {
    sVar7 = v_fuel_tc_delta;
    uVar10 = -sVar7;
  }
  else {
    uVar10 = v_fuel_tc_delta;
  }
  uVar11 = DAT_00d48e;
  uVar2 = (uint)uVar10 * (uint)uVar11 >> 9;
  uVar10 = (ushort)uVar2;
  if ((short)(uVar2 >> 0x10) == 0) {
    uVar11 = (ushort)(uVar10 < 0x7fff) << 1 | (ushort)(uVar10 == 0x7fff) << 3;
  }
  else {
    uVar11 = 0;
  }
  if ((bool)((byte)(uVar11 >> 3) | (byte)(uVar11 >> 1) & 1)) {
    uVar11 = v_vss_tc_flags;
    if ((uVar11 & 0x800) == 0) {
      uVar10 = -uVar10;
    }
  }
  else {
    uVar10 = v_vss_tc_flags;
    if ((uVar10 & 0x800) == 0) {
      uVar10 = 0x8001;
    }
    else {
      uVar10 = 0x7fff;
    }
  }
  sVar7 = v_fuel_tc_slow;
  if (sVar7 < 0) {
    sVar7 = v_fuel_tc_slow;
    uVar11 = DAT_00d48a;
    sVar7 = lib_mul_u16_shr16(-sVar7,~uVar11);
    uVar8 = lib_add_sat_s16(-sVar7,uVar10);
    v_fuel_tc_slow = uVar8;
  }
  else {
    uVar11 = DAT_00d48a;
    uVar8 = lib_mul_u16_shr16(sVar7,~uVar11);
    uVar8 = lib_add_sat_s16(uVar8,uVar10);
    v_fuel_tc_slow = uVar8;
  }
  sVar7 = DAT_00d4a0;
  if (sVar7 < 0) {
    sVar7 = DAT_00d4a0;
    uVar10 = -sVar7;
  }
  else {
    uVar10 = DAT_00d4a0;
  }
  uVar11 = DAT_00d49e;
  uVar2 = (uint)uVar10 * (uint)uVar11 >> 9;
  uVar10 = (ushort)uVar2;
  if ((short)(uVar2 >> 0x10) == 0) {
    uVar11 = (ushort)(uVar10 < 0x7fff) << 1 | (ushort)(uVar10 == 0x7fff) << 3;
  }
  else {
    uVar11 = 0;
  }
  if ((bool)((byte)(uVar11 >> 3) | (byte)(uVar11 >> 1) & 1)) {
    uVar11 = v_fuel_tc_flags;
    if ((uVar11 & 0x40) == 0) {
      uVar10 = -uVar10;
    }
  }
  else {
    uVar10 = v_fuel_tc_flags;
    if ((uVar10 & 0x40) == 0) {
      uVar10 = 0x8001;
    }
    else {
      uVar10 = 0x7fff;
    }
  }
  sVar7 = DAT_00d49a;
  if (sVar7 < 0) {
    sVar7 = DAT_00d49a;
    uVar8 = DAT_00d49c;
    sVar7 = lib_mul_u16_shr16(-sVar7,uVar8);
    uVar8 = lib_add_sat_s16(-sVar7,uVar10);
    DAT_00d49a = uVar8;
  }
  else {
    uVar8 = DAT_00d49c;
    uVar8 = lib_mul_u16_shr16(sVar7,uVar8);
    uVar8 = lib_add_sat_s16(uVar8,uVar10);
    DAT_00d49a = uVar8;
  }
  sVar7 = DAT_00d4a8;
  if (sVar7 < 0) {
    sVar7 = DAT_00d4a8;
    uVar10 = -sVar7;
  }
  else {
    uVar10 = DAT_00d4a8;
  }
  uVar11 = DAT_00d4a6;
  uVar2 = (uint)uVar10 * (uint)uVar11 >> 9;
  uVar11 = (ushort)(uVar2 >> 0x10);
  uVar10 = (ushort)uVar2;
  if (uVar11 == uVar10 < 0x7fff && uVar10 == 0x7fff || uVar11 == 0 && uVar10 < 0x7fff) {
    uVar11 = v_fuel_tc_flags;
    if ((uVar11 & 0x100) == 0) {
      uVar10 = -uVar10;
    }
  }
  else {
    uVar10 = v_fuel_tc_flags;
    if ((uVar10 & 0x100) == 0) {
      uVar10 = 0x8001;
    }
    else {
      uVar10 = 0x7fff;
    }
  }
  sVar7 = DAT_00d4a2;
  if (sVar7 < 0) {
    sVar7 = DAT_00d4a2;
    uVar8 = DAT_00d4a4;
    sVar7 = lib_mul_u16_shr16(-sVar7,uVar8);
    uVar8 = lib_add_sat_s16(-sVar7,uVar10);
    DAT_00d4a2 = uVar8;
  }
  else {
    uVar8 = DAT_00d4a4;
    uVar8 = lib_mul_u16_shr16(sVar7,uVar8);
    uVar8 = lib_add_sat_s16(uVar8,uVar10);
    DAT_00d4a2 = uVar8;
  }
  uVar4 = v_fuel_tc_fast;
  uVar3 = v_fuel_tc_slow;
  uVar5 = DAT_00d49a;
  uVar10 = uVar4 + uVar3 + uVar5;
  uVar6 = DAT_00d4a2;
  uVar11 = uVar10 + uVar6;
  uVar8 = v_fuel_tc_async;
  uVar9 = lib_rt_mul_32x32();
  uVar1 = uVar11 + uVar9;
  sVar7 = ((short)uVar4 >> 0xf) + ((short)uVar3 >> 0xf) + (ushort)CARRY2(uVar4,uVar3) +
          ((short)uVar5 >> 0xf) + (ushort)CARRY2(uVar4 + uVar3,uVar5) + ((short)uVar6 >> 0xf) +
          (ushort)CARRY2(uVar10,uVar6) + ((short)uVar9 >> 0xf) + (ushort)CARRY2(uVar11,uVar9);
  v_fuel_tc_corr = (uVar1 >> 4 | sVar7 * 0x1000) + (ushort)((uVar1 & 8) != 0);
  return sVar7 >> 4;
}


/* ---- disassembly ----
0dd620  mov [-r0],r9
0dd622  mov [-r0],r8
0dd624  mov [-r0],r7
0dd626  sub r0,#0x4
0dd628  mov r4,0xd492
0dd62c  cmp r4,#0x0
0dd62e  jmpr cc_SGE,0x0dd63a
0dd630  jmpr cc_UC,0x0dd632
0dd632  LAB_0dd632: mov r7,0xd492
0dd636  neg r7
0dd638  jmpr cc_UC,0x0dd63e
0dd63a  LAB_0dd63a: mov r7,0xd492
0dd63e  LAB_0dd63e: mov r4,0xd48c
0dd642  mulu r7,r4
0dd644  mov r8,0xfe0c
0dd648  mov r7,0xfe0e
0dd64c  mov r5,r8
0dd64e  shr r7,#0x9
0dd650  shr r8,#0x9
0dd652  shl r5,#0x7
0dd654  or r7,r5
0dd656  cmp r8,#0x0
0dd658  jmpr cc_NE,0x0dd65e
0dd65a  cmp r7,#0x7fff
0dd65e  LAB_0dd65e: jmpr cc_ULE,0x0dd670
0dd660  jnb 0xfd8c.0xb,0x0dd66a
0dd664  mov r9,#0x7fff
0dd668  jmpr cc_UC,0x0dd67c
0dd66a  LAB_0dd66a: mov r9,#0x8001
0dd66e  jmpr cc_UC,0x0dd67c
0dd670  LAB_0dd670: jnb 0xfd8c.0xb,0x0dd678
0dd674  mov r9,r7
0dd676  jmpr cc_UC,0x0dd67c
0dd678  LAB_0dd678: mov r9,r7
0dd67a  neg r9
0dd67c  LAB_0dd67c: mov r4,0xd480
0dd680  cmp r4,#0x0
0dd682  jmpr cc_SLT,0x0dd69e
0dd684  mov r12,r4
0dd686  mov r13,0xd488
0dd68a  cpl r13
0dd68c  calls 0x098c20
0dd690  mov r12,r4
0dd692  mov r13,r9
0dd694  calls 0x0984b2
0dd698  mov 0xd480,r4
0dd69c  jmpr cc_UC,0x0dd6bc
0dd69e  LAB_0dd69e: mov r12,0xd480
0dd6a2  neg r12
0dd6a4  mov r13,0xd488
0dd6a8  cpl r13
0dd6aa  calls 0x098c20
0dd6ae  mov r12,r4
0dd6b0  neg r12
0dd6b2  mov r13,r9
0dd6b4  calls 0x0984b2
0dd6b8  mov 0xd480,r4
0dd6bc  LAB_0dd6bc: mov r4,0xd492
0dd6c0  cmp r4,#0x0
0dd6c2  jmpr cc_SGE,0x0dd6ce
0dd6c4  jmpr cc_UC,0x0dd6c6
0dd6c6  LAB_0dd6c6: mov r7,0xd492
0dd6ca  neg r7
0dd6cc  jmpr cc_UC,0x0dd6d2
0dd6ce  LAB_0dd6ce: mov r7,0xd492
0dd6d2  LAB_0dd6d2: mov r4,0xd48e
0dd6d6  mulu r7,r4
0dd6d8  mov r8,0xfe0c
0dd6dc  mov r7,0xfe0e
0dd6e0  mov r5,r8
0dd6e2  shr r7,#0x9
0dd6e4  shr r8,#0x9
0dd6e6  shl r5,#0x7
0dd6e8  or r7,r5
0dd6ea  cmp r8,#0x0
0dd6ec  jmpr cc_NE,0x0dd6f2
0dd6ee  cmp r7,#0x7fff
0dd6f2  LAB_0dd6f2: jmpr cc_ULE,0x0dd704
0dd6f4  jnb 0xfd8c.0xb,0x0dd6fe
0dd6f8  mov r9,#0x7fff
0dd6fc  jmpr cc_UC,0x0dd710
0dd6fe  LAB_0dd6fe: mov r9,#0x8001
0dd702  jmpr cc_UC,0x0dd710
0dd704  LAB_0dd704: jnb 0xfd8c.0xb,0x0dd70c
0dd708  mov r9,r7
0dd70a  jmpr cc_UC,0x0dd710
0dd70c  LAB_0dd70c: mov r9,r7
0dd70e  neg r9
0dd710  LAB_0dd710: mov r4,0xd47e
0dd714  cmp r4,#0x0
0dd716  jmpr cc_SLT,0x0dd732
0dd718  mov r12,r4
0dd71a  mov r13,0xd48a
0dd71e  cpl r13
0dd720  calls 0x098c20
0dd724  mov r12,r4
0dd726  mov r13,r9
0dd728  calls 0x0984b2
0dd72c  mov 0xd47e,r4
0dd730  jmpr cc_UC,0x0dd750
0dd732  LAB_0dd732: mov r12,0xd47e
0dd736  neg r12
0dd738  mov r13,0xd48a
0dd73c  cpl r13
0dd73e  calls 0x098c20
0dd742  mov r12,r4
0dd744  neg r12
0dd746  mov r13,r9
0dd748  calls 0x0984b2
0dd74c  mov 0xd47e,r4
0dd750  LAB_0dd750: mov r4,0xd4a0
0dd754  cmp r4,#0x0
0dd756  jmpr cc_SGE,0x0dd762
0dd758  jmpr cc_UC,0x0dd75a
0dd75a  LAB_0dd75a: mov r7,0xd4a0
0dd75e  neg r7
0dd760  jmpr cc_UC,0x0dd766
0dd762  LAB_0dd762: mov r7,0xd4a0
0dd766  LAB_0dd766: mov r4,0xd49e
0dd76a  mulu r7,r4
0dd76c  mov r8,0xfe0c
0dd770  mov r7,0xfe0e
0dd774  mov r5,r8
0dd776  shr r7,#0x9
0dd778  shr r8,#0x9
0dd77a  shl r5,#0x7
0dd77c  or r7,r5
0dd77e  cmp r8,#0x0
0dd780  jmpr cc_NE,0x0dd786
0dd782  cmp r7,#0x7fff
0dd786  LAB_0dd786: jmpr cc_ULE,0x0dd798
0dd788  jnb 0xfd8e.0x6,0x0dd792
0dd78c  mov r9,#0x7fff
0dd790  jmpr cc_UC,0x0dd7a4
0dd792  LAB_0dd792: mov r9,#0x8001
0dd796  jmpr cc_UC,0x0dd7a4
0dd798  LAB_0dd798: jnb 0xfd8e.0x6,0x0dd7a0
0dd79c  mov r9,r7
0dd79e  jmpr cc_UC,0x0dd7a4
0dd7a0  LAB_0dd7a0: mov r9,r7
0dd7a2  neg r9
0dd7a4  LAB_0dd7a4: mov r4,0xd49a
0dd7a8  cmp r4,#0x0
0dd7aa  jmpr cc_SLT,0x0dd7c4
0dd7ac  mov r12,r4
0dd7ae  mov r13,0xd49c
0dd7b2  calls 0x098c20
0dd7b6  mov r12,r4
0dd7b8  mov r13,r9
0dd7ba  calls 0x0984b2
0dd7be  mov 0xd49a,r4
0dd7c2  jmpr cc_UC,0x0dd7e0
0dd7c4  LAB_0dd7c4: mov r12,0xd49a
0dd7c8  neg r12
0dd7ca  mov r13,0xd49c
0dd7ce  calls 0x098c20
0dd7d2  mov r12,r4
0dd7d4  neg r12
0dd7d6  mov r13,r9
0dd7d8  calls 0x0984b2
0dd7dc  mov 0xd49a,r4
0dd7e0  LAB_0dd7e0: mov r4,0xd4a8
0dd7e4  cmp r4,#0x0
0dd7e6  jmpr cc_SGE,0x0dd7f2
0dd7e8  jmpr cc_UC,0x0dd7ea
0dd7ea  LAB_0dd7ea: mov r4,0xd4a8
0dd7ee  neg r4
0dd7f0  jmpr cc_UC,0x0dd7f6
0dd7f2  LAB_0dd7f2: mov r4,0xd4a8
0dd7f6  LAB_0dd7f6: mov r2,0xd4a6
0dd7fa  mulu r4,r2
0dd7fc  mov r5,0xfe0c
0dd800  mov r4,0xfe0e
0dd804  mov r3,r5
0dd806  shr r4,#0x9
0dd808  shr r5,#0x9
0dd80a  shl r3,#0x7
0dd80c  or r4,r3
0dd80e  mov r7,r4
0dd810  mov r8,r5
0dd812  sub r4,#0x7fff
0dd816  subc r5,#0x0
0dd818  jmpr cc_ULE,0x0dd82a
0dd81a  jnb 0xfd8e.0x8,0x0dd824
0dd81e  mov r9,#0x7fff
0dd822  jmpr cc_UC,0x0dd836
0dd824  LAB_0dd824: mov r9,#0x8001
0dd828  jmpr cc_UC,0x0dd836
0dd82a  LAB_0dd82a: jnb 0xfd8e.0x8,0x0dd832
0dd82e  mov r9,r7
0dd830  jmpr cc_UC,0x0dd836
0dd832  LAB_0dd832: mov r9,r7
0dd834  neg r9
0dd836  LAB_0dd836: mov r4,0xd4a2
0dd83a  cmp r4,#0x0
0dd83c  jmpr cc_SLT,0x0dd856
0dd83e  mov r12,r4
0dd840  mov r13,0xd4a4
0dd844  calls 0x098c20
0dd848  mov r12,r4
0dd84a  mov r13,r9
0dd84c  calls 0x0984b2
0dd850  mov 0xd4a2,r4
0dd854  jmpr cc_UC,0x0dd872
0dd856  LAB_0dd856: mov r12,0xd4a2
0dd85a  neg r12
0dd85c  mov r13,0xd4a4
0dd860  calls 0x098c20
0dd864  mov r12,r4
0dd866  neg r12
0dd868  mov r13,r9
0dd86a  calls 0x0984b2
0dd86e  mov 0xd4a2,r4
0dd872  LAB_0dd872: mov r4,0xd480
0dd876  mov r5,r4
0dd878  ashr r5,#0xf
0dd87a  mov r10,0xd47e
0dd87e  mov r11,r10
0dd880  ashr r11,#0xf
0dd882  add r4,r10
0dd884  addc r5,r11
0dd886  mov [r0],r4
0dd888  mov [r0+#0x2],r5
0dd88c  mov r4,0xd49a
0dd890  mov r5,r4
0dd892  ashr r5,#0xf
0dd894  mov r10,[r0]
0dd896  mov r11,[r0+#0x2]
0dd89a  add r10,r4
0dd89c  addc r11,r5
0dd89e  mov [r0],r10
0dd8a0  mov [r0+#0x2],r11
0dd8a4  mov r4,0xd4a2
0dd8a8  mov r5,r4
0dd8aa  ashr r5,#0xf
0dd8ac  add r10,r4
0dd8ae  addc r11,r5
0dd8b0  mov [r0],r10
0dd8b2  mov [r0+#0x2],r11
0dd8b6  mov r4,r10
0dd8b8  mov r5,r11
0dd8ba  mov r10,0xd482
0dd8be  mov r11,r10
0dd8c0  ashr r11,#0xf
0dd8c2  calls 0x0df5ea
0dd8c6  mov r4,r5
0dd8c8  ashr r5,#0xf
0dd8ca  mov r10,[r0]
0dd8cc  mov r11,[r0+#0x2]
0dd8d0  add r10,r4
0dd8d2  addc r11,r5
0dd8d4  mov [r0],r10
0dd8d6  mov [r0+#0x2],r11
0dd8da  and r10,#0x8
0dd8de  and r11,#0x0
0dd8e0  mov r4,r10
0dd8e2  or r4,r11
0dd8e4  jmpr cc_EQ,0x0dd8ea
0dd8e6  mov r9,#0x1
0dd8e8  jmpr cc_UC,0x0dd8ec
0dd8ea  LAB_0dd8ea: mov r9,#0x0
0dd8ec  LAB_0dd8ec: mov r4,[r0]
0dd8ee  mov r5,[r0+#0x2]
0dd8f2  mov r2,r5
0dd8f4  shr r4,#0x4
0dd8f6  ashr r5,#0x4
0dd8f8  shl r2,#0xc
0dd8fa  or r4,r2
0dd8fc  add r4,r9
0dd8fe  mov 0xd47c,r4
0dd902  add r0,#0x4
0dd904  mov r7,[r0+]
0dd906  mov r8,[r0+]
0dd908  mov r9,[r0+]
0dd90a  ret
*/

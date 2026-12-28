// fuel_cyl_disable_mask @ 0baece  (526 bytes)

/* Which cylinders get no petrol (0xCD26) = coil-fault cut 0xC913 OR misfire cut 0xCA93; 0xF (all)
   when power or monitor not OK. 0x704A8 can lift the misfire cut at full throttle; 0x704A9 only
   blocks enrichment during a cut. $AE CPID bits 6..9 are the per-cylinder tester tests
   (0xD352/0xD354) */

ushort fuel_cyl_disable_mask(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined4 uVar3;
  
  if (((((v_mon_faults_a & 0x2000) == 0) && ((v_pwr_flags & 0x800) != 0)) &&
      ((v_tps_start_flags & 0x20) == 0)) && ((v_thr_limp_level & 0x20) == 0)) {
    v_misf_cyl_cut_mask = v_misf_cyl_cut_mask | v_coil_cut_mask;
    if ((v_misf_cyl_cut_mask == 0) || (c_cyl_cut_no_enrich == '\0')) {
      v_cyl_cut_flags = v_cyl_cut_flags & 0xfffb;
    }
    else {
      v_cyl_cut_flags = v_cyl_cut_flags | 4;
    }
    v_inj_disable_mask = v_misf_cyl_cut_mask;
    if ((((v_eng_flags3 & 0x1000) != 0) && (c_misf_cut_off_at_wot != '\0')) &&
       (v_inj_disable_mask = v_coil_cut_mask & v_coil_fault_mask,
       v_inj_disable_mask != v_misf_cyl_cut_mask)) {
      v_misf_map_flags = v_misf_map_flags | 0x200;
    }
  }
  else {
    v_inj_disable_mask = 0xf;
  }
  uVar3 = lib_bitset_u32(0,0,6);
  DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
  DAT_00d0f6 = (ushort)uVar3;
  if ((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) {
    uVar3 = lib_bitset_u32(0,0,7);
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    if ((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) {
      uVar3 = lib_bitset_u32(0,0,8);
      DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
      DAT_00d0f6 = (ushort)uVar3;
      if (((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) &&
         (uVar3 = lib_bitset_u32(0,0,9),
         ((ushort)uVar3 & DAT_00d352) == 0 && ((ushort)((uint)uVar3 >> 0x10) & DAT_00d354) == 0)) {
        uVar1 = 0;
        goto LAB_0bb0aa;
      }
    }
  }
  DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
  DAT_00d0f6 = (ushort)uVar3;
  if ((DAT_091877 & v_eng_flags) == 0) {
    DAT_00d0cd = 0x16;
    DAT_00d0ce = 7;
    uVar1 = diag_devctl_abort_e3(0);
    uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
  }
  else {
    uVar3 = lib_bitset_u32(0,0,6);
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    if ((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) {
      uVar1 = obd_fault_get_entry_ptr(0x1e);
      uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
        v_inj_disable_mask = v_inj_disable_mask & 0xfe;
        uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
    }
    else {
      v_inj_disable_mask = v_inj_disable_mask | 1;
    }
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    uVar3 = lib_bitset_u32(0,0,7);
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    if ((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) {
      uVar1 = obd_fault_get_entry_ptr(0x1f);
      uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
        v_inj_disable_mask = v_inj_disable_mask & 0xf7;
        uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
    }
    else {
      v_inj_disable_mask = v_inj_disable_mask | 8;
    }
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    uVar3 = lib_bitset_u32(0,0,8);
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    if ((DAT_00d0f6 & DAT_00d352) == 0 && (DAT_00d0f8 & DAT_00d354) == 0) {
      uVar1 = obd_fault_get_entry_ptr(0x20);
      uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
        v_inj_disable_mask = v_inj_disable_mask & 0xfd;
        uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
    }
    else {
      v_inj_disable_mask = v_inj_disable_mask | 2;
    }
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    uVar3 = lib_bitset_u32(0,0,9);
    DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
    DAT_00d0f6 = (ushort)uVar3;
    uVar1 = DAT_00d0f6 & DAT_00d352 | DAT_00d0f8 & DAT_00d354;
    if (uVar1 == 0) {
      uVar1 = obd_fault_get_entry_ptr(0x21);
      uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      if (*(char *)((uint3)(uVar1 & 0x3fff) + 0x70000) == '\0') {
        v_inj_disable_mask = v_inj_disable_mask & 0xfb;
        uVar3 = CONCAT22(DAT_00d0f8,DAT_00d0f6);
      }
    }
    else {
      v_inj_disable_mask = v_inj_disable_mask | 4;
    }
  }
LAB_0bb0aa:
  DAT_00d0f8 = (ushort)((uint)uVar3 >> 0x10);
  DAT_00d0f6 = (ushort)uVar3;
  DAT_00c92e = '\0';
  uVar2 = 0;
  do {
    if ((1 << uVar2 & v_inj_evt_flags) == 0) {
      DAT_00c92e = DAT_00c92e + '\x01';
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 4);
  if ((v_inj_disable_mask == 0) && (v_cyl_cut_pattern == '\0')) {
    PSW = PSW & 0xffbf;
  }
  else {
    PSW = PSW | 0x40;
  }
  v_cyl_cut_flags = v_cyl_cut_flags & 0xfffd | ((PSW & 0x40) >> 6) << 1;
  return uVar1;
}


/* ---- disassembly ----
0baece  jb 0xfd20.0xd,0x0baee2
0baed2  jnb 0xfd8a.0xb,0x0baee2
0baed6  jb 0xfd6a.0x5,0x0baee2
0baeda  movb RL1,0xc804
0baede  jnb r1.0x5,0x0baeea
0baee2  LAB_0baee2: movb RL1,#0xf
0baee4  movb 0xcd26,RL1
0baee8  jmpr cc_UC,0x0baf28
0baeea  LAB_0baeea: movb RL1,0xc913
0baeee  orb 0xca93,RL1
0baef2  movb RL2,0xca93
0baef6  movb 0xcd26,RL2
0baefa  cmpb RL2,#0x0
0baefc  jmpr cc_EQ,0x0baf08
0baefe  movb RL3,0x4a9
0baf02  jmpr cc_EQ,0x0baf08
0baf04  bset 0xfd4c.0x2
0baf06  jmpr cc_UC,0x0baf0a
0baf08  LAB_0baf08: bclr 0xfd4c.0x2
0baf0a  LAB_0baf0a: jnb 0xfd7e.0xc,0x0baf28
0baf0e  movb RL1,0x4a8
0baf12  jmpr cc_EQ,0x0baf28
0baf14  movb RL2,0xc913
0baf18  andb RL2,0xc918
0baf1c  movb 0xcd26,RL2
0baf20  cmpb RL2,0xca93
0baf24  jmpr cc_EQ,0x0baf28
0baf26  bset 0xfd58.0x9
0baf28  LAB_0baf28: mov r12,#0x0
0baf2a  mov r13,#0x0
0baf2c  mov r14,#0x6
0baf2e  calls 0x0ae07a
0baf32  mov 0xd0f6,r4
0baf36  mov 0xd0f8,r5
0baf3a  and r4,0xd352
0baf3e  and r5,0xd354
0baf42  or r4,r5
0baf44  jmpr cc_NE,0x0bafa2
0baf46  mov r12,#0x0
0baf48  mov r13,#0x0
0baf4a  mov r14,#0x7
0baf4c  calls 0x0ae07a
0baf50  mov 0xd0f6,r4
0baf54  mov 0xd0f8,r5
0baf58  and r4,0xd352
0baf5c  and r5,0xd354
0baf60  or r4,r5
0baf62  jmpr cc_NE,0x0bafa2
0baf64  mov r12,#0x0
0baf66  mov r13,#0x0
0baf68  mov r14,#0x8
0baf6a  calls 0x0ae07a
0baf6e  mov 0xd0f6,r4
0baf72  mov 0xd0f8,r5
0baf76  and r4,0xd352
0baf7a  and r5,0xd354
0baf7e  or r4,r5
0baf80  jmpr cc_NE,0x0bafa2
0baf82  mov r12,#0x0
0baf84  mov r13,#0x0
0baf86  mov r14,#0x9
0baf88  calls 0x0ae07a
0baf8c  mov 0xd0f6,r4
0baf90  mov 0xd0f8,r5
0baf94  and r4,0xd352
0baf98  and r5,0xd354
0baf9c  or r4,r5
0baf9e  jmpa cc_EQ,0x0bb0aa
0bafa2  LAB_0bafa2: movbz r12,0x9877
0bafa6  and r12,0xfdbe
0bafaa  jmpa cc_EQ,0x0bb098
0bafae  mov r12,#0x0
0bafb0  mov r13,#0x0
0bafb2  mov r14,#0x6
0bafb4  calls 0x0ae07a
0bafb8  mov 0xd0f6,r4
0bafbc  mov 0xd0f8,r5
0bafc0  and r4,0xd352
0bafc4  and r5,0xd354
0bafc8  or r4,r5
0bafca  jmpr cc_EQ,0x0bafd4
0bafcc  movb RL1,#0x1
0bafce  orb 0xcd26,RL1
0bafd2  jmpr cc_UC,0x0bafe8
0bafd4  LAB_0bafd4: mov r12,#0x1e
0bafd8  calls 0x0b7484
0bafdc  movb RL1,[r4]
0bafde  jmpr cc_NE,0x0bafe8
0bafe0  movb RL1,#0xfe
0bafe4  andb 0xcd26,RL1
0bafe8  LAB_0bafe8: mov r12,#0x0
0bafea  mov r13,#0x0
0bafec  mov r14,#0x7
0bafee  calls 0x0ae07a
0baff2  mov 0xd0f6,r4
0baff6  mov 0xd0f8,r5
0baffa  and r4,0xd352
0baffe  and r5,0xd354
0bb002  or r4,r5
0bb004  jmpr cc_EQ,0x0bb00e
0bb006  movb RL1,#0x8
0bb008  orb 0xcd26,RL1
0bb00c  jmpr cc_UC,0x0bb022
0bb00e  LAB_0bb00e: mov r12,#0x1f
0bb012  calls 0x0b7484
0bb016  movb RL1,[r4]
0bb018  jmpr cc_NE,0x0bb022
0bb01a  movb RL1,#0xf7
0bb01e  andb 0xcd26,RL1
0bb022  LAB_0bb022: mov r12,#0x0
0bb024  mov r13,#0x0
0bb026  mov r14,#0x8
0bb028  calls 0x0ae07a
0bb02c  mov 0xd0f6,r4
0bb030  mov 0xd0f8,r5
0bb034  and r4,0xd352
0bb038  and r5,0xd354
0bb03c  or r4,r5
0bb03e  jmpr cc_EQ,0x0bb048
0bb040  movb RL1,#0x2
0bb042  orb 0xcd26,RL1
0bb046  jmpr cc_UC,0x0bb05c
0bb048  LAB_0bb048: mov r12,#0x20
0bb04c  calls 0x0b7484
0bb050  movb RL1,[r4]
0bb052  jmpr cc_NE,0x0bb05c
0bb054  movb RL1,#0xfd
0bb058  andb 0xcd26,RL1
0bb05c  LAB_0bb05c: mov r12,#0x0
0bb05e  mov r13,#0x0
0bb060  mov r14,#0x9
0bb062  calls 0x0ae07a
0bb066  mov 0xd0f6,r4
0bb06a  mov 0xd0f8,r5
0bb06e  and r4,0xd352
0bb072  and r5,0xd354
0bb076  or r4,r5
0bb078  jmpr cc_EQ,0x0bb082
0bb07a  movb RL1,#0x4
0bb07c  orb 0xcd26,RL1
0bb080  jmpr cc_UC,0x0bb0aa
0bb082  LAB_0bb082: mov r12,#0x21
0bb086  calls 0x0b7484
0bb08a  movb RL1,[r4]
0bb08c  jmpr cc_NE,0x0bb0aa
0bb08e  movb RL1,#0xfb
0bb092  andb 0xcd26,RL1
0bb096  jmpr cc_UC,0x0bb0aa
0bb098  LAB_0bb098: movb RL1,#0x16
0bb09c  movb 0xd0cd,RL1
0bb0a0  movb RL2,#0x7
0bb0a2  movb 0xd0ce,RL2
0bb0a6  calls 0x0ae094
0bb0aa  LAB_0bb0aa: movb 0xc92e,0xff1c
0bb0ae  mov r12,#0x0
0bb0b0  LAB_0bb0b0: mov r13,#0x1
0bb0b2  shl r13,r12
0bb0b4  and r13,0xfdde
0bb0b8  jmpr cc_NE,0x0bb0be
0bb0ba  subb 0xc92e,0xff1e
0bb0be  LAB_0bb0be: add r12,#0x1
0bb0c0  cmp r12,#0x4
0bb0c2  jmpr cc_C,0x0bb0b0
0bb0c4  movb RL1,0xcd26
0bb0c8  jmpr cc_NE,0x0bb0d0
0bb0ca  movb RL1,0xc92f
0bb0ce  jmpr cc_EQ,0x0bb0d4
0bb0d0  LAB_0bb0d0: bset 0xff10.0x6
0bb0d2  jmpr cc_UC,0x0bb0d6
0bb0d4  LAB_0bb0d4: bclr 0xff10.0x6
0bb0d6  LAB_0bb0d6: bmov 0xfd4c.0x1,0xff10.0x6
0bb0da  rets
*/

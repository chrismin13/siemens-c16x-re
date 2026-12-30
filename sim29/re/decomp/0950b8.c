// mon_prep_init @ 0950b8  (634 bytes)

/* WARNING: Removing unreachable block (ram,0x095262) */
/* WARNING: Removing unreachable block (ram,0x0952d6) */
/* WARNING: Removing unreachable block (ram,0x095242) */
/* clears 0xFD58.13-.15, 0xFD5A.0-.2 (~0xFDEE.9-.14), 0xD188/0xD18A, speed copy 0xE2B4, ign copies
   0xE2AC-0xE2B3, idle target copy 0xD18C, delay 0xE2B9=0xF3F4B; inits WDM reset DTCs 0x29/0x35 (S75
   0a6856) */

undefined1 mon_prep_init(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  char cVar7;
  byte bVar8;
  undefined1 uVar9;
  
  v_mon_vss_copy = 0;
  v_mon_vss_copy_cpl = 0xff;
  cVar7 = v_mon_vss_copy;
  if (cVar7 != '\0') {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_enable_flags;
  v_mon_enable_flags = uVar2 & 0xdfff;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x200;
  uVar2 = v_mon_enable_flags;
  if ((uVar2 & 0x2000) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_enable_flags;
  v_mon_enable_flags = uVar2 & 0xbfff;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x400;
  uVar2 = v_mon_enable_flags;
  if ((uVar2 & 0x4000) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_enable_flags;
  v_mon_enable_flags = uVar2 & 0x7fff;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x800;
  uVar2 = v_mon_enable_flags;
  if ((uVar2 & 0x8000) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_state_flags;
  v_mon_state_flags = uVar2 & 0xfffe;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x1000;
  uVar2 = v_mon_state_flags;
  if ((uVar2 & 1) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_state_flags;
  v_mon_state_flags = uVar2 & 0xfffd;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x2000;
  uVar2 = v_mon_state_flags;
  if ((uVar2 & 2) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar2 = v_mon_state_flags;
  v_mon_state_flags = uVar2 & 0xfffb;
  uVar2 = v_mon_cpl_bits_a;
  v_mon_cpl_bits_a = uVar2 | 0x4000;
  uVar2 = v_mon_state_flags;
  if ((uVar2 & 4) != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_ext_tq_inc = 0;
  v_mon_ext_tq_inc_cpl = 0xffff;
  sVar1 = v_mon_ext_tq_inc;
  if (sVar1 != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_min_tq_ofs_zero = 0;
  v_mon_min_tq_ofs_zero_cpl = 0xffff;
  sVar1 = v_mon_min_tq_ofs_zero;
  if (sVar1 != 0) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar4 = v_ign_angle_cyl_int;
  cVar7 = lib_max_u16(~bVar4,0x20);
  bVar8 = cVar7 - 0x20;
  v_mon_ign_cyl_cpl = bVar8;
  v_mon_ign_cyl_raw = ~bVar8;
  bVar4 = v_mon_ign_cyl_cpl;
  if (bVar8 != bVar4) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar4 = DAT_00e14a;
  cVar7 = lib_max_u16(~bVar4,0x20);
  bVar8 = cVar7 - 0x20;
  DAT_00e2ad = bVar8;
  DAT_00e2b6 = ~bVar8;
  bVar4 = DAT_00e2ad;
  if (bVar8 != bVar4) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar4 = DAT_00e14b;
  cVar7 = lib_max_u16(~bVar4,0x20);
  bVar8 = cVar7 - 0x20;
  DAT_00e2ae = bVar8;
  DAT_00e2b7 = ~bVar8;
  bVar4 = DAT_00e2ae;
  if (bVar8 != bVar4) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  bVar4 = DAT_00e14c;
  cVar7 = lib_max_u16(~bVar4,0x20);
  bVar8 = cVar7 - 0x20;
  DAT_00e2af = bVar8;
  DAT_00e2b8 = ~bVar8;
  bVar4 = DAT_00e2af;
  if (bVar8 != bVar4) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  uVar9 = v_mon_ign_cyl_cpl;
  v_mon_ign_cyl_snap = uVar9;
  uVar9 = DAT_00e2ad;
  DAT_00e2b1 = uVar9;
  uVar9 = DAT_00e2ae;
  DAT_00e2b2 = uVar9;
  uVar9 = DAT_00e2af;
  DAT_00e2b3 = uVar9;
  uVar2 = v_idle_rpm_target;
  v_mon_idle_target = uVar2;
  v_mon_idle_target_cpl = ~uVar2;
  sVar1 = v_mon_idle_target;
  sVar3 = v_idle_rpm_target;
  if (sVar1 != sVar3) {
    uVar2 = v_mon_wdm_flags;
    v_mon_wdm_flags = uVar2 | 0x80;
    uVar2 = v_mon_cpl_bits_b;
    v_mon_cpl_bits_b = uVar2 & 0xbfff;
  }
  v_mon_active_delay = c_mon_active_delay_cnt;
  v_mon_active_delay_cpl = ~c_mon_active_delay_cnt;
  DAT_00f67e = 0;
  DAT_00f67e = 0x10;
  *(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
  if (((*(ushort *)((uint3)((ushort)PTR_DAT_0924b6 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
     (uVar2 = DAT_00f67e, (uVar2 & 0xf) != 0)) {
    uVar5 = DAT_00f67e;
    obd_fault_report_deb(0x29,uVar5,1,1,1);
  }
  uVar2 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar6 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0xbfff | ((uVar6 & 0x40) >> 6) << 0xe;
  DAT_00f67e = 0;
  DAT_00f67e = 0x10;
  *(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) & 0xffef | 0x10;
  if (((*(ushort *)((uint3)((ushort)PTR_DAT_09252e & 0x3fff) + 0xf0000) & 0x200) == 0) ||
     (uVar2 = DAT_00f67e, (uVar2 & 0xf) != 0)) {
    uVar5 = DAT_00f67e;
    obd_fault_report_deb(0x35,uVar5,1,1,1);
    uVar2 = PSW;
    uVar9 = (undefined1)((uVar2 & 0x40) >> 6);
  }
  else {
    uVar9 = 0;
  }
  uVar5 = PSW;
  uVar2 = PSW;
  uVar6 = PSW;
  PSW = uVar6 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar5 = v_ign_coil_fault_flags;
  uVar6 = PSW;
  uVar2 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar2 & 0x7fff | ((uVar6 & 0x40) >> 6) << 0xf;
  return uVar9;
}


/* ---- disassembly ----
0950b8  mov [-r0],r6
0950ba  movb 0xe2b4,0xff1c
0950be  movb 0xe2bf,0xff1e
0950c2  movb RL4,0xe2b4
0950c6  cmpb RL4,#0x0
0950c8  jmpr cc_EQ,0x0950ce
0950ca  bset 0xfd9a.0x7
0950cc  bclr 0xfdf0.0xe
0950ce  LAB_0950ce: bclr 0xfd58.0xd
0950d0  bset 0xfdee.0x9
0950d2  jnb 0xfd58.0xd,0x0950da
0950d6  bset 0xfd9a.0x7
0950d8  bclr 0xfdf0.0xe
0950da  LAB_0950da: bclr 0xfd58.0xe
0950dc  bset 0xfdee.0xa
0950de  jnb 0xfd58.0xe,0x0950e6
0950e2  bset 0xfd9a.0x7
0950e4  bclr 0xfdf0.0xe
0950e6  LAB_0950e6: bclr 0xfd58.0xf
0950e8  bset 0xfdee.0xb
0950ea  jnb 0xfd58.0xf,0x0950f2
0950ee  bset 0xfd9a.0x7
0950f0  bclr 0xfdf0.0xe
0950f2  LAB_0950f2: bclr 0xfd5a.0x0
0950f4  bset 0xfdee.0xc
0950f6  jnb 0xfd5a.0x0,0x0950fe
0950fa  bset 0xfd9a.0x7
0950fc  bclr 0xfdf0.0xe
0950fe  LAB_0950fe: bclr 0xfd5a.0x1
095100  bset 0xfdee.0xd
095102  jnb 0xfd5a.0x1,0x09510a
095106  bset 0xfd9a.0x7
095108  bclr 0xfdf0.0xe
09510a  LAB_09510a: bclr 0xfd5a.0x2
09510c  bset 0xfdee.0xe
09510e  jnb 0xfd5a.0x2,0x095116
095112  bset 0xfd9a.0x7
095114  bclr 0xfdf0.0xe
095116  LAB_095116: mov 0xd188,0xff1c
09511a  mov 0xd18e,0xff1e
09511e  mov r4,0xd188
095122  cmp r4,#0x0
095124  jmpr cc_EQ,0x09512a
095126  bset 0xfd9a.0x7
095128  bclr 0xfdf0.0xe
09512a  LAB_09512a: mov 0xd18a,0xff1c
09512e  mov 0xd190,0xff1e
095132  mov r4,0xd18a
095136  cmp r4,#0x0
095138  jmpr cc_EQ,0x09513e
09513a  bset 0xfd9a.0x7
09513c  bclr 0xfdf0.0xe
09513e  LAB_09513e: movb RL6,0xe149
095142  cplb RL6
095144  movbz r12,RL6
095146  mov r13,#0x20
09514a  calls 0x098a34
09514e  sub r4,#0x20
095152  movb RL6,RL4
095154  movb 0xe2ac,RL6
095158  movb RL4,RL6
09515a  cplb RL4
09515c  movb 0xe2b5,RL4
095160  cmpb RL6,0xe2ac
095164  jmpr cc_EQ,0x09516a
095166  bset 0xfd9a.0x7
095168  bclr 0xfdf0.0xe
09516a  LAB_09516a: movb RL6,0xe14a
09516e  cplb RL6
095170  movbz r12,RL6
095172  mov r13,#0x20
095176  calls 0x098a34
09517a  sub r4,#0x20
09517e  movb RL6,RL4
095180  movb 0xe2ad,RL6
095184  movb RL4,RL6
095186  cplb RL4
095188  movb 0xe2b6,RL4
09518c  cmpb RL6,0xe2ad
095190  jmpr cc_EQ,0x095196
095192  bset 0xfd9a.0x7
095194  bclr 0xfdf0.0xe
095196  LAB_095196: movb RL6,0xe14b
09519a  cplb RL6
09519c  movbz r12,RL6
09519e  mov r13,#0x20
0951a2  calls 0x098a34
0951a6  sub r4,#0x20
0951aa  movb RL6,RL4
0951ac  movb 0xe2ae,RL6
0951b0  movb RL4,RL6
0951b2  cplb RL4
0951b4  movb 0xe2b7,RL4
0951b8  cmpb RL6,0xe2ae
0951bc  jmpr cc_EQ,0x0951c2
0951be  bset 0xfd9a.0x7
0951c0  bclr 0xfdf0.0xe
0951c2  LAB_0951c2: movb RL6,0xe14c
0951c6  cplb RL6
0951c8  movbz r12,RL6
0951ca  mov r13,#0x20
0951ce  calls 0x098a34
0951d2  sub r4,#0x20
0951d6  movb RL6,RL4
0951d8  movb 0xe2af,RL6
0951dc  movb RL4,RL6
0951de  cplb RL4
0951e0  movb 0xe2b8,RL4
0951e4  cmpb RL6,0xe2af
0951e8  jmpr cc_EQ,0x0951ee
0951ea  bset 0xfd9a.0x7
0951ec  bclr 0xfdf0.0xe
0951ee  LAB_0951ee: movb RL4,0xe2ac
0951f2  movb 0xe2b0,RL4
0951f6  movb RL4,0xe2ad
0951fa  movb 0xe2b1,RL4
0951fe  movb RL4,0xe2ae
095202  movb 0xe2b2,RL4
095206  movb RL4,0xe2af
09520a  movb 0xe2b3,RL4
09520e  mov r4,0xd1ac
095212  mov 0xd18c,r4
095216  cpl r4
095218  mov 0xd192,r4
09521c  mov r5,0xd18c
095220  cmp r5,0xd1ac
095224  jmpr cc_EQ,0x09522a
095226  bset 0xfd9a.0x7
095228  bclr 0xfdf0.0xe
09522a  LAB_09522a: movb RL4,0x3f4b
09522e  movb 0xe2b9,RL4
095232  movb RL5,0x3f4b
095236  cplb RL5
095238  movb 0xe2ba,RL5
09523c  cmpb RL4,0x3f4b
095240  jmpr cc_EQ,0x095246
095242  bset 0xfd9a.0x7
095244  bclr 0xfdf0.0xe
095246  LAB_095246: mov 0xf67e,0xff1c
09524a  mov r4,#0x10
09524e  mov 0xf67e,r4
095252  mov r5,0x64b6
095256  mov r2,[r5]
095258  bfldl r2,#0x10,#0x10
09525c  mov [r5],r2
09525e  mov r4,#0x1
095260  cmp r4,#0x0
095262  jmpr cc_EQ,0x0952a4
095264  jmpr cc_UC,0x095266
095266  LAB_095266: mov r4,0x64b6
09526a  mov r5,[r4]
09526c  jnb r5.0x9,0x095284
095270  jmpr cc_UC,0x095272
095272  LAB_095272: mov r4,0xf67e
095276  and r4,#0xf
09527a  cmp r4,#0x0
09527c  jmpr cc_NE,0x095284
09527e  jmpr cc_UC,0x095280
095280  LAB_095280: movb RL4,#0x0
095282  jmpr cc_UC,0x0952a0
095284  LAB_095284: mov r4,#0x1
095286  mov [-r0],r4
095288  mov r12,#0x29
09528c  mov r13,0xf67e
095290  mov r14,r4
095292  mov r15,r4
095294  calls 0x0ae28c
095298  add r0,#0x2
09529a  movb RL4,#0x0
09529c  bmov r4.0x0,0xff10.0x6
0952a0  LAB_0952a0: movbs r4,RL4
0952a2  jmpr cc_UC,0x0952b0
0952a4  LAB_0952a4: mov r4,0x64b6
0952a8  mov r5,[r4]
0952aa  shr r5,#0x8
0952ac  and r5,#0x1
0952ae  mov r4,r5
0952b0  LAB_0952b0: cmp r4,#0x0
0952b2  bmovn 0xff10.0x6,0xff10.0x3
0952b6  bmov 0xfdf6.0xe,0xff10.0x6
0952ba  mov 0xf67e,0xff1c
0952be  mov r4,#0x10
0952c2  mov 0xf67e,r4
0952c6  mov r5,0x652e
0952ca  mov r2,[r5]
0952cc  bfldl r2,#0x10,#0x10
0952d0  mov [r5],r2
0952d2  mov r4,#0x1
0952d4  cmp r4,#0x0
0952d6  jmpr cc_EQ,0x095318
0952d8  jmpr cc_UC,0x0952da
0952da  LAB_0952da: mov r4,0x652e
0952de  mov r5,[r4]
0952e0  jnb r5.0x9,0x0952f8
0952e4  jmpr cc_UC,0x0952e6
0952e6  LAB_0952e6: mov r4,0xf67e
0952ea  and r4,#0xf
0952ee  cmp r4,#0x0
0952f0  jmpr cc_NE,0x0952f8
0952f2  jmpr cc_UC,0x0952f4
0952f4  LAB_0952f4: movb RL4,#0x0
0952f6  jmpr cc_UC,0x095314
0952f8  LAB_0952f8: mov r4,#0x1
0952fa  mov [-r0],r4
0952fc  mov r12,#0x35
095300  mov r13,0xf67e
095304  mov r14,r4
095306  mov r15,r4
095308  calls 0x0ae28c
09530c  add r0,#0x2
09530e  movb RL4,#0x0
095310  bmov r4.0x0,0xff10.0x6
095314  LAB_095314: movbs r4,RL4
095316  jmpr cc_UC,0x095324
095318  LAB_095318: mov r4,0x652e
09531c  mov r5,[r4]
09531e  shr r5,#0x8
095320  and r5,#0x1
095322  mov r4,r5
095324  LAB_095324: cmp r4,#0x0
095326  bmovn 0xff10.0x6,0xff10.0x3
09532a  bmov 0xfdf6.0xf,0xff10.0x6
09532e  mov r6,[r0+]
095330  rets
*/

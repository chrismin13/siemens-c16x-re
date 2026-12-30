// lam_o2_front_amp_diag @ 0dba1a  (292 bytes)

/* 1 s (via 0c4a30): upstream O2 sensor peak-to-peak amplitude check (sub_sat(max,min) < 0xF2190)
   reporting DTC 0x49 via 0ae28c */

ushort lam_o2_front_amp_diag(void)

{
  byte bVar1;
  short sVar2;
  ushort uVar3;
  undefined2 uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar7 = 0;
  sVar2 = v_lam_bank_ptr;
  uVar6 = v_lam_cl_flags;
  if ((uVar6 & 1) == 0) {
    *(undefined1 *)((uint3)(sVar2 + 0x31U & 0x3fff) + 0xf0000) = 0;
  }
  else {
    cVar5 = DAT_00e39d;
    if ((*(char *)((uint3)(sVar2 + 0x2fU & 0x3fff) + 0xf0000) != cVar5) &&
       (uVar6 = sVar2 + 0x31, *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) != -1)) {
      *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) =
           *(char *)((uint3)(uVar6 & 0x3fff) + 0xf0000) + '\x01';
    }
  }
  bVar1 = *(byte *)((uint3)(sVar2 + 0x2fU & 0x3fff) + 0xf0000);
  uVar6 = (ushort)bVar1;
  DAT_00e39d = bVar1;
  uVar3 = v_o2_vss_flags;
  if (((((uVar3 & 0x100) == 0) && (uVar3 = v_lam_flags_a, (uVar3 & 8) == 0)) &&
      (uVar6 = v_lam_htr1_state, uVar6 == 4)) &&
     ((bVar1 = *(byte *)((uint3)(sVar2 + 0x31U & 0x3fff) + 0xf0000), uVar6 = (ushort)bVar1,
      DAT_0f1b20 < bVar1 && (uVar3 = v_lam_sw_flags, (uVar3 & 0x2000) != 0)))) {
    uVar6 = *(ushort *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000);
    if (((*(short *)((uint3)(sVar2 + 0xcU & 0x3fff) + 0xf0000) < (short)uVar6) &&
        ((uVar6 = *(ushort *)((uint3)(sVar2 + 4U & 0x3fff) + 0xf0000),
         (short)uVar6 < *(short *)((uint3)(sVar2 + 0xeU & 0x3fff) + 0xf0000) &&
         (bVar1 = *(byte *)((uint3)(sVar2 + 0x87U & 0x3fff) + 0xf0000), uVar6 = (ushort)bVar1,
         bVar1 < DAT_0f1f0f)))) &&
       (bVar1 = *(byte *)((uint3)(sVar2 + 0x86U & 0x3fff) + 0xf0000), uVar6 = (ushort)bVar1,
       bVar1 < DAT_0f1f0f)) {
      uVar6 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar2 + 0x90U & 0x3fff) + 0xf0000),
                              *(undefined2 *)((uint3)(sVar2 + 0x92U & 0x3fff) + 0xf0000));
      if (uVar6 < DAT_0f2190) {
        uVar7 = 0x18;
      }
      else {
        uVar7 = 0x10;
      }
    }
  }
  uVar3 = v_lam_flags_a;
  if ((uVar3 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925f6 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925f6 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar7 >> 4) << 4;
    if (uVar7 >> 4 == 0) {
      uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_0925f6 & 0x3fff) + 0xf0000) >> 8 & 1;
    }
    else {
      if (((*(ushort *)((uint3)((ushort)PTR_DAT_0925f6 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
         ((uVar7 & 0xf) != 0)) {
        obd_fault_report_deb(0x49,uVar7,DAT_0f1757,DAT_0f17ad,1);
        uVar6 = PSW;
        cVar5 = (char)((uVar6 & 0x40) >> 6);
      }
      else {
        cVar5 = '\0';
      }
      uVar6 = (ushort)cVar5;
    }
    uVar4 = PSW;
    uVar7 = PSW;
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
    uVar4 = DAT_00fdf8;
    uVar3 = PSW;
    uVar7 = DAT_00fdf8;
    DAT_00fdf8 = uVar7 & 0xff7f | ((uVar3 & 0x40) >> 6) << 7;
  }
  return uVar6;
}


/* ---- disassembly ----
0dba1a  mov [-r0],r9
0dba1c  mov [-r0],r8
0dba1e  mov [-r0],r6
0dba20  mov r8,#0x0
0dba22  mov r9,0xd008
0dba26  jnb 0xfdae.0x0,0x0dba4a
0dba2a  movb RL4,[r9+#0x2f]
0dba2e  cmpb RL4,0xe39d
0dba32  jmpr cc_EQ,0x0dba50
0dba34  mov r6,r9
0dba36  add r6,#0x31
0dba3a  movb RL4,[r6]
0dba3c  cmpb RL4,#0xff
0dba40  jmpr cc_NC,0x0dba50
0dba42  movb RL4,[r6]
0dba44  addb RL4,#0x1
0dba46  movb [r6],RL4
0dba48  jmpr cc_UC,0x0dba50
0dba4a  LAB_0dba4a: movb RL4,#0x0
0dba4c  movb [r9+#0x31],RL4
0dba50  LAB_0dba50: movb RL4,[r9+#0x2f]
0dba54  movb 0xe39d,RL4
0dba58  jb 0xfd8a.0x8,0x0dbabe
0dba5c  jb 0xfd4a.0x3,0x0dbabe
0dba60  mov r4,0xd03a
0dba64  cmp r4,#0x4
0dba66  jmpr cc_NE,0x0dbabe
0dba68  movb RL4,[r9+#0x31]
0dba6c  cmpb RL4,0x1b20
0dba70  jmpr cc_ULE,0x0dbabe
0dba72  jnb 0xfdb2.0xd,0x0dbabe
0dba76  mov r6,r9
0dba78  add r6,#0x4
0dba7a  mov r4,[r6]
0dba7c  mov r5,[r9+#0xc]
0dba80  cmp r4,r5
0dba82  jmpr cc_SLE,0x0dbabe
0dba84  mov r4,[r6]
0dba86  mov r5,[r9+#0xe]
0dba8a  cmp r4,r5
0dba8c  jmpr cc_SGE,0x0dbabe
0dba8e  movb RL4,[r9+#0x87]
0dba92  cmpb RL4,0x1f0f
0dba96  jmpr cc_NC,0x0dbabe
0dba98  movb RL4,[r9+#0x86]
0dba9c  cmpb RL4,0x1f0f
0dbaa0  jmpr cc_NC,0x0dbabe
0dbaa2  mov r12,[r9+#0x90]
0dbaa6  mov r13,[r9+#0x92]
0dbaaa  calls 0x09909e
0dbaae  cmp r4,0x2190
0dbab2  jmpr cc_C,0x0dbaba
0dbab4  mov r8,#0x10
0dbab8  jmpr cc_UC,0x0dbabe
0dbaba  LAB_0dbaba: mov r8,#0x18
0dbabe  LAB_0dbabe: jb 0xfd4a.0x3,0x0dbb36
0dbac2  mov r4,#0x10
0dbac6  and r4,r8
0dbac8  shr r4,#0x4
0dbaca  mov r5,0x65f6
0dbace  and r4,#0x1
0dbad0  shl r4,#0x4
0dbad2  mov r2,[r5]
0dbad4  and r2,#0xffef
0dbad8  or r2,r4
0dbada  shr r4,#0x4
0dbadc  mov [r5],r2
0dbade  cmp r4,#0x0
0dbae0  jmpr cc_EQ,0x0dbb20
0dbae2  jmpr cc_UC,0x0dbae4
0dbae4  LAB_0dbae4: mov r4,0x65f6
0dbae8  mov r5,[r4]
0dbaea  jnb r5.0x9,0x0dbafe
0dbaee  jmpr cc_UC,0x0dbaf0
0dbaf0  LAB_0dbaf0: mov r4,#0xf
0dbaf2  and r4,r8
0dbaf4  cmp r4,#0x0
0dbaf6  jmpr cc_NE,0x0dbafe
0dbaf8  jmpr cc_UC,0x0dbafa
0dbafa  LAB_0dbafa: movb RL4,#0x0
0dbafc  jmpr cc_UC,0x0dbb1c
0dbafe  LAB_0dbafe: mov r4,#0x1
0dbb00  mov [-r0],r4
0dbb02  mov r12,#0x49
0dbb06  mov r13,r8
0dbb08  movbz r14,0x1757
0dbb0c  movbz r15,0x17ad
0dbb10  calls 0x0ae28c
0dbb14  add r0,#0x2
0dbb16  movb RL4,#0x0
0dbb18  bmov r4.0x0,0xff10.0x6
0dbb1c  LAB_0dbb1c: movbs r4,RL4
0dbb1e  jmpr cc_UC,0x0dbb2c
0dbb20  LAB_0dbb20: mov r4,0x65f6
0dbb24  mov r5,[r4]
0dbb26  shr r5,#0x8
0dbb28  and r5,#0x1
0dbb2a  mov r4,r5
0dbb2c  LAB_0dbb2c: cmp r4,#0x0
0dbb2e  bmovn 0xff10.0x6,0xff10.0x3
0dbb32  bmov 0xfdf8.0x7,0xff10.0x6
0dbb36  LAB_0dbb36: mov r6,[r0+]
0dbb38  mov r8,[r0+]
0dbb3a  mov r9,[r0+]
0dbb3c  rets
*/

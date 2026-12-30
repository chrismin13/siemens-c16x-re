// ign_coil_diag_dtc @ 0b412e  (1094 bytes)

/* Segment task 0x0A & 10 ms task 0x15: 2-coil wasted-spark primary/secondary fault evaluation
   (cyl->coil 0x92DA0), calls 0x0AE28C (0xF1726/27), updates 0xFDF6.5/.8 & 0xFD3A.7/.8 */

void ign_coil_diag_dtc(void)

{
  ushort uVar1;
  short sVar2;
  byte bVar3;
  undefined2 uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = 0;
  uVar7 = 0;
  bVar3 = DAT_00e2c3;
  DAT_00e173 = *(undefined1 *)((uint3)bVar3 + 0x92da0);
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x100) == 0) || (sVar2 = DAT_00cad2, sVar2 == 0)) {
    uVar1 = v_eng_state_flags;
    if (((uVar1 & 0x100) == 0) || (sVar2 = DAT_00cad4, sVar2 == 0)) {
      cVar5 = DAT_00e173;
    }
    else {
      cVar5 = '\x01';
    }
  }
  else {
    cVar5 = '\0';
  }
  if (cVar5 == '\0') {
    uVar1 = v_mon_flags_fd22;
    if (((uVar1 & 0x40) == 0) &&
       ((uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0 ||
        ((uVar1 = DAT_00ca9e, (uVar1 & 0x80) != 0 && (sVar2 = DAT_00cad2, sVar2 != 0)))))) {
      uVar6 = 0x10;
      uVar7 = 0x10;
      uVar1 = DAT_00f89c;
      if ((uVar1 & 1) == 0) {
        uVar1 = v_ign_coil_diag_cut;
        if ((uVar1 & 1) != 0) {
          uVar7 = 0x11;
        }
      }
      else {
        uVar1 = DAT_00f89a;
        if (((uVar1 & 1) == 0) && (uVar1 = v_ign_coil_diag_cut, (uVar1 & 1) == 0)) {
          uVar1 = DAT_00f898;
          if (((uVar1 & 1) != 0) || (uVar1 = DAT_00f896, (uVar1 & 1) != 0)) {
            uVar6 = 0x11;
            uVar1 = DAT_00f898;
            DAT_00f898 = uVar1 & 0xfffe;
            uVar1 = DAT_00f896;
            DAT_00f896 = uVar1 & 0xfffe;
          }
        }
        else {
          uVar7 = 0x11;
          uVar1 = DAT_00f89a;
          DAT_00f89a = uVar1 & 0xfffe;
        }
      }
    }
    else {
      uVar1 = DAT_00f89a;
      DAT_00f89a = uVar1 & 0xfffe;
      uVar1 = DAT_00f898;
      DAT_00f898 = uVar1 & 0xfffe;
      uVar1 = DAT_00f896;
      DAT_00f896 = uVar1 & 0xfffe;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_0926e6 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0926e6 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar7 >> 4) << 4;
    if ((uVar7 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0926e6 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar7 & 0xf) != 0)))) {
      obd_fault_report_deb(0x61,uVar7,DAT_0f1727,DAT_0f177d,1);
    }
    uVar1 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xffef | ((uVar7 & 0x40) >> 6) << 4;
    *(ushort *)((uint3)((ushort)PTR_DAT_0926d2 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0926d2 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar6 >> 4) << 4;
    if ((uVar6 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0926d2 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(0x5f,uVar6,DAT_0f1726,DAT_0f177c,1);
    }
    uVar1 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xfff7 | ((uVar6 & 0x40) >> 6) << 3;
    uVar1 = v_ign_coil_fault_flags;
    if (((uVar1 & 8) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x10) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar6 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xffdf | ((uVar6 & 0x40) >> 6) << 5;
  }
  else if (cVar5 == '\x01') {
    uVar1 = v_mon_flags_fd22;
    if (((uVar1 & 0x40) == 0) &&
       ((uVar1 = v_eng_state_flags, (uVar1 & 0x100) == 0 ||
        ((uVar1 = DAT_00caa0, (uVar1 & 0x80) != 0 && (sVar2 = DAT_00cad4, sVar2 != 0)))))) {
      uVar6 = 0x10;
      uVar7 = 0x10;
      uVar1 = DAT_00f89c;
      if ((uVar1 & 2) == 0) {
        uVar1 = v_ign_coil_diag_cut;
        if ((uVar1 & 2) != 0) {
          uVar7 = 0x11;
        }
      }
      else {
        uVar1 = DAT_00f89a;
        if (((uVar1 & 2) == 0) && (uVar1 = v_ign_coil_diag_cut, (uVar1 & 2) == 0)) {
          uVar1 = DAT_00f898;
          if (((uVar1 & 2) != 0) || (uVar1 = DAT_00f896, (uVar1 & 2) != 0)) {
            uVar6 = 0x11;
            uVar1 = DAT_00f898;
            DAT_00f898 = uVar1 & 0xfffd;
            uVar1 = DAT_00f896;
            DAT_00f896 = uVar1 & 0xfffd;
          }
        }
        else {
          uVar7 = 0x11;
          uVar1 = DAT_00f89a;
          DAT_00f89a = uVar1 & 0xfffd;
        }
      }
    }
    else {
      uVar1 = DAT_00f89a;
      DAT_00f89a = uVar1 & 0xfffd;
      uVar1 = DAT_00f898;
      DAT_00f898 = uVar1 & 0xfffd;
      uVar1 = DAT_00f896;
      DAT_00f896 = uVar1 & 0xfffd;
    }
    *(ushort *)((uint3)((ushort)PTR_DAT_0926f0 & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0926f0 & 0x3fff) + 0xf0000) & 0xffef |
         (uVar7 >> 4) << 4;
    if ((uVar7 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0926f0 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar7 & 0xf) != 0)))) {
      obd_fault_report_deb(0x62,uVar7,DAT_0f1727,DAT_0f177d,1);
    }
    uVar1 = PSW;
    uVar7 = PSW;
    PSW = uVar7 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar7 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xff7f | ((uVar7 & 0x40) >> 6) << 7;
    *(ushort *)((uint3)((ushort)PTR_DAT_0926dc & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0926dc & 0x3fff) + 0xf0000) & 0xffef |
         (uVar6 >> 4) << 4;
    if ((uVar6 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0926dc & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar6 & 0xf) != 0)))) {
      obd_fault_report_deb(0x60,uVar6,DAT_0f1726,DAT_0f177c,1);
    }
    uVar1 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
    uVar6 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xffbf | uVar6 & 0x40;
    uVar1 = v_ign_coil_fault_flags;
    if (((uVar1 & 0x40) == 0) && (uVar1 = v_ign_coil_fault_flags, (uVar1 & 0x80) == 0)) {
      uVar1 = PSW;
      PSW = uVar1 & 0xffbf;
    }
    else {
      uVar1 = PSW;
      PSW = uVar1 | 0x40;
    }
    uVar6 = PSW;
    uVar1 = v_ign_coil_fault_flags;
    v_ign_coil_fault_flags = uVar1 & 0xfeff | ((uVar6 & 0x40) >> 6) << 8;
  }
  uVar6 = v_ign_coil_fault_flags;
  uVar1 = v_ign_flags_b;
  v_ign_flags_b = uVar1 & 0xfeff | ((uVar6 & 0x20) >> 5) << 8;
  uVar1 = v_ign_flags_b;
  uVar7 = v_ign_coil_fault_flags;
  uVar6 = v_ign_flags_b;
  v_ign_flags_b = uVar6 & 0xfeff | uVar1 & 0x100 | uVar7 & 0x100;
  uVar6 = v_ign_coil_fault_flags;
  uVar1 = v_ign_coil_fault_flags;
  uVar1 = (uVar1 & 0x100) >> 8;
  if (((uVar6 & 0x20) >> 5) * 2 + uVar1 + uVar1 < 3) {
    uVar1 = DAT_00fd9e;
    uVar1 = (uVar1 & 0x200) >> 9;
    uVar6 = DAT_00fd9e;
    uVar6 = (uVar6 & 0x100) >> 8;
    if ((uVar1 | uVar6 << 1 | uVar1 << 2 | uVar6 << 3) != 0xf) {
      cVar5 = DAT_00e2c3;
      if (cVar5 == '\0') {
        uVar4 = v_ign_flags_b;
        uVar6 = DAT_00fd9e;
        uVar1 = v_ign_flags_b;
        v_ign_flags_b = uVar1 & 0xff7f | ((uVar6 & 0x200) >> 9) << 7;
        uVar1 = DAT_00fd9e;
        DAT_00fd9e = uVar1 & 0xfdff;
      }
      else if (cVar5 == '\x01') {
        uVar4 = v_ign_flags_b;
        uVar6 = DAT_00fd9e;
        uVar1 = v_ign_flags_b;
        v_ign_flags_b = uVar1 & 0xff7f | ((uVar6 & 0x100) >> 8) << 7;
        uVar1 = DAT_00fd9e;
        DAT_00fd9e = uVar1 & 0xfeff;
      }
      else if (cVar5 == '\x02') {
        uVar4 = v_ign_flags_b;
        uVar6 = DAT_00fd9e;
        uVar1 = v_ign_flags_b;
        v_ign_flags_b = uVar1 & 0xff7f | ((uVar6 & 0x200) >> 9) << 7;
        uVar1 = DAT_00fd9e;
        DAT_00fd9e = uVar1 & 0xfdff;
      }
      else if (cVar5 == '\x03') {
        uVar4 = v_ign_flags_b;
        uVar6 = DAT_00fd9e;
        uVar1 = v_ign_flags_b;
        v_ign_flags_b = uVar1 & 0xff7f | ((uVar6 & 0x100) >> 8) << 7;
        uVar1 = DAT_00fd9e;
        DAT_00fd9e = uVar1 & 0xfeff;
      }
      else {
        uVar1 = v_ign_flags_b;
        v_ign_flags_b = uVar1 & 0xff7f;
      }
      goto LAB_0b4544;
    }
  }
  uVar1 = v_ign_flags_b;
  v_ign_flags_b = uVar1 & 0xff7f;
  cVar5 = DAT_00e2c3;
  if (cVar5 == '\0') {
    uVar1 = DAT_00fd9e;
    DAT_00fd9e = uVar1 & 0xfdff;
  }
  else if (cVar5 == '\x01') {
    uVar1 = DAT_00fd9e;
    DAT_00fd9e = uVar1 & 0xfeff;
  }
  else if (cVar5 == '\x02') {
    uVar1 = DAT_00fd9e;
    DAT_00fd9e = uVar1 & 0xfdff;
  }
  else if (cVar5 == '\x03') {
    uVar1 = DAT_00fd9e;
    DAT_00fd9e = uVar1 & 0xfeff;
  }
LAB_0b4544:
  uVar1 = v_ign_flags_b;
  if ((uVar1 & 0x80) == 0) {
    bVar3 = DAT_00e172;
    DAT_00e172 = bVar3 & 7;
  }
  else {
    bVar3 = DAT_00e172;
    DAT_00e172 = bVar3 | 8;
  }
  bVar3 = DAT_00e172;
  DAT_00e172 = bVar3 >> 1;
  uVar1 = PSW;
  if ((uVar1 & 2) == 0) {
    uVar1 = v_ign_flags_b;
    v_ign_flags_b = uVar1 & 0xff7f;
  }
  else {
    uVar1 = v_ign_flags_b;
    v_ign_flags_b = uVar1 | 0x80;
  }
  return;
}


/* ---- disassembly ----
0b412e  mov [-r0],r9
0b4130  mov [-r0],r8
0b4132  mov [-r0],r7
0b4134  mov [-r0],r6
0b4136  mov r8,#0x0
0b4138  mov r9,#0x0
0b413a  movbz r4,0xe2c3
0b413e  movb RL5,[r4+#0x6da0]
0b4142  movb 0xe173,RL5
0b4146  jnb 0xfd30.0x8,0x0b4156
0b414a  mov r4,0xcad2
0b414e  cmp r4,#0x0
0b4150  jmpr cc_EQ,0x0b4156
0b4152  movb RL6,#0x0
0b4154  jmpr cc_UC,0x0b416a
0b4156  LAB_0b4156: jnb 0xfd30.0x8,0x0b4166
0b415a  mov r4,0xcad4
0b415e  cmp r4,#0x0
0b4160  jmpr cc_EQ,0x0b4166
0b4162  movb RL6,#0x1
0b4164  jmpr cc_UC,0x0b416a
0b4166  LAB_0b4166: movb RL6,0xe173
0b416a  LAB_0b416a: cmpb RL6,#0x0
0b416c  jmpr cc_EQ,0x0b4176
0b416e  cmpb RL6,#0x1
0b4170  jmpr cc_EQ,0x0b4202
0b4172  jmpa cc_UC,0x0b4498
0b4176  LAB_0b4176: jnb 0xfd22.0x6,0x0b417e
0b417a  jmpa cc_UC,0x0b438a
0b417e  LAB_0b417e: jnb 0xfd30.0x8,0x0b4198
0b4182  mov r4,0xca9e
0b4186  jb r4.0x7,0x0b418e
0b418a  jmpa cc_UC,0x0b438a
0b418e  LAB_0b418e: mov r5,0xcad2
0b4192  cmp r5,#0x0
0b4194  jmpa cc_EQ,0x0b438a
0b4198  LAB_0b4198: mov r8,#0x10
0b419c  mov r9,#0x10
0b41a0  mov r4,0xf89c
0b41a4  and r4,#0x1
0b41a6  cmp r4,#0x0
0b41a8  jmpr cc_EQ,0x0b41f2
0b41aa  mov r4,0xf89a
0b41ae  and r4,#0x1
0b41b0  cmp r4,#0x0
0b41b2  jmpr cc_NE,0x0b41b8
0b41b4  jnb 0xfdce.0x0,0x0b41c8
0b41b8  LAB_0b41b8: mov r9,#0x11
0b41bc  mov r4,#0xfffe
0b41c0  and 0xf89a,r4
0b41c4  jmpa cc_UC,0x0b439a
0b41c8  LAB_0b41c8: mov r4,0xf898
0b41cc  and r4,#0x1
0b41ce  cmp r4,#0x0
0b41d0  jmpr cc_NE,0x0b41de
0b41d2  mov r4,0xf896
0b41d6  and r4,#0x1
0b41d8  cmp r4,#0x0
0b41da  jmpa cc_EQ,0x0b439a
0b41de  LAB_0b41de: mov r8,#0x11
0b41e2  mov r4,#0xfffe
0b41e6  and 0xf898,r4
0b41ea  and 0xf896,r4
0b41ee  jmpa cc_UC,0x0b439a
0b41f2  LAB_0b41f2: jb 0xfdce.0x0,0x0b41fa
0b41f6  jmpa cc_UC,0x0b439a
0b41fa  LAB_0b41fa: mov r9,#0x11
0b41fe  jmpa cc_UC,0x0b439a
0b4202  LAB_0b4202: jb 0xfd22.0x6,0x0b4278
0b4206  jnb 0xfd30.0x8,0x0b421a
0b420a  mov r4,0xcaa0
0b420e  jnb r4.0x7,0x0b4278
0b4212  mov r5,0xcad4
0b4216  cmp r5,#0x0
0b4218  jmpr cc_EQ,0x0b4278
0b421a  LAB_0b421a: mov r8,#0x10
0b421e  mov r9,#0x10
0b4222  mov r4,0xf89c
0b4226  and r4,#0x2
0b4228  cmp r4,#0x0
0b422a  jmpr cc_EQ,0x0b426e
0b422c  mov r4,0xf89a
0b4230  and r4,#0x2
0b4232  cmp r4,#0x0
0b4234  jmpr cc_NE,0x0b423a
0b4236  jnb 0xfdce.0x1,0x0b4248
0b423a  LAB_0b423a: mov r9,#0x11
0b423e  mov r4,#0xfffd
0b4242  and 0xf89a,r4
0b4246  jmpr cc_UC,0x0b4288
0b4248  LAB_0b4248: mov r4,0xf898
0b424c  and r4,#0x2
0b424e  cmp r4,#0x0
0b4250  jmpr cc_NE,0x0b425c
0b4252  mov r4,0xf896
0b4256  and r4,#0x2
0b4258  cmp r4,#0x0
0b425a  jmpr cc_EQ,0x0b4288
0b425c  LAB_0b425c: mov r8,#0x11
0b4260  mov r4,#0xfffd
0b4264  and 0xf898,r4
0b4268  and 0xf896,r4
0b426c  jmpr cc_UC,0x0b4288
0b426e  LAB_0b426e: jnb 0xfdce.0x1,0x0b4288
0b4272  mov r9,#0x11
0b4276  jmpr cc_UC,0x0b4288
0b4278  LAB_0b4278: mov r4,#0xfffd
0b427c  and 0xf89a,r4
0b4280  and 0xf898,r4
0b4284  and 0xf896,r4
0b4288  LAB_0b4288: mov r4,#0x10
0b428c  and r4,r9
0b428e  shr r4,#0x4
0b4290  mov r5,0x66f0
0b4294  and r4,#0x1
0b4296  shl r4,#0x4
0b4298  mov r2,[r5]
0b429a  and r2,#0xffef
0b429e  or r2,r4
0b42a0  shr r4,#0x4
0b42a2  mov [r5],r2
0b42a4  cmp r4,#0x0
0b42a6  jmpr cc_EQ,0x0b42e6
0b42a8  jmpr cc_UC,0x0b42aa
0b42aa  LAB_0b42aa: mov r4,0x66f0
0b42ae  mov r5,[r4]
0b42b0  jnb r5.0x9,0x0b42c4
0b42b4  jmpr cc_UC,0x0b42b6
0b42b6  LAB_0b42b6: mov r4,#0xf
0b42b8  and r4,r9
0b42ba  cmp r4,#0x0
0b42bc  jmpr cc_NE,0x0b42c4
0b42be  jmpr cc_UC,0x0b42c0
0b42c0  LAB_0b42c0: movb RL4,#0x0
0b42c2  jmpr cc_UC,0x0b42e2
0b42c4  LAB_0b42c4: mov r4,#0x1
0b42c6  mov [-r0],r4
0b42c8  mov r12,#0x62
0b42cc  mov r13,r9
0b42ce  movbz r14,0x1727
0b42d2  movbz r15,0x177d
0b42d6  calls 0x0ae28c
0b42da  add r0,#0x2
0b42dc  movb RL4,#0x0
0b42de  bmov r4.0x0,0xff10.0x6
0b42e2  LAB_0b42e2: movbs r4,RL4
0b42e4  jmpr cc_UC,0x0b42f2
0b42e6  LAB_0b42e6: mov r4,0x66f0
0b42ea  mov r5,[r4]
0b42ec  shr r5,#0x8
0b42ee  and r5,#0x1
0b42f0  mov r4,r5
0b42f2  LAB_0b42f2: cmp r4,#0x0
0b42f4  bmovn 0xff10.0x6,0xff10.0x3
0b42f8  bmov 0xfdf6.0x7,0xff10.0x6
0b42fc  mov r4,#0x10
0b4300  and r4,r8
0b4302  shr r4,#0x4
0b4304  mov r5,0x66dc
0b4308  and r4,#0x1
0b430a  shl r4,#0x4
0b430c  mov r2,[r5]
0b430e  and r2,#0xffef
0b4312  or r2,r4
0b4314  shr r4,#0x4
0b4316  mov [r5],r2
0b4318  cmp r4,#0x0
0b431a  jmpr cc_EQ,0x0b435a
0b431c  jmpr cc_UC,0x0b431e
0b431e  LAB_0b431e: mov r4,0x66dc
0b4322  mov r5,[r4]
0b4324  jnb r5.0x9,0x0b4338
0b4328  jmpr cc_UC,0x0b432a
0b432a  LAB_0b432a: mov r4,#0xf
0b432c  and r4,r8
0b432e  cmp r4,#0x0
0b4330  jmpr cc_NE,0x0b4338
0b4332  jmpr cc_UC,0x0b4334
0b4334  LAB_0b4334: movb RL4,#0x0
0b4336  jmpr cc_UC,0x0b4356
0b4338  LAB_0b4338: mov r4,#0x1
0b433a  mov [-r0],r4
0b433c  mov r12,#0x60
0b4340  mov r13,r8
0b4342  movbz r14,0x1726
0b4346  movbz r15,0x177c
0b434a  calls 0x0ae28c
0b434e  add r0,#0x2
0b4350  movb RL4,#0x0
0b4352  bmov r4.0x0,0xff10.0x6
0b4356  LAB_0b4356: movbs r4,RL4
0b4358  jmpr cc_UC,0x0b4366
0b435a  LAB_0b435a: mov r4,0x66dc
0b435e  mov r5,[r4]
0b4360  shr r5,#0x8
0b4362  and r5,#0x1
0b4364  mov r4,r5
0b4366  LAB_0b4366: cmp r4,#0x0
0b4368  bmovn 0xff10.0x6,0xff10.0x3
0b436c  bmov 0xfdf6.0x6,0xff10.0x6
0b4370  jb 0xfdf6.0x6,0x0b437c
0b4374  jmpr cc_UC,0x0b4376
0b4376  LAB_0b4376: jb 0xfdf6.0x7,0x0b437c
0b437a  jmpr cc_UC,0x0b4380
0b437c  LAB_0b437c: bset 0xff10.0x6
0b437e  jmpr cc_UC,0x0b4382
0b4380  LAB_0b4380: bclr 0xff10.0x6
0b4382  LAB_0b4382: bmov 0xfdf6.0x8,0xff10.0x6
0b4386  jmpa cc_UC,0x0b4498
0b438a  LAB_0b438a: mov r4,#0xfffe
0b438e  and 0xf89a,r4
0b4392  and 0xf898,r4
0b4396  and 0xf896,r4
0b439a  LAB_0b439a: mov r4,#0x10
0b439e  and r4,r9
0b43a0  shr r4,#0x4
0b43a2  mov r5,0x66e6
0b43a6  and r4,#0x1
0b43a8  shl r4,#0x4
0b43aa  mov r2,[r5]
0b43ac  and r2,#0xffef
0b43b0  or r2,r4
0b43b2  shr r4,#0x4
0b43b4  mov [r5],r2
0b43b6  cmp r4,#0x0
0b43b8  jmpr cc_EQ,0x0b43f8
0b43ba  jmpr cc_UC,0x0b43bc
0b43bc  LAB_0b43bc: mov r4,0x66e6
0b43c0  mov r5,[r4]
0b43c2  jnb r5.0x9,0x0b43d6
0b43c6  jmpr cc_UC,0x0b43c8
0b43c8  LAB_0b43c8: mov r4,#0xf
0b43ca  and r4,r9
0b43cc  cmp r4,#0x0
0b43ce  jmpr cc_NE,0x0b43d6
0b43d0  jmpr cc_UC,0x0b43d2
0b43d2  LAB_0b43d2: movb RL4,#0x0
0b43d4  jmpr cc_UC,0x0b43f4
0b43d6  LAB_0b43d6: mov r4,#0x1
0b43d8  mov [-r0],r4
0b43da  mov r12,#0x61
0b43de  mov r13,r9
0b43e0  movbz r14,0x1727
0b43e4  movbz r15,0x177d
0b43e8  calls 0x0ae28c
0b43ec  add r0,#0x2
0b43ee  movb RL4,#0x0
0b43f0  bmov r4.0x0,0xff10.0x6
0b43f4  LAB_0b43f4: movbs r4,RL4
0b43f6  jmpr cc_UC,0x0b4404
0b43f8  LAB_0b43f8: mov r4,0x66e6
0b43fc  mov r5,[r4]
0b43fe  shr r5,#0x8
0b4400  and r5,#0x1
0b4402  mov r4,r5
0b4404  LAB_0b4404: cmp r4,#0x0
0b4406  bmovn 0xff10.0x6,0xff10.0x3
0b440a  bmov 0xfdf6.0x4,0xff10.0x6
0b440e  mov r4,#0x10
0b4412  and r4,r8
0b4414  shr r4,#0x4
0b4416  mov r5,0x66d2
0b441a  and r4,#0x1
0b441c  shl r4,#0x4
0b441e  mov r2,[r5]
0b4420  and r2,#0xffef
0b4424  or r2,r4
0b4426  shr r4,#0x4
0b4428  mov [r5],r2
0b442a  cmp r4,#0x0
0b442c  jmpr cc_EQ,0x0b446c
0b442e  jmpr cc_UC,0x0b4430
0b4430  LAB_0b4430: mov r4,0x66d2
0b4434  mov r5,[r4]
0b4436  jnb r5.0x9,0x0b444a
0b443a  jmpr cc_UC,0x0b443c
0b443c  LAB_0b443c: mov r4,#0xf
0b443e  and r4,r8
0b4440  cmp r4,#0x0
0b4442  jmpr cc_NE,0x0b444a
0b4444  jmpr cc_UC,0x0b4446
0b4446  LAB_0b4446: movb RL4,#0x0
0b4448  jmpr cc_UC,0x0b4468
0b444a  LAB_0b444a: mov r4,#0x1
0b444c  mov [-r0],r4
0b444e  mov r12,#0x5f
0b4452  mov r13,r8
0b4454  movbz r14,0x1726
0b4458  movbz r15,0x177c
0b445c  calls 0x0ae28c
0b4460  add r0,#0x2
0b4462  movb RL4,#0x0
0b4464  bmov r4.0x0,0xff10.0x6
0b4468  LAB_0b4468: movbs r4,RL4
0b446a  jmpr cc_UC,0x0b4478
0b446c  LAB_0b446c: mov r4,0x66d2
0b4470  mov r5,[r4]
0b4472  shr r5,#0x8
0b4474  and r5,#0x1
0b4476  mov r4,r5
0b4478  LAB_0b4478: cmp r4,#0x0
0b447a  bmovn 0xff10.0x6,0xff10.0x3
0b447e  bmov 0xfdf6.0x3,0xff10.0x6
0b4482  jb 0xfdf6.0x3,0x0b448e
0b4486  jmpr cc_UC,0x0b4488
0b4488  LAB_0b4488: jb 0xfdf6.0x4,0x0b448e
0b448c  jmpr cc_UC,0x0b4492
0b448e  LAB_0b448e: bset 0xff10.0x6
0b4490  jmpr cc_UC,0x0b4494
0b4492  LAB_0b4492: bclr 0xff10.0x6
0b4494  LAB_0b4494: bmov 0xfdf6.0x5,0xff10.0x6
0b4498  LAB_0b4498: bmov 0xfd3a.0x8,0xfdf6.0x5
0b449c  bor 0xfd3a.0x8,0xfdf6.0x8
0b44a0  movb RL7,#0x0
0b44a2  bmov r7.0x0,0xfdf6.0x5
0b44a6  movbz r4,RL7
0b44a8  movb RL1,#0x0
0b44aa  bmov r1.0x0,0xfdf6.0x8
0b44ae  movbz r5,RL1
0b44b0  add r4,r5
0b44b2  movbz r5,RL7
0b44b4  add r4,r5
0b44b6  movbz r5,RL1
0b44b8  add r4,r5
0b44ba  cmp r4,#0x2
0b44bc  jmpr cc_SGT,0x0b451e
0b44be  movb RL7,#0x0
0b44c0  bmov r7.0x0,0xfd9e.0x9
0b44c4  movbz r4,RL7
0b44c6  movb RL1,#0x0
0b44c8  bmov r1.0x0,0xfd9e.0x8
0b44cc  movbz r5,RL1
0b44ce  shl r5,#0x1
0b44d0  or r4,r5
0b44d2  movbz r5,RL7
0b44d4  shl r5,#0x2
0b44d6  or r4,r5
0b44d8  movbz r5,RL1
0b44da  shl r5,#0x3
0b44dc  or r4,r5
0b44de  cmp r4,#0xf
0b44e2  jmpr cc_EQ,0x0b451e
0b44e4  movb RL4,0xe2c3
0b44e8  cmpb RL4,#0x0
0b44ea  jmpr cc_EQ,0x0b44fa
0b44ec  cmpb RL4,#0x1
0b44ee  jmpr cc_EQ,0x0b4502
0b44f0  cmpb RL4,#0x2
0b44f2  jmpr cc_EQ,0x0b450a
0b44f4  cmpb RL4,#0x3
0b44f6  jmpr cc_EQ,0x0b4512
0b44f8  jmpr cc_UC,0x0b451a
0b44fa  LAB_0b44fa: bmov 0xfd3a.0x7,0xfd9e.0x9
0b44fe  bclr 0xfd9e.0x9
0b4500  jmpr cc_UC,0x0b4544
0b4502  LAB_0b4502: bmov 0xfd3a.0x7,0xfd9e.0x8
0b4506  bclr 0xfd9e.0x8
0b4508  jmpr cc_UC,0x0b4544
0b450a  LAB_0b450a: bmov 0xfd3a.0x7,0xfd9e.0x9
0b450e  bclr 0xfd9e.0x9
0b4510  jmpr cc_UC,0x0b4544
0b4512  LAB_0b4512: bmov 0xfd3a.0x7,0xfd9e.0x8
0b4516  bclr 0xfd9e.0x8
0b4518  jmpr cc_UC,0x0b4544
0b451a  LAB_0b451a: bclr 0xfd3a.0x7
0b451c  jmpr cc_UC,0x0b4544
0b451e  LAB_0b451e: bclr 0xfd3a.0x7
0b4520  movb RL4,0xe2c3
0b4524  cmpb RL4,#0x0
0b4526  jmpr cc_EQ,0x0b4542
0b4528  cmpb RL4,#0x1
0b452a  jmpr cc_EQ,0x0b4536
0b452c  cmpb RL4,#0x2
0b452e  jmpr cc_EQ,0x0b453a
0b4530  cmpb RL4,#0x3
0b4532  jmpr cc_EQ,0x0b453e
0b4534  jmpr cc_UC,0x0b4544
0b4536  LAB_0b4536: bclr 0xfd9e.0x8
0b4538  jmpr cc_UC,0x0b4544
0b453a  LAB_0b453a: bclr 0xfd9e.0x9
0b453c  jmpr cc_UC,0x0b4544
0b453e  LAB_0b453e: bclr 0xfd9e.0x8
0b4540  jmpr cc_UC,0x0b4544
0b4542  LAB_0b4542: bclr 0xfd9e.0x9
0b4544  LAB_0b4544: jnb 0xfd3a.0x7,0x0b4550
0b4548  movb RL4,#0x8
0b454a  orb 0xe172,RL4
0b454e  jmpr cc_UC,0x0b4556
0b4550  LAB_0b4550: movb RL4,#0x7
0b4552  andb 0xe172,RL4
0b4556  LAB_0b4556: movbz r4,0xe172
0b455a  shr r4,#0x1
0b455c  movb 0xe172,RL4
0b4560  jnb 0xff10.0x1,0x0b4568
0b4564  bset 0xfd3a.0x7
0b4566  jmpr cc_UC,0x0b456a
0b4568  LAB_0b4568: bclr 0xfd3a.0x7
0b456a  LAB_0b456a: mov r6,[r0+]
0b456c  mov r7,[r0+]
0b456e  mov r8,[r0+]
0b4570  mov r9,[r0+]
0b4572  rets
*/

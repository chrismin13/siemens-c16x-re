// knk_sensor_diff_check @ 0bfd3c  (270 bytes)

/* check knock integrator vs noise-floor deviation (|D686 - v_knk_integ| >> 6) for sensor fault */

void knk_sensor_diff_check(byte param_1)

{
  short *psVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = lib_absdiff_u16((&v_knk_noise_floor)[v_knk_cyl_slot],
                          *(undefined2 *)(&v_knk_integ + (uint3)v_knk_cyl_slot * 2),
                          (ushort)v_knk_cyl_slot << 1);
  psVar1 = (short *)((ushort)param_1 * 2 + -0x2952);
  *(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000) = uVar4 >> 6;
  if ((v_knk_flags & 0x800) != 0) {
    *(undefined1 *)((uint3)(ushort)param_1 + 0xca76) = 0;
    *(undefined2 *)(&v_knk_diag_diff_sum + (uint3)param_1 * 2) = 0;
    v_knk_flags = v_knk_flags & 0xf7ff;
    if ((DAT_00fda0 & 0x40) != 0) {
      return;
    }
    *(undefined1 *)((uint3)(ushort)param_1 + 0xca77) = 0;
    return;
  }
  uVar4 = (ushort)param_1 * 2 + 0xd6b0;
  *(short *)((uint3)(uVar4 & 0x3fff) + 0x70000) =
       *(short *)((uint3)(uVar4 & 0x3fff) + 0x70000) + *psVar1;
  uVar3 = (ushort)param_1;
  uVar2 = uVar3 + 0xca76;
  *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) =
       *(char *)((uint3)(uVar2 & 0x3fff) + 0x70000) + '\x01';
  if (*(ushort *)((uint3)(uVar4 & 0x3fff) + 0x70000) < c_knk_sum_thr) {
    if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_start_adapt_blank._1_1_) goto LAB_0bfdae;
    v_knk_flags = v_knk_flags | 0x40;
  }
  else if (*(byte *)((uint3)(uVar2 & 0x3fff) + 0x70000) < c_start_adapt_blank._1_1_) {
    v_knk_flags = v_knk_flags & 0xffbf;
  }
  *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0x70000) = 0;
  *(undefined2 *)((uint3)(uVar4 & 0x3fff) + 0x70000) = 0;
LAB_0bfdae:
  if ((c_knk_diff_thr < *(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000)) ||
     ((1 << (ushort)param_1 & v_knk_flags) != 0)) {
    uVar3 = uVar3 + 0xca77;
    if ((*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) < 6) || ((DAT_00fda0 & 0x40) == 0)) {
      *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0x70000) = 0;
      v_knk_flags = v_knk_flags & 0xfffb;
    }
    else {
      *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + -5;
    }
  }
  else {
    uVar3 = uVar3 + 0xca77;
    if (*(byte *)((uint3)(uVar3 & 0x3fff) + 0x70000) < c_start_adapt_blank._1_1_) {
      *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) =
           *(char *)((uint3)(uVar3 & 0x3fff) + 0x70000) + '\x01';
    }
    else if (param_1 == 0) {
      if ((v_knk_flags & 0x40) != 0) {
        v_knk_flags = v_knk_flags | 4;
      }
    }
    else if ((v_knk_flags & 0x80) != 0) {
      v_knk_flags = v_knk_flags | 8;
    }
  }
  if (c_knk_diff_thr < *(ushort *)((uint3)((ushort)psVar1 & 0x3fff) + 0x70000)) {
    v_knk_flags = v_knk_flags | 1 << (ushort)param_1;
  }
  else {
    v_knk_flags = v_knk_flags & ~(1 << (ushort)param_1);
  }
  return;
}


/* ---- disassembly ----
0bfd3c  mov [-r0],r6
0bfd3e  sub r0,#0x2
0bfd40  mov r6,r12
0bfd42  movbz r12,0xca5e
0bfd46  shl r12,#0x1
0bfd48  mov [r0],r12
0bfd4a  mov r13,r12
0bfd4c  mov r12,[r13+#0xd686]
0bfd50  mov r14,r13
0bfd52  mov r13,[r14+#0xf95a]
0bfd56  calls 0x0a4ea8
0bfd5a  shr r4,#0x6
0bfd5c  mov r13,#0xd6ae
0bfd60  movbz r12,RL6
0bfd62  shl r12,#0x1
0bfd64  add r13,r12
0bfd66  mov [r13],r4
0bfd68  jb 0xfdae.0xb,0x0bfe2c
0bfd6c  mov r14,#0xd6b0
0bfd70  add r14,r12
0bfd72  mov r12,[r14]
0bfd74  mov r1,r13
0bfd76  add r12,[r1]
0bfd78  mov [r14],r12
0bfd7a  mov r12,#0xca76
0bfd7e  movbz r15,RL6
0bfd80  add r12,r15
0bfd82  movb RL1,[r12]
0bfd84  addb RL1,#0x1
0bfd86  movb [r12],RL1
0bfd88  mov r1,[r14]
0bfd8a  cmp r1,0x80e
0bfd8e  jmpr cc_C,0x0bfd9c
0bfd90  movb RL1,[r12]
0bfd92  cmpb RL1,0x150
0bfd96  jmpr cc_NC,0x0bfda6
0bfd98  bclr 0xfdae.0x6
0bfd9a  jmpr cc_UC,0x0bfda6
0bfd9c  LAB_0bfd9c: movb RL1,[r12]
0bfd9e  cmpb RL1,0x150
0bfda2  jmpr cc_C,0x0bfdae
0bfda4  bset 0xfdae.0x6
0bfda6  LAB_0bfda6: movb RL1,#0x0
0bfda8  movb [r12],RL1
0bfdaa  mov r12,#0x0
0bfdac  mov [r14],r12
0bfdae  LAB_0bfdae: mov r12,[r13]
0bfdb0  cmp r12,0x57c
0bfdb4  jmpr cc_UGT,0x0bfdc2
0bfdb6  movbz r12,RL6
0bfdb8  mov r14,#0x1
0bfdba  shl r14,r12
0bfdbc  and r14,0xfdae
0bfdc0  jmpr cc_EQ,0x0bfde2
0bfdc2  LAB_0bfdc2: mov r12,#0xca77
0bfdc6  add r12,r15
0bfdc8  movb RL1,[r12]
0bfdca  cmpb RL1,#0x5
0bfdcc  jmpr cc_ULE,0x0bfdda
0bfdce  jnb 0xfda0.0x6,0x0bfdda
0bfdd2  movb RL1,[r12]
0bfdd4  subb RL1,#0x5
0bfdd6  movb [r12],RL1
0bfdd8  jmpr cc_UC,0x0bfe0a
0bfdda  LAB_0bfdda: movb RL1,#0x0
0bfddc  movb [r12],RL1
0bfdde  bclr 0xfdae.0x2
0bfde0  jmpr cc_UC,0x0bfe0a
0bfde2  LAB_0bfde2: mov r12,#0xca77
0bfde6  add r12,r15
0bfde8  movb RL1,[r12]
0bfdea  cmpb RL1,0x150
0bfdee  jmpr cc_C,0x0bfe04
0bfdf0  cmpb RL6,#0x0
0bfdf2  jmpr cc_EQ,0x0bfdfc
0bfdf4  jnb 0xfdae.0x7,0x0bfe0a
0bfdf8  bset 0xfdae.0x3
0bfdfa  jmpr cc_UC,0x0bfe0a
0bfdfc  LAB_0bfdfc: jnb 0xfdae.0x6,0x0bfe0a
0bfe00  bset 0xfdae.0x2
0bfe02  jmpr cc_UC,0x0bfe0a
0bfe04  LAB_0bfe04: movb RL1,[r12]
0bfe06  addb RL1,#0x1
0bfe08  movb [r12],RL1
0bfe0a  LAB_0bfe0a: mov r12,[r13]
0bfe0c  cmp r12,0x57c
0bfe10  jmpr cc_ULE,0x0bfe1e
0bfe12  movbz r6,RL6
0bfe14  mov r12,#0x1
0bfe16  shl r12,r6
0bfe18  or 0xfdae,r12
0bfe1c  jmpr cc_UC,0x0bfe44
0bfe1e  LAB_0bfe1e: movbz r6,RL6
0bfe20  mov r12,#0x1
0bfe22  shl r12,r6
0bfe24  cpl r12
0bfe26  and 0xfdae,r12
0bfe2a  jmpr cc_UC,0x0bfe44
0bfe2c  LAB_0bfe2c: movb RL1,#0x0
0bfe2e  movbz r13,RL6
0bfe30  movb [r13+#0xca76],RL1
0bfe34  mov r6,#0x0
0bfe36  mov [r12+#0xd6b0],r6
0bfe3a  bclr 0xfdae.0xb
0bfe3c  jb 0xfda0.0x6,0x0bfe44
0bfe40  movb [r13+#0xca77],RL1
0bfe44  LAB_0bfe44: add r0,#0x2
0bfe46  mov r6,[r0+]
0bfe48  rets
*/

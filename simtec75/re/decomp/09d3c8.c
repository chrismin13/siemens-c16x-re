// crk_ang_cam_sync @ 09d3c8  (658 bytes)

/* Starts injection and ignition from the intake cam signal alone, without any crank signal. Chosen
   when 0xFD8E.2 is set (cam_isr_cc13 09c612 does that when the crank gives no usable teeth). The
   last cam level (0xFD8C.8, turned round by 0xFD8E.7) says which half of the cycle it is: tooth 1
   with 0xCD43 = 3, or tooth 61 with 0xCD43 = 1. Then it arms injectors and coils and reports
   synchronised (0xFD8C.5, 09d402) */

undefined2 crk_ang_cam_sync(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  byte bVar4;
  char cVar5;
  undefined2 uVar6;
  
  uVar1 = v_sched_evt_enable;
  T0._0_1_ = (char)T7;
  if ((v_crk_flags & 0x100) >> 8 == (v_crk_flags2 & 0x80) >> 7) {
    v_seg_cyl_isr = 1;
    CC24 = DAT_073584;
    CC4 = 0x5c;
    bVar4 = -('=' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (0x1e < bVar4) {
      __atomic(1);
      CC4IC = CC4IC & 0xff7f | 0x80;
    }
    bVar4 = -('=' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (0x3c < bVar4) {
      __atomic(1);
      CC6IC = CC6IC & 0xff7f | 0x80;
    }
    CC7 = 0x40;
    bVar4 = -('=' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (2 < bVar4) {
      __atomic(1);
      CC7IC = CC7IC & 0xff7f | 0x80;
    }
    cVar5 = -('=' - (char)T0);
    if (cVar5 < '\0') {
      cVar5 = cVar5 + 'x';
    }
    if (cVar5 != '\0') {
      __atomic(1);
      CC5IC = CC5IC & 0xff7f | 0x80;
    }
    CC23 = 0x5b;
    uVar2 = S0RIC & 0xffa7 | 0x7f;
    uVar3 = P8 | 0x80;
    if (0x5a < T7) {
      uVar2 = S0RIC & 0xff27 | 0xff;
      uVar3 = P8 & 0xff7f;
    }
    P8 = uVar3;
    S0RIC = uVar2;
    v_knk_cyl = DAT_00b553;
    CC12 = (undefined1 *)(ushort)*(byte *)(DAT_00b553 + 0xcde3);
    if ((undefined1 *)((short)&DAT_070077 + 1) < CC12) {
      CC12 = CC12 + -0x78;
    }
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xfbff | v_sched_evt_overrun & 0x400 | v_sched_evt_pend & 0x400;
    v_sched_evt_pend = v_sched_evt_pend & 0xfbff | (v_sched_evt_enable | 0x4400) & 0x400;
    uVar6 = DAT_073586;
  }
  else {
    v_seg_cyl_isr = 3;
    CC24 = DAT_073558;
    CC4 = 4;
    bVar4 = -('\x01' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (2 < bVar4) {
      __atomic(1);
      CC4IC = CC4IC & 0xff7f | 0x80;
    }
    cVar5 = -('\x01' - (char)T0);
    if (cVar5 < '\0') {
      cVar5 = cVar5 + 'x';
    }
    if (cVar5 != '\0') {
      __atomic(1);
      CC6IC = CC6IC & 0xff7f | 0x80;
    }
    CC7 = 0x20;
    bVar4 = -('\x01' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (0x1e < bVar4) {
      __atomic(1);
      CC7IC = CC7IC & 0xff7f | 0x80;
    }
    bVar4 = -('\x01' - (char)T0);
    if ((char)bVar4 < '\0') {
      bVar4 = bVar4 + 0x78;
    }
    if (0x3c < bVar4) {
      __atomic(1);
      CC5IC = CC5IC & 0xff7f | 0x80;
    }
    CC23 = 0x1f;
    uVar2 = S0RIC & 0xffa7 | 0x7f;
    uVar3 = P8 | 0x80;
    if (0x1e < T7) {
      uVar2 = S0RIC & 0xff27 | 0xff;
      uVar3 = P8 & 0xff7f;
    }
    P8 = uVar3;
    S0RIC = uVar2;
    v_knk_cyl = DAT_00b555;
    CC12 = (undefined1 *)(ushort)*(byte *)(DAT_00b555 + 0xcde3);
    if ((undefined1 *)((short)&DAT_070077 + 1) < CC12) {
      CC12 = CC12 + -0x78;
    }
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xfbff | v_sched_evt_overrun & 0x400 | v_sched_evt_pend & 0x400;
    v_sched_evt_pend = v_sched_evt_pend & 0xfbff | (v_sched_evt_enable | 0x4400) & 0x400;
    uVar6 = DAT_07355a;
  }
  DP8 = DP8 | 0x80;
  CCM1 = 0x66ff;
  T01CON = T01CON | 0x40;
  CCM5 = CCM5 & 0x8fff | 0x5000;
  T78CON = T78CON & 0xffbf | 0x40;
  v_sched_evt_enable = v_sched_evt_enable | 0x4400;
  v_crk_flags = v_crk_flags | 0x20;
  CC6 = 2;
  CC5 = 0x3e;
  T0 = T7;
  DAT_00f756 = 0;
  v_tooth_stamp_prev = 0;
  DAT_00cd2d = 0;
  DAT_00cd2c = 0;
  DAT_00cd2b = 0;
  v_ign_state = 0;
  if ((v_crk_flags2 & 4) != 0) {
    v_sched_evt_enable = uVar1 | 0x4600;
    v_sched_evt_overrun =
         v_sched_evt_overrun & 0xfdff | v_sched_evt_overrun & 0x200 | v_sched_evt_pend & 0x200;
    v_sched_evt_pend = v_sched_evt_pend & 0xfdff | 0x200;
  }
  CC15IC = CC15IC | 0x80;
  if (CC24 <= T7) {
    S0EIC = S0EIC | 0x80;
  }
  return uVar6;
}


/* ---- disassembly ----
09d3c8  bclr 0xff20.0x6
09d3ca  bmov r0.0x0,0xfd8c.0x8
09d3ce  bxor r0.0x0,0xfd8e.0x7
09d3d2  jnb r0.0x0,0x09d3da
09d3d6  jmpa cc_UC,0x09d516
09d3da  LAB_09d3da: movb RL0,#0x1
09d3dc  movb 0xcd43,RL0
09d3e0  mov 0xf756,0xff1c
09d3e4  mov 0xf754,0xff1c
09d3e8  mov r6,#0xb584
09d3ec  mov r0,[r6+]
09d3ee  mov 0xfe70,r0
09d3f2  mov r4,[r6+]
09d3f4  extr #0x1
09d3f6  mov 0xfe50,#0x3d
09d3fa  mov 0xfe50,0xf050
09d3fe  bset 0xff50.0x6
09d400  bset 0xff20.0x6
09d402  bset 0xfd8c.0x5
09d404  bset 0xfdf6.0xe
09d406  movb RL0,#0x0
09d408  movb 0xcd2a,RL0
09d40c  movb RL0,#0x5c
09d410  movbz 0xfe88,RL0
09d414  bfldl 0xff54,#0x6,#0xf
09d418  movb RL0,#0x3d
09d41c  subb RL0,0xfe50
09d420  negb RL0
09d422  cmpb RL0,#0x0
09d424  jmpr cc_SGE,0x09d42a
09d426  addb RL0,#0x78
09d42a  LAB_09d42a: cmpb RL0,#0x1f
09d42e  jmpr cc_C,0x09d436
09d430  atomic #0x1
09d432  bfldl 0xff80,#0x80,#0x80
09d436  LAB_09d436: movb RL0,#0x0
09d438  movb 0xcd2b,RL0
09d43c  movb RL0,#0x2
09d43e  movbz 0xfe8c,RL0
09d442  bfldh 0xff54,#0xf,#0x6
09d446  movb RL0,#0x3d
09d44a  subb RL0,0xfe50
09d44e  negb RL0
09d450  cmpb RL0,#0x0
09d452  jmpr cc_SGE,0x09d458
09d454  addb RL0,#0x78
09d458  LAB_09d458: cmpb RL0,#0x3d
09d45c  jmpr cc_C,0x09d464
09d45e  atomic #0x1
09d460  bfldl 0xff84,#0x80,#0x80
09d464  LAB_09d464: movb RL0,#0x0
09d466  movb 0xcd2c,RL0
09d46a  movb RL0,#0x40
09d46e  movbz 0xfe8e,RL0
09d472  bfldh 0xff54,#0xf0,#0x60
09d476  movb RL0,#0x3d
09d47a  subb RL0,0xfe50
09d47e  negb RL0
09d480  cmpb RL0,#0x0
09d482  jmpr cc_SGE,0x09d488
09d484  addb RL0,#0x78
09d488  LAB_09d488: cmpb RL0,#0x3
09d48a  jmpr cc_C,0x09d492
09d48c  atomic #0x1
09d48e  bfldl 0xff86,#0x80,#0x80
09d492  LAB_09d492: movb RL0,#0x0
09d494  movb 0xcd2d,RL0
09d498  movb RL0,#0x3e
09d49c  movbz 0xfe8a,RL0
09d4a0  bfldl 0xff54,#0x60,#0xf0
09d4a4  movb RL0,#0x3d
09d4a8  subb RL0,0xfe50
09d4ac  negb RL0
09d4ae  cmpb RL0,#0x0
09d4b0  jmpr cc_SGE,0x09d4b6
09d4b2  addb RL0,#0x78
09d4b6  LAB_09d4b6: cmpb RL0,#0x1
09d4b8  jmpr cc_C,0x09d4c0
09d4ba  atomic #0x1
09d4bc  bfldl 0xff82,#0x80,#0x80
09d4c0  LAB_09d4c0: bset 0xffd6.0x7
09d4c2  bset 0xffd4.0x7
09d4c4  mov r0,0xf050
09d4c8  add r0,0xff1e
09d4cc  mov 0xfe6e,r0
09d4d0  bfldh 0xff24,#0x70,#0x50
09d4d4  extr #0x1
09d4d6  bfldl 0xff6e,#0x58,#0x7f
09d4da  mov 0xfe6e,#0x5b
09d4de  cmp 0xfe6e,0xf050
09d4e2  jmpr cc_UGT,0x09d4ec
09d4e4  extr #0x1
09d4e6  bfldl 0xff6e,#0x80,#0x80
09d4ea  bclr 0xffd4.0x7
09d4ec  LAB_09d4ec: mov r0,#0x1
09d4ee  movb RL0,[r0+#0xb552]
09d4f2  movb 0xcdfb,RL0
09d4f6  movb RL0,[r0+#0xcde3]
09d4fa  cmp r0,#0x78
09d4fe  jmpr cc_ULE,0x09d504
09d500  sub r0,#0x78
09d504  LAB_09d504: mov 0xfe98,r0
09d508  bset 0xfdf6.0xa
09d50a  bor 0xfdf8.0xa,0xfdf4.0xa
09d50e  bmov 0xfdf4.0xa,0xfdf6.0xa
09d512  jmpa cc_UC,0x09d644
09d516  LAB_09d516: movb RL0,#0x3
09d518  movb 0xcd43,RL0
09d51c  mov 0xf756,0xff1c
09d520  mov 0xf754,0xff1c
09d524  mov r6,#0xb558
09d528  mov r0,[r6+]
09d52a  mov 0xfe70,r0
09d52e  mov r4,[r6+]
09d530  extr #0x1
09d532  mov 0xfe50,#0x1
09d536  mov 0xfe50,0xf050
09d53a  bset 0xff50.0x6
09d53c  bset 0xff20.0x6
09d53e  bset 0xfd8c.0x5
09d540  bset 0xfdf6.0xe
09d542  movb RL0,#0x0
09d544  movb 0xcd2a,RL0
09d548  movb RL0,#0x4
09d54a  movbz 0xfe88,RL0
09d54e  bfldl 0xff54,#0x6,#0xf
09d552  movb RL0,#0x1
09d554  subb RL0,0xfe50
09d558  negb RL0
09d55a  cmpb RL0,#0x0
09d55c  jmpr cc_SGE,0x09d562
09d55e  addb RL0,#0x78
09d562  LAB_09d562: cmpb RL0,#0x3
09d564  jmpr cc_C,0x09d56c
09d566  atomic #0x1
09d568  bfldl 0xff80,#0x80,#0x80
09d56c  LAB_09d56c: movb RL0,#0x0
09d56e  movb 0xcd2b,RL0
09d572  movb RL0,#0x2
09d574  movbz 0xfe8c,RL0
09d578  bfldh 0xff54,#0xf,#0x6
09d57c  movb RL0,#0x1
09d57e  subb RL0,0xfe50
09d582  negb RL0
09d584  cmpb RL0,#0x0
09d586  jmpr cc_SGE,0x09d58c
09d588  addb RL0,#0x78
09d58c  LAB_09d58c: cmpb RL0,#0x1
09d58e  jmpr cc_C,0x09d596
09d590  atomic #0x1
09d592  bfldl 0xff84,#0x80,#0x80
09d596  LAB_09d596: movb RL0,#0x0
09d598  movb 0xcd2c,RL0
09d59c  movb RL0,#0x20
09d5a0  movbz 0xfe8e,RL0
09d5a4  bfldh 0xff54,#0xf0,#0x60
09d5a8  movb RL0,#0x1
09d5aa  subb RL0,0xfe50
09d5ae  negb RL0
09d5b0  cmpb RL0,#0x0
09d5b2  jmpr cc_SGE,0x09d5b8
09d5b4  addb RL0,#0x78
09d5b8  LAB_09d5b8: cmpb RL0,#0x1f
09d5bc  jmpr cc_C,0x09d5c4
09d5be  atomic #0x1
09d5c0  bfldl 0xff86,#0x80,#0x80
09d5c4  LAB_09d5c4: movb RL0,#0x0
09d5c6  movb 0xcd2d,RL0
09d5ca  movb RL0,#0x3e
09d5ce  movbz 0xfe8a,RL0
09d5d2  bfldl 0xff54,#0x60,#0xf0
09d5d6  movb RL0,#0x1
09d5d8  subb RL0,0xfe50
09d5dc  negb RL0
09d5de  cmpb RL0,#0x0
09d5e0  jmpr cc_SGE,0x09d5e6
09d5e2  addb RL0,#0x78
09d5e6  LAB_09d5e6: cmpb RL0,#0x3d
09d5ea  jmpr cc_C,0x09d5f2
09d5ec  atomic #0x1
09d5ee  bfldl 0xff82,#0x80,#0x80
09d5f2  LAB_09d5f2: bset 0xffd6.0x7
09d5f4  bset 0xffd4.0x7
09d5f6  mov r0,0xf050
09d5fa  add r0,0xff1e
09d5fe  mov 0xfe6e,r0
09d602  bfldh 0xff24,#0x70,#0x50
09d606  extr #0x1
09d608  bfldl 0xff6e,#0x58,#0x7f
09d60c  mov 0xfe6e,#0x1f
09d610  cmp 0xfe6e,0xf050
09d614  jmpr cc_UGT,0x09d61e
09d616  extr #0x1
09d618  bfldl 0xff6e,#0x80,#0x80
09d61c  bclr 0xffd4.0x7
09d61e  LAB_09d61e: mov r0,#0x3
09d620  movb RL0,[r0+#0xb552]
09d624  movb 0xcdfb,RL0
09d628  movb RL0,[r0+#0xcde3]
09d62c  cmp r0,#0x78
09d630  jmpr cc_ULE,0x09d636
09d632  sub r0,#0x78
09d636  LAB_09d636: mov 0xfe98,r0
09d63a  bset 0xfdf6.0xa
09d63c  bor 0xfdf8.0xa,0xfdf4.0xa
09d640  bmov 0xfdf4.0xa,0xfdf6.0xa
09d644  LAB_09d644: jnb 0xfd8e.0x2,0x09d652
09d648  bset 0xfdf6.0x9
09d64a  bor 0xfdf8.0x9,0xfdf4.0x9
09d64e  bmov 0xfdf4.0x9,0xfdf6.0x9
09d652  LAB_09d652: extr #0x1
09d654  bset 0xff96.0x7
09d656  jmpa cc_UC,0x09dafa
*/

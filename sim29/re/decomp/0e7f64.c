// sys_l2_romtest_init @ 0e7f64  (284 bytes)

/* Init Level-2 ROM checksum test: loads 3 prog regions (0x90290: 093F66..093FF4, 094000..097388,
   09738A..09911C) & 2 cal regions (0x902A8: 0F3F00..0F3F62, 0FF542..0FF7DE), seeds 0xA5A5A5A5,
   computes per-step chunk size (/45) */

ushort sys_l2_romtest_init(void)

{
  short sVar1;
  ushort uVar2;
  
  uVar2 = DAT_00fd98;
  DAT_00fd98 = uVar2 | 0x8000;
  if (DAT_090292 + 1U == (ushort)(prog_l2_romtest_regions != -1) && prog_l2_romtest_regions == -1) {
    DAT_00e3c0 = 3;
  }
  else {
    DAT_00d4c2 = prog_l2_romtest_regions;
    DAT_00d4c4 = DAT_090292;
    v_l2_prog_sum = prog_mon_rom_seed;
    DAT_00d4c0 = PTR_DAT_090286._0_2_;
    DAT_00e3c0 = 0;
    DAT_00d4c6 = 0;
    uVar2 = 0;
    do {
      sVar1 = DAT_00d4c6;
      DAT_00d4c6 = sVar1 + (*(short *)((uint3)(uVar2 << 3) + 0x90294) -
                           *(short *)((uint3)(uVar2 << 3) + 0x90290));
      uVar2 = uVar2 + 1;
    } while (uVar2 < 3);
    uVar2 = DAT_00d4c6;
    DAT_00d4c6 = uVar2 / 0x2d;
    if ((uVar2 / 0x2d & 1) == 0) {
      sVar1 = DAT_00d4c6;
      DAT_00d4c6 = sVar1 + 2;
    }
    else {
      sVar1 = DAT_00d4c6;
      DAT_00d4c6 = sVar1 + 1;
    }
  }
  uVar2 = (DAT_0902aa + 1) - (ushort)(prog_mon_cal_regions != -1);
  if (uVar2 != 0 || prog_mon_cal_regions != -1) {
    DAT_00d4d0 = prog_mon_cal_regions;
    DAT_00d4d2 = DAT_0902aa;
    v_l2_cal_sum = prog_mon_cal_seed;
    DAT_00d4ce = PTR_DAT_09028c._0_2_;
    DAT_00e3c2 = 0;
    DAT_00d4d4 = 0;
    uVar2 = 0;
    do {
      sVar1 = DAT_00d4d4;
      DAT_00d4d4 = sVar1 + (*(short *)((uint3)(uVar2 << 3) + 0x902ac) -
                           *(short *)((uint3)(uVar2 << 3) + 0x902a8));
      uVar2 = uVar2 + 1;
    } while (uVar2 < 2);
    uVar2 = DAT_00d4d4;
    DAT_00d4d4 = uVar2 / 0x2d;
    uVar2 = uVar2 / 0x2d & 1;
    if (uVar2 != 0) {
      sVar1 = DAT_00d4d4;
      DAT_00d4d4 = sVar1 + 1;
      return uVar2;
    }
    sVar1 = DAT_00d4d4;
    DAT_00d4d4 = sVar1 + 2;
    return uVar2;
  }
  DAT_00e3c2 = 2;
  return uVar2;
}


/* ---- disassembly ----
0e7f64  bset 0xfd98.0xf
0e7f66  mov r4,0x4290
0e7f6a  mov r5,0x4292
0e7f6e  sub r4,#0xffff
0e7f72  subc r5,#0xffff
0e7f76  jmpr cc_EQ,0x0e7fec
0e7f78  mov r4,0x4290
0e7f7c  mov r5,0x4292
0e7f80  mov 0xd4c2,r4
0e7f84  mov 0xd4c4,r5
0e7f88  mov r4,0x4284
0e7f8c  mov r5,0x4286
0e7f90  mov 0xd4be,r4
0e7f94  mov 0xd4c0,r5
0e7f98  movb 0xe3c0,0xff1c
0e7f9c  mov 0xd4c6,0xff1c
0e7fa0  mov r12,#0x0
0e7fa2  LAB_0e7fa2: mov r13,r12
0e7fa4  shl r13,#0x3
0e7fa6  mov r4,[r13+#0x4294]
0e7faa  mov r5,[r13+#0x4296]
0e7fae  mov r10,[r13+#0x4290]
0e7fb2  mov r11,[r13+#0x4292]
0e7fb6  sub r4,r10
0e7fb8  add 0xd4c6,r4
0e7fbc  add r12,#0x1
0e7fbe  cmp r12,#0x3
0e7fc0  jmpr cc_C,0x0e7fa2
0e7fc2  mov r4,#0x2d
0e7fc6  mov r5,0xd4c6
0e7fca  mov 0xfe0e,r5
0e7fce  divu r4
0e7fd0  mov r5,0xfe0e
0e7fd4  mov 0xd4c6,r5
0e7fd8  and r5,#0x1
0e7fda  cmp r5,#0x0
0e7fdc  jmpr cc_EQ,0x0e7fe4
0e7fde  sub 0xd4c6,0xff1e
0e7fe2  jmpr cc_UC,0x0e7ff2
0e7fe4  LAB_0e7fe4: mov r4,#0x2
0e7fe6  add 0xd4c6,r4
0e7fea  jmpr cc_UC,0x0e7ff2
0e7fec  LAB_0e7fec: movb RL4,#0x3
0e7fee  movb 0xe3c0,RL4
0e7ff2  LAB_0e7ff2: mov r4,0x42a8
0e7ff6  mov r5,0x42aa
0e7ffa  sub r4,#0xffff
0e7ffe  subc r5,#0xffff
0e8002  jmpr cc_EQ,0x0e8078
0e8004  mov r4,0x42a8
0e8008  mov r5,0x42aa
0e800c  mov 0xd4d0,r4
0e8010  mov 0xd4d2,r5
0e8014  mov r4,0x428a
0e8018  mov r5,0x428c
0e801c  mov 0xd4cc,r4
0e8020  mov 0xd4ce,r5
0e8024  movb 0xe3c2,0xff1c
0e8028  mov 0xd4d4,0xff1c
0e802c  mov r12,#0x0
0e802e  LAB_0e802e: mov r13,r12
0e8030  shl r13,#0x3
0e8032  mov r4,[r13+#0x42ac]
0e8036  mov r5,[r13+#0x42ae]
0e803a  mov r10,[r13+#0x42a8]
0e803e  mov r11,[r13+#0x42aa]
0e8042  sub r4,r10
0e8044  add 0xd4d4,r4
0e8048  add r12,#0x1
0e804a  cmp r12,#0x2
0e804c  jmpr cc_C,0x0e802e
0e804e  mov r4,#0x2d
0e8052  mov r5,0xd4d4
0e8056  mov 0xfe0e,r5
0e805a  divu r4
0e805c  mov r5,0xfe0e
0e8060  mov 0xd4d4,r5
0e8064  and r5,#0x1
0e8066  cmp r5,#0x0
0e8068  jmpr cc_EQ,0x0e8070
0e806a  sub 0xd4d4,0xff1e
0e806e  rets
0e8070  LAB_0e8070: mov r4,#0x2
0e8072  add 0xd4d4,r4
0e8076  rets
0e8078  LAB_0e8078: movb RL4,#0x2
0e807a  movb 0xe3c2,RL4
0e807e  rets
*/

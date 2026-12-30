// obd_slot_filter_match @ 0ae684  (1308 bytes)

/* Evaluates whether stored DTC slot (0xC3EA+slot*10) matches KWP/OBD query filter mask
   (active/pending/stored/MIL/emission bits, plus misfire cyl masks 0xC64A..54) -> PSW.C */

void obd_slot_filter_match(short param_1,ushort param_2)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  byte bVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  undefined2 uVar9;
  byte bVar10;
  ushort uVar11;
  
  uVar11 = 0;
  sVar2 = *(short *)((uint3)(param_1 + 2U & 0x3fff) + 0xf0000);
  uVar1 = *(ushort *)((uint3)(param_1 + 4U & 0x3fff) + 0xf0000);
  uVar4 = sVar2 * 10;
  uVar3 = *(ushort *)((uint3)uVar4 + 0x9231e) & 0xf;
  if (uVar3 == 3) {
    bVar10 = 0;
    if (sVar2 == 0x79) {
      DAT_00cb00 = 0xffff;
    }
    else if (sVar2 == 0x7a) {
      DAT_00cb02 = 0xffff;
    }
    else if (sVar2 == 0x7b) {
      DAT_00cb04 = 0xffff;
    }
    else {
      bVar10 = 0xff;
    }
  }
  else {
    bVar10 = 0xff;
  }
  bVar5 = (byte)(uVar1 >> 8);
  if ((param_2 & 1) != 0) {
    uVar11 = 1;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar7 = v_obd_misf_cyl_pend;
        uVar6 = v_obd_misf_cyl_conf;
        uVar8 = DAT_00cb00;
        DAT_00cb00 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7a) {
        uVar7 = DAT_00c652;
        uVar6 = DAT_00c64c;
        uVar8 = DAT_00cb02;
        DAT_00cb02 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7b) {
        uVar7 = DAT_00c654;
        uVar6 = DAT_00c64e;
        uVar8 = DAT_00cb04;
        DAT_00cb04 = uVar8 & (uVar7 | uVar6);
      }
    }
    else {
      bVar10 = bVar10 & ((byte)(uVar1 >> 1) & 0xf | bVar5 >> 4);
    }
  }
  if ((param_2 & 2) != 0) {
    uVar11 = uVar11 | 2;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_conf;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c64c;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c64e;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & bVar5 >> 4;
    }
  }
  if ((param_2 & 4) != 0) {
    uVar11 = uVar11 | 4;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_pend;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c652;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c654;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & (byte)(uVar1 >> 1) & 0xf;
    }
  }
  if (((param_2 & 8) != 0) &&
     ((*(ushort *)((uint3)(*(ushort *)((uint3)uVar4 + 0x9231c) & 0x3fff) + 0xf0000) & 0x100) != 0))
  {
    uVar11 = uVar11 | 8;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_pend;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c652;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c654;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & (byte)(uVar1 >> 1) & 0xf;
    }
  }
  if (((param_2 & 0x10) != 0) && ((uVar1 & 0x20) != 0)) {
    uVar11 = uVar11 | 0x10;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_pend;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c652;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c654;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & (byte)(uVar1 >> 1) & 0xf;
    }
  }
  if (((param_2 & 0x20) != 0) && ((uVar1 & 0x400) != 0)) {
    uVar11 = uVar11 | 0x20;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_conf;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c64c;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c64e;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & bVar5 >> 4;
    }
  }
  if (((param_2 & 0x40) != 0) && ((uVar1 & 0x200) != 0)) {
    uVar11 = uVar11 | 0x40;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_conf;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c64c;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c64e;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & bVar5 >> 4;
    }
  }
  if (((param_2 & 0x80) != 0) && ((uVar1 & 0x100) != 0)) {
    uVar11 = uVar11 | 0x80;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_conf;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c64c;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c64e;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & bVar5 >> 4;
    }
  }
  if (((param_2 & 0x100) != 0) && ((uVar1 & 0x40) != 0)) {
    uVar11 = uVar11 | 0x100;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar7 = v_obd_misf_cyl_pend;
        uVar6 = v_obd_misf_cyl_conf;
        uVar8 = DAT_00cb00;
        DAT_00cb00 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7a) {
        uVar7 = DAT_00c652;
        uVar6 = DAT_00c64c;
        uVar8 = DAT_00cb02;
        DAT_00cb02 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7b) {
        uVar7 = DAT_00c654;
        uVar6 = DAT_00c64e;
        uVar8 = DAT_00cb04;
        DAT_00cb04 = uVar8 & (uVar7 | uVar6);
      }
    }
    else {
      bVar10 = bVar10 & ((byte)(uVar1 >> 1) & 0xf | bVar5 >> 4);
    }
  }
  if (((param_2 & 0x200) != 0) && ((uVar1 & 0x40) == 0)) {
    uVar11 = uVar11 | 0x200;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar7 = v_obd_misf_cyl_pend;
        uVar6 = v_obd_misf_cyl_conf;
        uVar8 = DAT_00cb00;
        DAT_00cb00 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7a) {
        uVar7 = DAT_00c652;
        uVar6 = DAT_00c64c;
        uVar8 = DAT_00cb02;
        DAT_00cb02 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7b) {
        uVar7 = DAT_00c654;
        uVar6 = DAT_00c64e;
        uVar8 = DAT_00cb04;
        DAT_00cb04 = uVar8 & (uVar7 | uVar6);
      }
    }
    else {
      bVar10 = bVar10 & ((byte)(uVar1 >> 1) & 0xf | bVar5 >> 4);
    }
  }
  if (((param_2 & 0x400) != 0) &&
     ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)uVar4 + 0x9231a) + 0x10U & 0x3fff) +
                                  0xf0000) & 0xf) + 0xf0cbe) & 0x10) != 0)) {
    uVar11 = uVar11 | 0x400;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar7 = v_obd_misf_cyl_pend;
        uVar6 = v_obd_misf_cyl_conf;
        uVar8 = DAT_00cb00;
        DAT_00cb00 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7a) {
        uVar7 = DAT_00c652;
        uVar6 = DAT_00c64c;
        uVar8 = DAT_00cb02;
        DAT_00cb02 = uVar8 & (uVar7 | uVar6);
      }
      else if (sVar2 == 0x7b) {
        uVar7 = DAT_00c654;
        uVar6 = DAT_00c64e;
        uVar8 = DAT_00cb04;
        DAT_00cb04 = uVar8 & (uVar7 | uVar6);
      }
    }
    else {
      bVar10 = bVar10 & ((byte)(uVar1 >> 1) & 0xf | bVar5 >> 4);
    }
  }
  if (((param_2 & 0x800) != 0) &&
     ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)uVar4 + 0x9231a) + 0x10U & 0x3fff) +
                                  0xf0000) & 0xf) + 0xf0cbe) & 0x10) != 0)) {
    uVar11 = uVar11 | 0x800;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar6 = v_obd_misf_cyl_conf;
        uVar7 = DAT_00cb00;
        DAT_00cb00 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7a) {
        uVar6 = DAT_00c64c;
        uVar7 = DAT_00cb02;
        DAT_00cb02 = uVar7 & uVar6;
      }
      else if (sVar2 == 0x7b) {
        uVar6 = DAT_00c64e;
        uVar7 = DAT_00cb04;
        DAT_00cb04 = uVar7 & uVar6;
      }
    }
    else {
      bVar10 = bVar10 & bVar5 >> 4;
    }
  }
  if (((param_2 & 0x1000) != 0) &&
     ((*(byte *)((uint3)(*(byte *)((uint3)(*(short *)((uint3)uVar4 + 0x9231a) + 0x10U & 0x3fff) +
                                  0xf0000) & 0xf) + 0xf0cbe) & 0x10) != 0)) {
    uVar11 = uVar11 | 0x1000;
    if (uVar3 == 3) {
      if (sVar2 == 0x79) {
        uVar1 = v_obd_misf_cyl_pend;
        uVar3 = DAT_00cb00;
        DAT_00cb00 = uVar3 & uVar1;
      }
      else if (sVar2 == 0x7a) {
        uVar1 = DAT_00c652;
        uVar3 = DAT_00cb02;
        DAT_00cb02 = uVar3 & uVar1;
      }
      else if (sVar2 == 0x7b) {
        uVar1 = DAT_00c654;
        uVar3 = DAT_00cb04;
        DAT_00cb04 = uVar3 & uVar1;
      }
    }
    else {
      bVar10 = bVar10 & (byte)(uVar1 >> 1) & 0xf;
    }
  }
  if (uVar11 == param_2) {
    DAT_00cafe = (ushort)bVar10;
  }
  uVar9 = PSW;
  uVar1 = PSW;
  PSW = uVar1 & 0xffbf | (ushort)(uVar11 == param_2) << 6;
  return;
}


/* ---- disassembly ----
0ae684  mov [-r0],r9
0ae686  mov [-r0],r8
0ae688  mov [-r0],r6
0ae68a  sub r0,#0x2
0ae68c  bclr r9.0x0
0ae68e  mov r15,#0x0
0ae690  mov r14,[r12+#0x2]
0ae694  mov r4,r12
0ae696  add r4,#0x4
0ae698  mov [r0],[r4]
0ae69a  mov r1,r14
0ae69c  shl r1,#0x2
0ae69e  add r1,r14
0ae6a0  shl r1,#0x1
0ae6a2  mov r8,[r1+#0x631e]
0ae6a6  and r8,#0xf
0ae6aa  cmp r8,#0x3
0ae6ac  jmpr cc_NE,0x0ae6da
0ae6ae  movb RL6,#0x0
0ae6b0  cmp r14,#0x79
0ae6b4  jmpr cc_NE,0x0ae6bc
0ae6b6  mov 0xcb00,0xff1e
0ae6ba  jmpr cc_UC,0x0ae6de
0ae6bc  LAB_0ae6bc: cmp r14,#0x7a
0ae6c0  jmpr cc_NE,0x0ae6c8
0ae6c2  mov 0xcb02,0xff1e
0ae6c6  jmpr cc_UC,0x0ae6de
0ae6c8  LAB_0ae6c8: cmp r14,#0x7b
0ae6cc  jmpr cc_NE,0x0ae6d4
0ae6ce  mov 0xcb04,0xff1e
0ae6d2  jmpr cc_UC,0x0ae6de
0ae6d4  LAB_0ae6d4: movb RL6,#0xff
0ae6d8  jmpr cc_UC,0x0ae6de
0ae6da  LAB_0ae6da: movb RL6,#0xff
0ae6de  LAB_0ae6de: mov r4,#0x1
0ae6e0  and r4,r13
0ae6e2  cmp r4,#0x0
0ae6e4  jmpr cc_EQ,0x0ae73c
0ae6e6  mov r15,#0x1
0ae6e8  cmp r8,#0x3
0ae6ea  jmpr cc_NE,0x0ae71a
0ae6ec  cmp r14,#0x79
0ae6f0  jmpr cc_EQ,0x0ae730
0ae6f2  cmp r14,#0x7a
0ae6f6  jmpr cc_NE,0x0ae706
0ae6f8  mov r4,0xc652
0ae6fc  or r4,0xc64c
0ae700  and 0xcb02,r4
0ae704  jmpr cc_UC,0x0ae73c
0ae706  LAB_0ae706: cmp r14,#0x7b
0ae70a  jmpr cc_NE,0x0ae73c
0ae70c  mov r4,0xc654
0ae710  or r4,0xc64e
0ae714  and 0xcb04,r4
0ae718  jmpr cc_UC,0x0ae73c
0ae71a  LAB_0ae71a: mov r4,[r0]
0ae71c  shr r4,#0x1
0ae71e  and r4,#0xf
0ae722  mov r5,[r0]
0ae724  shr r5,#0xc
0ae726  and r5,#0xf
0ae72a  or r4,r5
0ae72c  andb RL6,RL4
0ae72e  jmpr cc_UC,0x0ae73c
0ae730  LAB_0ae730: mov r4,0xc650
0ae734  or r4,0xc64a
0ae738  and 0xcb00,r4
0ae73c  LAB_0ae73c: mov r4,#0x2
0ae73e  and r4,r13
0ae740  cmp r4,#0x0
0ae742  jmpr cc_EQ,0x0ae784
0ae744  or r15,#0x2
0ae746  cmp r8,#0x3
0ae748  jmpr cc_NE,0x0ae770
0ae74a  cmp r14,#0x79
0ae74e  jmpr cc_EQ,0x0ae77c
0ae750  cmp r14,#0x7a
0ae754  jmpr cc_NE,0x0ae760
0ae756  mov r4,0xc64c
0ae75a  and 0xcb02,r4
0ae75e  jmpr cc_UC,0x0ae784
0ae760  LAB_0ae760: cmp r14,#0x7b
0ae764  jmpr cc_NE,0x0ae784
0ae766  mov r4,0xc64e
0ae76a  and 0xcb04,r4
0ae76e  jmpr cc_UC,0x0ae784
0ae770  LAB_0ae770: mov r4,[r0]
0ae772  shr r4,#0xc
0ae774  and r4,#0xf
0ae778  andb RL6,RL4
0ae77a  jmpr cc_UC,0x0ae784
0ae77c  LAB_0ae77c: mov r4,0xc64a
0ae780  and 0xcb00,r4
0ae784  LAB_0ae784: mov r4,#0x4
0ae786  and r4,r13
0ae788  cmp r4,#0x0
0ae78a  jmpr cc_EQ,0x0ae7cc
0ae78c  or r15,#0x4
0ae78e  cmp r8,#0x3
0ae790  jmpr cc_NE,0x0ae7b8
0ae792  cmp r14,#0x79
0ae796  jmpr cc_EQ,0x0ae7c4
0ae798  cmp r14,#0x7a
0ae79c  jmpr cc_NE,0x0ae7a8
0ae79e  mov r4,0xc652
0ae7a2  and 0xcb02,r4
0ae7a6  jmpr cc_UC,0x0ae7cc
0ae7a8  LAB_0ae7a8: cmp r14,#0x7b
0ae7ac  jmpr cc_NE,0x0ae7cc
0ae7ae  mov r4,0xc654
0ae7b2  and 0xcb04,r4
0ae7b6  jmpr cc_UC,0x0ae7cc
0ae7b8  LAB_0ae7b8: mov r4,[r0]
0ae7ba  shr r4,#0x1
0ae7bc  and r4,#0xf
0ae7c0  andb RL6,RL4
0ae7c2  jmpr cc_UC,0x0ae7cc
0ae7c4  LAB_0ae7c4: mov r4,0xc650
0ae7c8  and 0xcb00,r4
0ae7cc  LAB_0ae7cc: mov r4,#0x8
0ae7ce  and r4,r13
0ae7d0  cmp r4,#0x0
0ae7d2  jmpr cc_EQ,0x0ae820
0ae7d4  mov r4,[r1+#0x631c]
0ae7d8  mov r5,[r4]
0ae7da  jnb r5.0x8,0x0ae820
0ae7de  or r15,#0x8
0ae7e2  cmp r8,#0x3
0ae7e4  jmpr cc_NE,0x0ae80c
0ae7e6  cmp r14,#0x79
0ae7ea  jmpr cc_EQ,0x0ae818
0ae7ec  cmp r14,#0x7a
0ae7f0  jmpr cc_NE,0x0ae7fc
0ae7f2  mov r4,0xc652
0ae7f6  and 0xcb02,r4
0ae7fa  jmpr cc_UC,0x0ae820
0ae7fc  LAB_0ae7fc: cmp r14,#0x7b
0ae800  jmpr cc_NE,0x0ae820
0ae802  mov r4,0xc654
0ae806  and 0xcb04,r4
0ae80a  jmpr cc_UC,0x0ae820
0ae80c  LAB_0ae80c: mov r4,[r0]
0ae80e  shr r4,#0x1
0ae810  and r4,#0xf
0ae814  andb RL6,RL4
0ae816  jmpr cc_UC,0x0ae820
0ae818  LAB_0ae818: mov r4,0xc650
0ae81c  and 0xcb00,r4
0ae820  LAB_0ae820: mov r4,#0x10
0ae824  and r4,r13
0ae826  cmp r4,#0x0
0ae828  jmpr cc_EQ,0x0ae872
0ae82a  mov r4,[r0]
0ae82c  jnb r4.0x5,0x0ae872
0ae830  or r15,#0x10
0ae834  cmp r8,#0x3
0ae836  jmpr cc_NE,0x0ae85e
0ae838  cmp r14,#0x79
0ae83c  jmpr cc_EQ,0x0ae86a
0ae83e  cmp r14,#0x7a
0ae842  jmpr cc_NE,0x0ae84e
0ae844  mov r5,0xc652
0ae848  and 0xcb02,r5
0ae84c  jmpr cc_UC,0x0ae872
0ae84e  LAB_0ae84e: cmp r14,#0x7b
0ae852  jmpr cc_NE,0x0ae872
0ae854  mov r4,0xc654
0ae858  and 0xcb04,r4
0ae85c  jmpr cc_UC,0x0ae872
0ae85e  LAB_0ae85e: mov r4,[r0]
0ae860  shr r4,#0x1
0ae862  and r4,#0xf
0ae866  andb RL6,RL4
0ae868  jmpr cc_UC,0x0ae872
0ae86a  LAB_0ae86a: mov r4,0xc650
0ae86e  and 0xcb00,r4
0ae872  LAB_0ae872: mov r4,#0x20
0ae876  and r4,r13
0ae878  cmp r4,#0x0
0ae87a  jmpr cc_EQ,0x0ae8c4
0ae87c  mov r4,[r0]
0ae87e  jnb r4.0xa,0x0ae8c4
0ae882  or r15,#0x20
0ae886  cmp r8,#0x3
0ae888  jmpr cc_NE,0x0ae8b0
0ae88a  cmp r14,#0x79
0ae88e  jmpr cc_EQ,0x0ae8bc
0ae890  cmp r14,#0x7a
0ae894  jmpr cc_NE,0x0ae8a0
0ae896  mov r5,0xc64c
0ae89a  and 0xcb02,r5
0ae89e  jmpr cc_UC,0x0ae8c4
0ae8a0  LAB_0ae8a0: cmp r14,#0x7b
0ae8a4  jmpr cc_NE,0x0ae8c4
0ae8a6  mov r4,0xc64e
0ae8aa  and 0xcb04,r4
0ae8ae  jmpr cc_UC,0x0ae8c4
0ae8b0  LAB_0ae8b0: mov r4,[r0]
0ae8b2  shr r4,#0xc
0ae8b4  and r4,#0xf
0ae8b8  andb RL6,RL4
0ae8ba  jmpr cc_UC,0x0ae8c4
0ae8bc  LAB_0ae8bc: mov r4,0xc64a
0ae8c0  and 0xcb00,r4
0ae8c4  LAB_0ae8c4: mov r4,#0x40
0ae8c8  and r4,r13
0ae8ca  cmp r4,#0x0
0ae8cc  jmpr cc_EQ,0x0ae916
0ae8ce  mov r4,[r0]
0ae8d0  jnb r4.0x9,0x0ae916
0ae8d4  or r15,#0x40
0ae8d8  cmp r8,#0x3
0ae8da  jmpr cc_NE,0x0ae902
0ae8dc  cmp r14,#0x79
0ae8e0  jmpr cc_EQ,0x0ae90e
0ae8e2  cmp r14,#0x7a
0ae8e6  jmpr cc_NE,0x0ae8f2
0ae8e8  mov r5,0xc64c
0ae8ec  and 0xcb02,r5
0ae8f0  jmpr cc_UC,0x0ae916
0ae8f2  LAB_0ae8f2: cmp r14,#0x7b
0ae8f6  jmpr cc_NE,0x0ae916
0ae8f8  mov r4,0xc64e
0ae8fc  and 0xcb04,r4
0ae900  jmpr cc_UC,0x0ae916
0ae902  LAB_0ae902: mov r4,[r0]
0ae904  shr r4,#0xc
0ae906  and r4,#0xf
0ae90a  andb RL6,RL4
0ae90c  jmpr cc_UC,0x0ae916
0ae90e  LAB_0ae90e: mov r4,0xc64a
0ae912  and 0xcb00,r4
0ae916  LAB_0ae916: mov r4,#0x80
0ae91a  and r4,r13
0ae91c  cmp r4,#0x0
0ae91e  jmpr cc_EQ,0x0ae968
0ae920  mov r4,[r0]
0ae922  jnb r4.0x8,0x0ae968
0ae926  or r15,#0x80
0ae92a  cmp r8,#0x3
0ae92c  jmpr cc_NE,0x0ae954
0ae92e  cmp r14,#0x79
0ae932  jmpr cc_EQ,0x0ae960
0ae934  cmp r14,#0x7a
0ae938  jmpr cc_NE,0x0ae944
0ae93a  mov r5,0xc64c
0ae93e  and 0xcb02,r5
0ae942  jmpr cc_UC,0x0ae968
0ae944  LAB_0ae944: cmp r14,#0x7b
0ae948  jmpr cc_NE,0x0ae968
0ae94a  mov r4,0xc64e
0ae94e  and 0xcb04,r4
0ae952  jmpr cc_UC,0x0ae968
0ae954  LAB_0ae954: mov r4,[r0]
0ae956  shr r4,#0xc
0ae958  and r4,#0xf
0ae95c  andb RL6,RL4
0ae95e  jmpr cc_UC,0x0ae968
0ae960  LAB_0ae960: mov r4,0xc64a
0ae964  and 0xcb00,r4
0ae968  LAB_0ae968: mov r4,#0x100
0ae96c  and r4,r13
0ae96e  cmp r4,#0x0
0ae970  jmpr cc_EQ,0x0ae9d0
0ae972  mov r4,[r0]
0ae974  jnb r4.0x6,0x0ae9d0
0ae978  or r15,#0x100
0ae97c  cmp r8,#0x3
0ae97e  jmpr cc_NE,0x0ae9ae
0ae980  cmp r14,#0x79
0ae984  jmpr cc_EQ,0x0ae9c4
0ae986  cmp r14,#0x7a
0ae98a  jmpr cc_NE,0x0ae99a
0ae98c  mov r5,0xc652
0ae990  or r5,0xc64c
0ae994  and 0xcb02,r5
0ae998  jmpr cc_UC,0x0ae9d0
0ae99a  LAB_0ae99a: cmp r14,#0x7b
0ae99e  jmpr cc_NE,0x0ae9d0
0ae9a0  mov r4,0xc654
0ae9a4  or r4,0xc64e
0ae9a8  and 0xcb04,r4
0ae9ac  jmpr cc_UC,0x0ae9d0
0ae9ae  LAB_0ae9ae: mov r4,[r0]
0ae9b0  shr r4,#0x1
0ae9b2  and r4,#0xf
0ae9b6  mov r5,[r0]
0ae9b8  shr r5,#0xc
0ae9ba  and r5,#0xf
0ae9be  or r4,r5
0ae9c0  andb RL6,RL4
0ae9c2  jmpr cc_UC,0x0ae9d0
0ae9c4  LAB_0ae9c4: mov r4,0xc650
0ae9c8  or r4,0xc64a
0ae9cc  and 0xcb00,r4
0ae9d0  LAB_0ae9d0: mov r4,#0x200
0ae9d4  and r4,r13
0ae9d6  cmp r4,#0x0
0ae9d8  jmpr cc_EQ,0x0aea38
0ae9da  mov r4,[r0]
0ae9dc  jb r4.0x6,0x0aea38
0ae9e0  or r15,#0x200
0ae9e4  cmp r8,#0x3
0ae9e6  jmpr cc_NE,0x0aea16
0ae9e8  cmp r14,#0x79
0ae9ec  jmpr cc_EQ,0x0aea2c
0ae9ee  cmp r14,#0x7a
0ae9f2  jmpr cc_NE,0x0aea02
0ae9f4  mov r5,0xc652
0ae9f8  or r5,0xc64c
0ae9fc  and 0xcb02,r5
0aea00  jmpr cc_UC,0x0aea38
0aea02  LAB_0aea02: cmp r14,#0x7b
0aea06  jmpr cc_NE,0x0aea38
0aea08  mov r4,0xc654
0aea0c  or r4,0xc64e
0aea10  and 0xcb04,r4
0aea14  jmpr cc_UC,0x0aea38
0aea16  LAB_0aea16: mov r4,[r0]
0aea18  shr r4,#0x1
0aea1a  and r4,#0xf
0aea1e  mov r5,[r0]
0aea20  shr r5,#0xc
0aea22  and r5,#0xf
0aea26  or r4,r5
0aea28  andb RL6,RL4
0aea2a  jmpr cc_UC,0x0aea38
0aea2c  LAB_0aea2c: mov r4,0xc650
0aea30  or r4,0xc64a
0aea34  and 0xcb00,r4
0aea38  LAB_0aea38: mov r4,#0x400
0aea3c  and r4,r13
0aea3e  cmp r4,#0x0
0aea40  jmpr cc_EQ,0x0aeab6
0aea42  mov r4,[r1+#0x631a]
0aea46  movb RL5,[r4+#0x10]
0aea4a  movbz r4,RL5
0aea4c  and r4,#0xf
0aea50  movb RL5,[r4+#0xcbe]
0aea54  movbz r4,RL5
0aea56  and r4,#0x10
0aea5a  cmp r4,#0x0
0aea5c  jmpr cc_EQ,0x0aeab6
0aea5e  or r15,#0x400
0aea62  cmp r8,#0x3
0aea64  jmpr cc_NE,0x0aea94
0aea66  cmp r14,#0x79
0aea6a  jmpr cc_EQ,0x0aeaaa
0aea6c  cmp r14,#0x7a
0aea70  jmpr cc_NE,0x0aea80
0aea72  mov r4,0xc652
0aea76  or r4,0xc64c
0aea7a  and 0xcb02,r4
0aea7e  jmpr cc_UC,0x0aeab6
0aea80  LAB_0aea80: cmp r14,#0x7b
0aea84  jmpr cc_NE,0x0aeab6
0aea86  mov r4,0xc654
0aea8a  or r4,0xc64e
0aea8e  and 0xcb04,r4
0aea92  jmpr cc_UC,0x0aeab6
0aea94  LAB_0aea94: mov r4,[r0]
0aea96  shr r4,#0x1
0aea98  and r4,#0xf
0aea9c  mov r5,[r0]
0aea9e  shr r5,#0xc
0aeaa0  and r5,#0xf
0aeaa4  or r4,r5
0aeaa6  andb RL6,RL4
0aeaa8  jmpr cc_UC,0x0aeab6
0aeaaa  LAB_0aeaaa: mov r4,0xc650
0aeaae  or r4,0xc64a
0aeab2  and 0xcb00,r4
0aeab6  LAB_0aeab6: mov r4,#0x800
0aeaba  and r4,r13
0aeabc  cmp r4,#0x0
0aeabe  jmpr cc_EQ,0x0aeb1e
0aeac0  mov r4,[r1+#0x631a]
0aeac4  movb RL5,[r4+#0x10]
0aeac8  movbz r4,RL5
0aeaca  and r4,#0xf
0aeace  movb RL5,[r4+#0xcbe]
0aead2  movbz r4,RL5
0aead4  and r4,#0x10
0aead8  cmp r4,#0x0
0aeada  jmpr cc_EQ,0x0aeb1e
0aeadc  or r15,#0x800
0aeae0  cmp r8,#0x3
0aeae2  jmpr cc_NE,0x0aeb0a
0aeae4  cmp r14,#0x79
0aeae8  jmpr cc_EQ,0x0aeb16
0aeaea  cmp r14,#0x7a
0aeaee  jmpr cc_NE,0x0aeafa
0aeaf0  mov r4,0xc64c
0aeaf4  and 0xcb02,r4
0aeaf8  jmpr cc_UC,0x0aeb1e
0aeafa  LAB_0aeafa: cmp r14,#0x7b
0aeafe  jmpr cc_NE,0x0aeb1e
0aeb00  mov r4,0xc64e
0aeb04  and 0xcb04,r4
0aeb08  jmpr cc_UC,0x0aeb1e
0aeb0a  LAB_0aeb0a: mov r4,[r0]
0aeb0c  shr r4,#0xc
0aeb0e  and r4,#0xf
0aeb12  andb RL6,RL4
0aeb14  jmpr cc_UC,0x0aeb1e
0aeb16  LAB_0aeb16: mov r4,0xc64a
0aeb1a  and 0xcb00,r4
0aeb1e  LAB_0aeb1e: mov r4,#0x1000
0aeb22  and r4,r13
0aeb24  cmp r4,#0x0
0aeb26  jmpr cc_EQ,0x0aeb86
0aeb28  mov r4,[r1+#0x631a]
0aeb2c  movb RL5,[r4+#0x10]
0aeb30  movbz r4,RL5
0aeb32  and r4,#0xf
0aeb36  movb RL5,[r4+#0xcbe]
0aeb3a  movbz r4,RL5
0aeb3c  and r4,#0x10
0aeb40  cmp r4,#0x0
0aeb42  jmpr cc_EQ,0x0aeb86
0aeb44  or r15,#0x1000
0aeb48  cmp r8,#0x3
0aeb4a  jmpr cc_NE,0x0aeb72
0aeb4c  cmp r14,#0x79
0aeb50  jmpr cc_EQ,0x0aeb7e
0aeb52  cmp r14,#0x7a
0aeb56  jmpr cc_NE,0x0aeb62
0aeb58  mov r4,0xc652
0aeb5c  and 0xcb02,r4
0aeb60  jmpr cc_UC,0x0aeb86
0aeb62  LAB_0aeb62: cmp r14,#0x7b
0aeb66  jmpr cc_NE,0x0aeb86
0aeb68  mov r4,0xc654
0aeb6c  and 0xcb04,r4
0aeb70  jmpr cc_UC,0x0aeb86
0aeb72  LAB_0aeb72: mov r4,[r0]
0aeb74  shr r4,#0x1
0aeb76  and r4,#0xf
0aeb7a  andb RL6,RL4
0aeb7c  jmpr cc_UC,0x0aeb86
0aeb7e  LAB_0aeb7e: mov r4,0xc650
0aeb82  and 0xcb00,r4
0aeb86  LAB_0aeb86: cmp r15,r13
0aeb88  jmpr cc_NE,0x0aeb92
0aeb8a  bset r9.0x0
0aeb8c  movbz r4,RL6
0aeb8e  mov 0xcafe,r4
0aeb92  LAB_0aeb92: bmov 0xff10.0x6,r9.0x0
0aeb96  add r0,#0x2
0aeb98  mov r6,[r0+]
0aeb9a  mov r8,[r0+]
0aeb9c  mov r9,[r0+]
0aeb9e  rets
*/

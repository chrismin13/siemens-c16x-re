// can_diag_190_alive @ 0a71a4  (202 bytes)

/* Checks IPC 0x190 alive counter 0xE0A6 vs expected 0xE0BE (mod 16); reports DTC 0x0F
   (0xF1715/0xF176B) -> 0xFD22.14 */

ushort can_diag_190_alive(void)

{
  byte bVar1;
  short sVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined2 uVar5;
  ushort uVar6;
  ushort uVar7;
  char cVar8;
  ushort uVar9;
  byte bVar10;
  
  uVar9 = DAT_00fdaa;
  if ((((uVar9 & 0x1000) == 0) || (uVar9 = v_sys_cfg_flags, (uVar9 & 0x400) != 0)) ||
     (uVar9 = v_sys_cfg_flags, (uVar9 & 0x100) != 0)) {
    bVar10 = 0;
    uVar3 = DAT_00e0a6;
    DAT_00e0be = uVar3;
    uVar9 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar9 & 0xff7f;
  }
  else {
    uVar9 = v_can_cat_flags_fd24;
    if ((uVar9 & 0x80) == 0) {
      uVar9 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar9 | 0x80;
      bVar10 = 0;
      uVar3 = DAT_00e0a6;
      DAT_00e0be = uVar3;
    }
    else {
      bVar10 = 0x10;
      cVar8 = DAT_00e0be;
      bVar1 = cVar8 + 1U & 0xf;
      DAT_00e0be = bVar1;
      bVar4 = DAT_00e0a6;
      if (bVar1 != bVar4) {
        bVar10 = 0x11;
        uVar3 = DAT_00e0a6;
        DAT_00e0be = uVar3;
      }
    }
  }
  sVar2 = (short)(bVar10 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
  if (sVar2 == 0) {
    uVar9 = *(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0923b2 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar10 & 0xf) != 0)) {
      obd_fault_report_deb(0xf,bVar10,DAT_0f1715,DAT_0f176b,1);
      uVar9 = PSW;
      cVar8 = (char)((uVar9 & 0x40) >> 6);
    }
    else {
      cVar8 = '\0';
    }
    uVar9 = (ushort)cVar8;
  }
  uVar5 = PSW;
  uVar6 = PSW;
  uVar7 = PSW;
  PSW = uVar7 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar5 = v_mon_flags_fd22;
  uVar7 = PSW;
  uVar6 = v_mon_flags_fd22;
  v_mon_flags_fd22 = uVar6 & 0xbfff | ((uVar7 & 0x40) >> 6) << 0xe;
  return uVar9;
}


/* ---- disassembly ----
0a71a4  mov [-r0],r6
0a71a6  jnb 0xfdaa.0xc,0x0a71ea
0a71aa  jb 0xfdf4.0xa,0x0a71ea
0a71ae  jb 0xfdf4.0x8,0x0a71ea
0a71b2  jb 0xfd24.0x7,0x0a71c4
0a71b6  bset 0xfd24.0x7
0a71b8  movb RL6,#0x0
0a71ba  movb RL4,0xe0a6
0a71be  movb 0xe0be,RL4
0a71c2  jmpr cc_UC,0x0a71f6
0a71c4  LAB_0a71c4: movb RL6,#0x10
0a71c8  movb RL4,0xe0be
0a71cc  addb RL4,#0x1
0a71ce  andb RL4,#0xf
0a71d2  movb 0xe0be,RL4
0a71d6  cmpb RL4,0xe0a6
0a71da  jmpr cc_EQ,0x0a71f6
0a71dc  movb RL6,#0x11
0a71e0  movb RL5,0xe0a6
0a71e4  movb 0xe0be,RL5
0a71e8  jmpr cc_UC,0x0a71f6
0a71ea  LAB_0a71ea: movb RL6,#0x0
0a71ec  movb RL4,0xe0a6
0a71f0  movb 0xe0be,RL4
0a71f4  bclr 0xfd24.0x7
0a71f6  LAB_0a71f6: movbz r4,RL6
0a71f8  and r4,#0x10
0a71fc  ashr r4,#0x4
0a71fe  mov r5,0x63b2
0a7202  and r4,#0x1
0a7204  shl r4,#0x4
0a7206  mov r2,[r5]
0a7208  and r2,#0xffef
0a720c  or r2,r4
0a720e  shr r4,#0x4
0a7210  mov [r5],r2
0a7212  cmp r4,#0x0
0a7214  jmpr cc_EQ,0x0a7254
0a7216  jmpr cc_UC,0x0a7218
0a7218  LAB_0a7218: mov r4,0x63b2
0a721c  mov r5,[r4]
0a721e  jnb r5.0x9,0x0a7234
0a7222  jmpr cc_UC,0x0a7224
0a7224  LAB_0a7224: movbz r4,RL6
0a7226  and r4,#0xf
0a722a  cmp r4,#0x0
0a722c  jmpr cc_NE,0x0a7234
0a722e  jmpr cc_UC,0x0a7230
0a7230  LAB_0a7230: movb RL4,#0x0
0a7232  jmpr cc_UC,0x0a7250
0a7234  LAB_0a7234: mov r4,#0x1
0a7236  mov [-r0],r4
0a7238  mov r12,#0xf
0a723a  movbz r13,RL6
0a723c  movbz r14,0x1715
0a7240  movbz r15,0x176b
0a7244  calls 0x0ae28c
0a7248  add r0,#0x2
0a724a  movb RL4,#0x0
0a724c  bmov r4.0x0,0xff10.0x6
0a7250  LAB_0a7250: movbs r4,RL4
0a7252  jmpr cc_UC,0x0a7260
0a7254  LAB_0a7254: mov r4,0x63b2
0a7258  mov r5,[r4]
0a725a  shr r5,#0x8
0a725c  and r5,#0x1
0a725e  mov r4,r5
0a7260  LAB_0a7260: cmp r4,#0x0
0a7262  bmovn 0xff10.0x6,0xff10.0x3
0a7266  bmov 0xfd22.0xe,0xff10.0x6
0a726a  mov r6,[r0+]
0a726c  rets
*/

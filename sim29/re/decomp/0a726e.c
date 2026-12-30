// can_diag_220_alive @ 0a726e  (340 bytes)

/* WARNING: Removing unreachable block (ram,0x0a72ae) */
/* WARNING: Removing unreachable block (ram,0x0a7298) */
/* Checks TCM 0x220 alive counter 0xE09E vs expected 0xE0BF; reports DTC 0x11 (0xF1717/0xF176D) ->
   0xFD22.15 */

ushort can_diag_220_alive(void)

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
  
  uVar9 = v_sys_cfg_flags;
  if ((uVar9 & 8) == 0) {
    uVar9 = PSW;
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
    uVar9 = PSW;
    if ((uVar9 & 0x40) == 0) {
      *(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) =
           *(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) & 0xffef | 0x10;
      if ((*(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) & 0x200) == 0) {
        obd_fault_report_deb(0x11,0x10,1,1,1);
      }
      uVar5 = PSW;
      uVar9 = PSW;
      uVar6 = PSW;
      PSW = uVar6 & 0xffbf | ((uVar9 & 8) >> 3 ^ 1) << 6;
      uVar5 = v_mon_flags_fd22;
      uVar6 = PSW;
      uVar9 = v_mon_flags_fd22;
      v_mon_flags_fd22 = uVar9 & 0x7fff | ((uVar6 & 0x40) >> 6) << 0xf;
      bVar10 = DAT_00e09e;
      DAT_00e0bf = bVar10;
      uVar9 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar9 & 0xfeff;
      return (ushort)bVar10;
    }
  }
  uVar9 = v_sys_cfg_flags;
  if (((((uVar9 & 8) == 0) || (uVar9 = DAT_00fdaa, (uVar9 & 0x1000) == 0)) ||
      (uVar9 = v_sys_cfg_flags, (uVar9 & 0x800) != 0)) ||
     (uVar9 = v_sys_cfg_flags, (uVar9 & 0x100) != 0)) {
    bVar10 = 0;
    uVar3 = DAT_00e09e;
    DAT_00e0bf = uVar3;
    uVar9 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar9 & 0xfeff;
  }
  else {
    uVar9 = v_can_cat_flags_fd24;
    if ((uVar9 & 0x100) == 0) {
      uVar9 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar9 | 0x100;
      bVar10 = 0;
      uVar3 = DAT_00e09e;
      DAT_00e0bf = uVar3;
    }
    else {
      bVar10 = 0x10;
      cVar8 = DAT_00e0bf;
      bVar1 = cVar8 + 1U & 0xf;
      DAT_00e0bf = bVar1;
      bVar4 = DAT_00e09e;
      if (bVar1 != bVar4) {
        bVar10 = 0x11;
        uVar3 = DAT_00e09e;
        DAT_00e0bf = uVar3;
      }
    }
  }
  sVar2 = (short)(bVar10 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) & 0xffef | sVar2 << 4;
  if (sVar2 == 0) {
    uVar9 = *(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0923c6 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar10 & 0xf) != 0)) {
      obd_fault_report_deb(0x11,bVar10,DAT_0f1717,DAT_0f176d,1);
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
  v_mon_flags_fd22 = uVar6 & 0x7fff | ((uVar7 & 0x40) >> 6) << 0xf;
  return uVar9;
}


/* ---- disassembly ----
0a726e  mov [-r0],r6
0a7270  jb 0xfdf4.0x3,0x0a72f4
0a7274  mov r4,0x63c6
0a7278  mov r5,[r4]
0a727a  shr r5,#0x5
0a727c  and r5,#0x1
0a727e  cmp r5,#0x0
0a7280  bmovn 0xff10.0x6,0xff10.0x3
0a7284  jb 0xff10.0x6,0x0a72f4
0a7288  movb RL6,#0x10
0a728c  mov r5,[r4]
0a728e  bfldl r5,#0x10,#0x10
0a7292  mov [r4],r5
0a7294  mov r4,#0x1
0a7296  cmp r4,#0x0
0a7298  jmpr cc_EQ,0x0a72d2
0a729a  jmpr cc_UC,0x0a729c
0a729c  LAB_0a729c: mov r4,0x63c6
0a72a0  mov r5,[r4]
0a72a2  jnb r5.0x9,0x0a72b4
0a72a6  jmpr cc_UC,0x0a72a8
0a72a8  LAB_0a72a8: mov r4,#0x1
0a72aa  cmp r4,#0x0
0a72ac  jmpr cc_NE,0x0a72b0
0a72ae  jmpr cc_UC,0x0a72b4
0a72b0  LAB_0a72b0: movb RL4,#0x0
0a72b2  jmpr cc_UC,0x0a72ce
0a72b4  LAB_0a72b4: mov r4,#0x1
0a72b6  mov [-r0],r4
0a72b8  mov r12,#0x11
0a72bc  movbz r13,RL6
0a72be  mov r14,r4
0a72c0  mov r15,r4
0a72c2  calls 0x0ae28c
0a72c6  add r0,#0x2
0a72c8  movb RL4,#0x0
0a72ca  bmov r4.0x0,0xff10.0x6
0a72ce  LAB_0a72ce: movbs r4,RL4
0a72d0  jmpr cc_UC,0x0a72de
0a72d2  LAB_0a72d2: mov r4,0x63c6
0a72d6  mov r5,[r4]
0a72d8  shr r5,#0x8
0a72da  and r5,#0x1
0a72dc  mov r4,r5
0a72de  LAB_0a72de: cmp r4,#0x0
0a72e0  bmovn 0xff10.0x6,0xff10.0x3
0a72e4  bmov 0xfd22.0xf,0xff10.0x6
0a72e8  movb RL4,0xe09e
0a72ec  movb 0xe0bf,RL4
0a72f0  bclr 0xfd24.0x8
0a72f2  jmpr cc_UC,0x0a73be
0a72f4  LAB_0a72f4: jnb 0xfdf4.0x3,0x0a733c
0a72f8  jnb 0xfdaa.0xc,0x0a733c
0a72fc  jb 0xfdf4.0xb,0x0a733c
0a7300  jb 0xfdf4.0x8,0x0a733c
0a7304  jb 0xfd24.0x8,0x0a7316
0a7308  bset 0xfd24.0x8
0a730a  movb RL6,#0x0
0a730c  movb RL4,0xe09e
0a7310  movb 0xe0bf,RL4
0a7314  jmpr cc_UC,0x0a7348
0a7316  LAB_0a7316: movb RL6,#0x10
0a731a  movb RL4,0xe0bf
0a731e  addb RL4,#0x1
0a7320  andb RL4,#0xf
0a7324  movb 0xe0bf,RL4
0a7328  cmpb RL4,0xe09e
0a732c  jmpr cc_EQ,0x0a7348
0a732e  movb RL6,#0x11
0a7332  movb RL5,0xe09e
0a7336  movb 0xe0bf,RL5
0a733a  jmpr cc_UC,0x0a7348
0a733c  LAB_0a733c: movb RL6,#0x0
0a733e  movb RL4,0xe09e
0a7342  movb 0xe0bf,RL4
0a7346  bclr 0xfd24.0x8
0a7348  LAB_0a7348: movbz r4,RL6
0a734a  and r4,#0x10
0a734e  ashr r4,#0x4
0a7350  mov r5,0x63c6
0a7354  and r4,#0x1
0a7356  shl r4,#0x4
0a7358  mov r2,[r5]
0a735a  and r2,#0xffef
0a735e  or r2,r4
0a7360  shr r4,#0x4
0a7362  mov [r5],r2
0a7364  cmp r4,#0x0
0a7366  jmpr cc_EQ,0x0a73a8
0a7368  jmpr cc_UC,0x0a736a
0a736a  LAB_0a736a: mov r4,0x63c6
0a736e  mov r5,[r4]
0a7370  jnb r5.0x9,0x0a7386
0a7374  jmpr cc_UC,0x0a7376
0a7376  LAB_0a7376: movbz r4,RL6
0a7378  and r4,#0xf
0a737c  cmp r4,#0x0
0a737e  jmpr cc_NE,0x0a7386
0a7380  jmpr cc_UC,0x0a7382
0a7382  LAB_0a7382: movb RL4,#0x0
0a7384  jmpr cc_UC,0x0a73a4
0a7386  LAB_0a7386: mov r4,#0x1
0a7388  mov [-r0],r4
0a738a  mov r12,#0x11
0a738e  movbz r13,RL6
0a7390  movbz r14,0x1717
0a7394  movbz r15,0x176d
0a7398  calls 0x0ae28c
0a739c  add r0,#0x2
0a739e  movb RL4,#0x0
0a73a0  bmov r4.0x0,0xff10.0x6
0a73a4  LAB_0a73a4: movbs r4,RL4
0a73a6  jmpr cc_UC,0x0a73b4
0a73a8  LAB_0a73a8: mov r4,0x63c6
0a73ac  mov r5,[r4]
0a73ae  shr r5,#0x8
0a73b0  and r5,#0x1
0a73b2  mov r4,r5
0a73b4  LAB_0a73b4: cmp r4,#0x0
0a73b6  bmovn 0xff10.0x6,0xff10.0x3
0a73ba  bmov 0xfd22.0xf,0xff10.0x6
0a73be  LAB_0a73be: mov r6,[r0+]
0a73c0  rets
*/

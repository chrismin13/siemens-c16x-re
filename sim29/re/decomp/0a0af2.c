// io_main_rly_mon_130ms @ 0a0af2  (350 bytes)

/* Task 0x3C (130 ms Q2 via timer 21 0a0c50) main-relay latch/supply monitor: checks stuck-closed
   flag 0xFDF8.8 after powerdown -> DTC 0x22 (P0563, 0xFD20.2/.4) and early-drop 0xFD92.2/.3 -> DTC
   0x21 (P0562, 0xFD20.3) */

ushort io_main_rly_mon_130ms(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  
  obd_inh_main_rly_mon();
  uVar6 = DAT_00fd20;
  if ((((uVar6 & 0x40) == 0) && (uVar6 = DAT_00fd20, (uVar6 & 4) == 0)) &&
     (uVar6 = v_sys_cfg_flags, (uVar6 & 0x40) != 0)) {
    bVar7 = 0x10;
    uVar6 = DAT_00fdf8;
    if ((uVar6 & 0x100) != 0) {
      bVar7 = 0x11;
      uVar6 = DAT_00fdf8;
      DAT_00fdf8 = uVar6 & 0xfeff;
    }
  }
  else {
    bVar7 = 0;
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092470 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092470 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092470 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar7 & 0xf) != 0)))) {
    obd_fault_report_deb(0x22,bVar7,DAT_0f1733,DAT_0f1789,1);
  }
  uVar6 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar6 = DAT_00fd20;
  DAT_00fd20 = uVar6 & 0xffef | ((uVar3 & 0x40) >> 6) << 4;
  uVar6 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar6 & 8) >> 3 ^ 1) << 6;
  uVar3 = PSW;
  uVar6 = DAT_00fd20;
  DAT_00fd20 = uVar6 & 0xfffb | ((uVar3 & 0x40) >> 6) << 2;
  uVar6 = DAT_00fd20;
  if (((uVar6 & 0x40) == 0) && (uVar6 = DAT_00fd92, (uVar6 & 0x10) != 0)) {
    bVar7 = 0x10;
    uVar6 = DAT_00fd92;
    if (((uVar6 & 4) != 0) || (uVar6 = DAT_00fd92, (uVar6 & 8) != 0)) {
      bVar7 = 0x11;
      uVar6 = DAT_00fd92;
      DAT_00fd92 = uVar6 & 0xfff7;
      uVar6 = DAT_00fd92;
      DAT_00fd92 = uVar6 & 0xfffb;
    }
  }
  else {
    bVar7 = 0;
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092466 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar7 & 0xf) != 0)) {
      obd_fault_report_deb(0x21,bVar7,DAT_0f1732,DAT_0f1788,1);
      uVar6 = PSW;
      cVar5 = (char)((uVar6 & 0x40) >> 6);
    }
    else {
      cVar5 = '\0';
    }
    uVar6 = (ushort)cVar5;
  }
  uVar2 = PSW;
  uVar3 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar3 & 8) >> 3 ^ 1) << 6;
  uVar2 = DAT_00fd20;
  uVar4 = PSW;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xfff7 | ((uVar4 & 0x40) >> 6) << 3;
  uVar3 = DAT_00fd20;
  if (((uVar3 & 0x10) == 0) && (uVar3 = DAT_00fd20, (uVar3 & 8) == 0)) {
    uVar3 = PSW;
    PSW = uVar3 & 0xffbf;
  }
  else {
    uVar3 = PSW;
    PSW = uVar3 | 0x40;
  }
  uVar2 = DAT_00fd20;
  uVar4 = PSW;
  uVar3 = DAT_00fd20;
  DAT_00fd20 = uVar3 & 0xfffd | ((uVar4 & 0x40) >> 6) << 1;
  return uVar6;
}


/* ---- disassembly ----
0a0af2  mov [-r0],r6
0a0af4  calls 0x09ff2c
0a0af8  jb 0xfd20.0x6,0x0a0b14
0a0afc  jb 0xfd20.0x2,0x0a0b14
0a0b00  jnb 0xfdf4.0x6,0x0a0b14
0a0b04  movb RL6,#0x10
0a0b08  jnb 0xfdf8.0x8,0x0a0b16
0a0b0c  movb RL6,#0x11
0a0b10  bclr 0xfdf8.0x8
0a0b12  jmpr cc_UC,0x0a0b16
0a0b14  LAB_0a0b14: movb RL6,#0x0
0a0b16  LAB_0a0b16: movbz r4,RL6
0a0b18  and r4,#0x10
0a0b1c  ashr r4,#0x4
0a0b1e  mov r5,0x6470
0a0b22  and r4,#0x1
0a0b24  shl r4,#0x4
0a0b26  mov r2,[r5]
0a0b28  and r2,#0xffef
0a0b2c  or r2,r4
0a0b2e  shr r4,#0x4
0a0b30  mov [r5],r2
0a0b32  cmp r4,#0x0
0a0b34  jmpr cc_EQ,0x0a0b76
0a0b36  jmpr cc_UC,0x0a0b38
0a0b38  LAB_0a0b38: mov r4,0x6470
0a0b3c  mov r5,[r4]
0a0b3e  jnb r5.0x9,0x0a0b54
0a0b42  jmpr cc_UC,0x0a0b44
0a0b44  LAB_0a0b44: movbz r4,RL6
0a0b46  and r4,#0xf
0a0b4a  cmp r4,#0x0
0a0b4c  jmpr cc_NE,0x0a0b54
0a0b4e  jmpr cc_UC,0x0a0b50
0a0b50  LAB_0a0b50: movb RL4,#0x0
0a0b52  jmpr cc_UC,0x0a0b72
0a0b54  LAB_0a0b54: mov r4,#0x1
0a0b56  mov [-r0],r4
0a0b58  mov r12,#0x22
0a0b5c  movbz r13,RL6
0a0b5e  movbz r14,0x1733
0a0b62  movbz r15,0x1789
0a0b66  calls 0x0ae28c
0a0b6a  add r0,#0x2
0a0b6c  movb RL4,#0x0
0a0b6e  bmov r4.0x0,0xff10.0x6
0a0b72  LAB_0a0b72: movbs r4,RL4
0a0b74  jmpr cc_UC,0x0a0b82
0a0b76  LAB_0a0b76: mov r4,0x6470
0a0b7a  mov r5,[r4]
0a0b7c  shr r5,#0x8
0a0b7e  and r5,#0x1
0a0b80  mov r4,r5
0a0b82  LAB_0a0b82: cmp r4,#0x0
0a0b84  bmovn 0xff10.0x6,0xff10.0x3
0a0b88  bmov 0xfd20.0x4,0xff10.0x6
0a0b8c  mov r4,0x6470
0a0b90  mov r5,[r4]
0a0b92  shr r5,#0x5
0a0b94  and r5,#0x1
0a0b96  cmp r5,#0x0
0a0b98  bmovn 0xff10.0x6,0xff10.0x3
0a0b9c  bmov 0xfd20.0x2,0xff10.0x6
0a0ba0  jb 0xfd20.0x6,0x0a0bbe
0a0ba4  jnb 0xfd92.0x4,0x0a0bbe
0a0ba8  movb RL6,#0x10
0a0bac  jb 0xfd92.0x2,0x0a0bb4
0a0bb0  jnb 0xfd92.0x3,0x0a0bc0
0a0bb4  LAB_0a0bb4: movb RL6,#0x11
0a0bb8  bclr 0xfd92.0x3
0a0bba  bclr 0xfd92.0x2
0a0bbc  jmpr cc_UC,0x0a0bc0
0a0bbe  LAB_0a0bbe: movb RL6,#0x0
0a0bc0  LAB_0a0bc0: movbz r4,RL6
0a0bc2  and r4,#0x10
0a0bc6  ashr r4,#0x4
0a0bc8  mov r5,0x6466
0a0bcc  and r4,#0x1
0a0bce  shl r4,#0x4
0a0bd0  mov r2,[r5]
0a0bd2  and r2,#0xffef
0a0bd6  or r2,r4
0a0bd8  shr r4,#0x4
0a0bda  mov [r5],r2
0a0bdc  cmp r4,#0x0
0a0bde  jmpr cc_EQ,0x0a0c20
0a0be0  jmpr cc_UC,0x0a0be2
0a0be2  LAB_0a0be2: mov r4,0x6466
0a0be6  mov r5,[r4]
0a0be8  jnb r5.0x9,0x0a0bfe
0a0bec  jmpr cc_UC,0x0a0bee
0a0bee  LAB_0a0bee: movbz r4,RL6
0a0bf0  and r4,#0xf
0a0bf4  cmp r4,#0x0
0a0bf6  jmpr cc_NE,0x0a0bfe
0a0bf8  jmpr cc_UC,0x0a0bfa
0a0bfa  LAB_0a0bfa: movb RL4,#0x0
0a0bfc  jmpr cc_UC,0x0a0c1c
0a0bfe  LAB_0a0bfe: mov r4,#0x1
0a0c00  mov [-r0],r4
0a0c02  mov r12,#0x21
0a0c06  movbz r13,RL6
0a0c08  movbz r14,0x1732
0a0c0c  movbz r15,0x1788
0a0c10  calls 0x0ae28c
0a0c14  add r0,#0x2
0a0c16  movb RL4,#0x0
0a0c18  bmov r4.0x0,0xff10.0x6
0a0c1c  LAB_0a0c1c: movbs r4,RL4
0a0c1e  jmpr cc_UC,0x0a0c2c
0a0c20  LAB_0a0c20: mov r4,0x6466
0a0c24  mov r5,[r4]
0a0c26  shr r5,#0x8
0a0c28  and r5,#0x1
0a0c2a  mov r4,r5
0a0c2c  LAB_0a0c2c: cmp r4,#0x0
0a0c2e  bmovn 0xff10.0x6,0xff10.0x3
0a0c32  bmov 0xfd20.0x3,0xff10.0x6
0a0c36  jb 0xfd20.0x4,0x0a0c42
0a0c3a  jmpr cc_UC,0x0a0c3c
0a0c3c  LAB_0a0c3c: jb 0xfd20.0x3,0x0a0c42
0a0c40  jmpr cc_UC,0x0a0c46
0a0c42  LAB_0a0c42: bset 0xff10.0x6
0a0c44  jmpr cc_UC,0x0a0c48
0a0c46  LAB_0a0c46: bclr 0xff10.0x6
0a0c48  LAB_0a0c48: bmov 0xfd20.0x1,0xff10.0x6
0a0c4c  mov r6,[r0+]
0a0c4e  rets
*/

// thr_safety_pin_ctrl_5ms @ 0ccee4  (264 bytes)

/* Task 0x1D (5 ms ETC): disables/enables ETC H-bridge safety pin (0e6fbc/0e6fb6) on L2 light
   reaction 0xFD34.9, WDM 0xFD9A.1/.4, or TPS fault 0xFD7C.7; verifies pin feedback vs Ubatt 0xF2154
   -> DTC 0x26 (0ae28c) */

ushort thr_safety_pin_ctrl_5ms(void)

{
  short sVar1;
  undefined2 uVar2;
  ushort uVar3;
  ushort uVar4;
  char cVar5;
  ushort uVar6;
  byte bVar7;
  
  uVar6 = DAT_00fd78;
  if (((uVar6 & 0x200) == 0) || (DAT_0f2295 != '\x01')) {
    uVar6 = DAT_00fdaa;
    if ((((uVar6 & 0x4000) == 0) && (uVar6 = v_mon_reaction_flags, (uVar6 & 0x200) == 0)) &&
       (uVar6 = v_eng_state_flags, (uVar6 & 0x100) != 0)) {
      uVar6 = DAT_00fd94;
      if ((uVar6 & 1) != 0) {
        io_safety_pin_enable();
      }
    }
    else {
      uVar6 = v_mon_reaction_flags;
      if ((((uVar6 & 0x200) == 0) && (uVar6 = v_mon_wdm_flags, (uVar6 & 2) == 0)) &&
         (uVar6 = DAT_00fd7c, (uVar6 & 0x80) == 0)) {
        uVar6 = v_mon_wdm_flags;
        if (((uVar6 & 0x10) == 0) && (uVar6 = DAT_00fd94, (uVar6 & 1) != 0)) {
          io_safety_pin_enable();
        }
      }
      else {
        io_safety_pin_disable();
      }
    }
  }
  else {
    io_safety_pin_disable();
  }
  uVar6 = DAT_00fd94;
  if (((uVar6 & 1) == 0) && (uVar6 = v_mon_wdm_flags, (uVar6 & 1) == 0)) {
    uVar6 = PSW;
    PSW = uVar6 & 0xffbf;
  }
  else {
    uVar6 = PSW;
    PSW = uVar6 | 0x40;
  }
  uVar3 = PSW;
  uVar6 = DAT_00fd92;
  DAT_00fd92 = uVar6 & 0xbfff | ((uVar3 & 0x40) >> 6) << 0xe;
  uVar3 = DAT_00fd92;
  uVar6 = v_mon_state_flags;
  v_mon_state_flags = uVar6 & 0xfeff | ((uVar3 & 0x4000) >> 0xe) << 8;
  uVar6 = DAT_00fd92;
  uVar3 = Ram00fdca;
  Ram00fdca = uVar3 & 0xffef | (uVar6 >> 0xf) << 4;
  uVar6 = DAT_00fd92;
  if (((uVar6 & 0x8000) == 0) || (bVar7 = v_ubatt, bVar7 < c_thr_safepin_ubatt)) {
    uVar6 = DAT_00fdaa;
    DAT_00fdaa = uVar6 & 0x7fff;
  }
  else {
    uVar6 = DAT_00fdaa;
    DAT_00fdaa = uVar6 | 0x8000;
  }
  uVar6 = v_mon_state_flags;
  v_mon_state_flags = uVar6 & 0xfdff;
  bVar7 = 0;
  uVar6 = DAT_00fd92;
  if ((uVar6 & 0x4000) == 0) {
    bVar7 = 0x10;
    uVar6 = DAT_00fdaa;
    if ((uVar6 & 0x8000) != 0) {
      bVar7 = 0x11;
    }
  }
  sVar1 = (short)(bVar7 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092498 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092498 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if (sVar1 == 0) {
    uVar6 = *(ushort *)((uint3)((ushort)PTR_DAT_092498 & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_092498 & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((bVar7 & 0xf) != 0)) {
      obd_fault_report_deb(0x26,bVar7,DAT_0f1735,DAT_0f178b,1);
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
  uVar2 = v_mon_state_flags;
  uVar4 = PSW;
  uVar3 = v_mon_state_flags;
  v_mon_state_flags = uVar3 & 0xff7f | ((uVar4 & 0x40) >> 6) << 7;
  return uVar6;
}


/* ---- disassembly ----
0ccee4  mov [-r0],r6
0ccee6  jnb 0xfd78.0x9,0x0ccef8
0cceea  movb RL4,0x2295
0cceee  cmpb RL4,#0x1
0ccef0  jmpr cc_NE,0x0ccef8
0ccef2  calls 0x0e6fbc
0ccef6  jmpr cc_UC,0x0ccf2c
0ccef8  LAB_0ccef8: jb 0xfdaa.0xe,0x0ccf0e
0ccefc  jb 0xfd34.0x9,0x0ccf0e
0ccf00  jnb 0xfd30.0x8,0x0ccf0e
0ccf04  jnb 0xfd94.0x0,0x0ccf2c
0ccf08  calls 0x0e6fb6
0ccf0c  jmpr cc_UC,0x0ccf2c
0ccf0e  LAB_0ccf0e: jb 0xfd34.0x9,0x0ccf1a
0ccf12  jb 0xfd9a.0x1,0x0ccf1a
0ccf16  jnb 0xfd7c.0x7,0x0ccf20
0ccf1a  LAB_0ccf1a: calls 0x0e6fbc
0ccf1e  jmpr cc_UC,0x0ccf2c
0ccf20  LAB_0ccf20: jb 0xfd9a.0x4,0x0ccf2c
0ccf24  jnb 0xfd94.0x0,0x0ccf2c
0ccf28  calls 0x0e6fb6
0ccf2c  LAB_0ccf2c: jb 0xfd94.0x0,0x0ccf38
0ccf30  jmpr cc_UC,0x0ccf32
0ccf32  LAB_0ccf32: jb 0xfd9a.0x0,0x0ccf38
0ccf36  jmpr cc_UC,0x0ccf3c
0ccf38  LAB_0ccf38: bset 0xff10.0x6
0ccf3a  jmpr cc_UC,0x0ccf3e
0ccf3c  LAB_0ccf3c: bclr 0xff10.0x6
0ccf3e  LAB_0ccf3e: bmov 0xfd92.0xe,0xff10.0x6
0ccf42  bmov 0xfd5a.0x8,0xfd92.0xe
0ccf46  bmov 0xfdca.0x4,0xfd92.0xf
0ccf4a  jnb 0xfd92.0xf,0x0ccf5c
0ccf4e  movb RL4,0xe382
0ccf52  cmpb RL4,0x2154
0ccf56  jmpr cc_C,0x0ccf5c
0ccf58  bset 0xfdaa.0xf
0ccf5a  jmpr cc_UC,0x0ccf5e
0ccf5c  LAB_0ccf5c: bclr 0xfdaa.0xf
0ccf5e  LAB_0ccf5e: bclr 0xfd5a.0x9
0ccf60  movb RL6,#0x0
0ccf62  jb 0xfd92.0xe,0x0ccf72
0ccf66  movb RL6,#0x10
0ccf6a  jnb 0xfdaa.0xf,0x0ccf72
0ccf6e  movb RL6,#0x11
0ccf72  LAB_0ccf72: movbz r4,RL6
0ccf74  and r4,#0x10
0ccf78  ashr r4,#0x4
0ccf7a  mov r5,0x6498
0ccf7e  and r4,#0x1
0ccf80  shl r4,#0x4
0ccf82  mov r2,[r5]
0ccf84  and r2,#0xffef
0ccf88  or r2,r4
0ccf8a  shr r4,#0x4
0ccf8c  mov [r5],r2
0ccf8e  cmp r4,#0x0
0ccf90  jmpr cc_EQ,0x0ccfd2
0ccf92  jmpr cc_UC,0x0ccf94
0ccf94  LAB_0ccf94: mov r4,0x6498
0ccf98  mov r5,[r4]
0ccf9a  jnb r5.0x9,0x0ccfb0
0ccf9e  jmpr cc_UC,0x0ccfa0
0ccfa0  LAB_0ccfa0: movbz r4,RL6
0ccfa2  and r4,#0xf
0ccfa6  cmp r4,#0x0
0ccfa8  jmpr cc_NE,0x0ccfb0
0ccfaa  jmpr cc_UC,0x0ccfac
0ccfac  LAB_0ccfac: movb RL4,#0x0
0ccfae  jmpr cc_UC,0x0ccfce
0ccfb0  LAB_0ccfb0: mov r4,#0x1
0ccfb2  mov [-r0],r4
0ccfb4  mov r12,#0x26
0ccfb8  movbz r13,RL6
0ccfba  movbz r14,0x1735
0ccfbe  movbz r15,0x178b
0ccfc2  calls 0x0ae28c
0ccfc6  add r0,#0x2
0ccfc8  movb RL4,#0x0
0ccfca  bmov r4.0x0,0xff10.0x6
0ccfce  LAB_0ccfce: movbs r4,RL4
0ccfd0  jmpr cc_UC,0x0ccfde
0ccfd2  LAB_0ccfd2: mov r4,0x6498
0ccfd6  mov r5,[r4]
0ccfd8  shr r5,#0x8
0ccfda  and r5,#0x1
0ccfdc  mov r4,r5
0ccfde  LAB_0ccfde: cmp r4,#0x0
0ccfe0  bmovn 0xff10.0x6,0xff10.0x3
0ccfe4  bmov 0xfd5a.0x7,0xff10.0x6
0ccfe8  mov r6,[r0+]
0ccfea  rets
*/

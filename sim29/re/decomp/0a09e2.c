// io_main_rly_odrv_diag_cb @ 0a09e2  (272 bytes)

/* Smart-driver SPI diagnostic callback for Main Relay output (bit 1 of 0xF858..0xF860): reports DTC
   0x69 (P0685/6/7) via 0ae28c -> 0xFD20.0 & 0xE069 */

void io_main_rly_odrv_diag_cb(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  ushort uVar4;
  byte bVar5;
  
  obd_inh_main_rly_drv();
  uVar2 = DAT_00f860;
  if ((uVar2 & 2) == 0) {
    uVar2 = DAT_00fd20;
    if ((((uVar2 & 0x20) == 0) && (uVar2 = DAT_00fdaa, (uVar2 & 0x4000) != 0)) &&
       ((uVar2 = v_mon_ped_flags2, (uVar2 & 2) != 0 || (uVar2 = DAT_00f85e, (uVar2 & 2) != 0)))) {
      bVar5 = 0x10;
      uVar2 = DAT_00f85e;
      if ((uVar2 & 2) != 0) {
        uVar2 = DAT_00f858;
        if ((uVar2 & 2) == 0) {
          uVar2 = DAT_00f85a;
          if (((uVar2 & 2) != 0) || (uVar2 = DAT_00f85c, (uVar2 & 2) != 0)) {
            bVar5 = 0x12;
            uVar2 = DAT_00f85a;
            DAT_00f85a = uVar2 & 0xfffd;
            uVar2 = DAT_00f85c;
            DAT_00f85c = uVar2 & 0xfffd;
          }
        }
        else {
          bVar5 = 0x11;
          uVar2 = DAT_00f858;
          DAT_00f858 = uVar2 & 0xfffd;
        }
      }
    }
    else {
      uVar2 = DAT_00f858;
      DAT_00f858 = uVar2 & 0xfffd;
      uVar2 = DAT_00f85a;
      DAT_00f85a = uVar2 & 0xfffd;
      uVar2 = DAT_00f85c;
      DAT_00f85c = uVar2 & 0xfffd;
      bVar5 = 0;
    }
  }
  else {
    bVar5 = 0;
  }
  sVar1 = (short)(bVar5 & 0x10) >> 4;
  *(ushort *)((uint3)((ushort)PTR_DAT_092736 & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_092736 & 0x3fff) + 0xf0000) & 0xffef | sVar1 << 4;
  if ((sVar1 != 0) &&
     (((*(ushort *)((uint3)((ushort)PTR_DAT_092736 & 0x3fff) + 0xf0000) & 0x200) == 0 ||
      ((bVar5 & 0xf) != 0)))) {
    obd_fault_report_deb(0x69,bVar5,DAT_0f1731,DAT_0f1787,1);
    uVar3 = PSW;
  }
  uVar3 = PSW;
  uVar2 = PSW;
  uVar4 = PSW;
  PSW = uVar4 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar3 = DAT_00fd20;
  uVar4 = PSW;
  uVar2 = DAT_00fd20;
  DAT_00fd20 = uVar2 & 0xfffe | (uVar4 & 0x40) >> 6;
  v_main_rly_odrv_st =
       (byte)*(undefined2 *)((uint3)((ushort)PTR_DAT_092736 & 0x3fff) + 0xf0000) & 0xf;
  return;
}


/* ---- disassembly ----
0a09e2  mov [-r0],r6
0a09e4  calls 0x09ff28
0a09e8  mov r4,0xf860
0a09ec  and r4,#0x2
0a09ee  cmp r4,#0x0
0a09f0  jmpr cc_NE,0x0a0a68
0a09f2  jb 0xfd20.0x5,0x0a0a54
0a09f6  jnb 0xfdaa.0xe,0x0a0a54
0a09fa  jb 0xfd66.0x1,0x0a0a08
0a09fe  mov r4,0xf85e
0a0a02  and r4,#0x2
0a0a04  cmp r4,#0x0
0a0a06  jmpr cc_EQ,0x0a0a54
0a0a08  LAB_0a0a08: movb RL6,#0x10
0a0a0c  mov r4,0xf85e
0a0a10  and r4,#0x2
0a0a12  cmp r4,#0x0
0a0a14  jmpr cc_EQ,0x0a0a6a
0a0a16  mov r4,0xf858
0a0a1a  and r4,#0x2
0a0a1c  cmp r4,#0x0
0a0a1e  jmpr cc_EQ,0x0a0a2e
0a0a20  movb RL6,#0x11
0a0a24  mov r4,#0xfffd
0a0a28  and 0xf858,r4
0a0a2c  jmpr cc_UC,0x0a0a6a
0a0a2e  LAB_0a0a2e: mov r4,0xf85a
0a0a32  and r4,#0x2
0a0a34  cmp r4,#0x0
0a0a36  jmpr cc_NE,0x0a0a42
0a0a38  mov r4,0xf85c
0a0a3c  and r4,#0x2
0a0a3e  cmp r4,#0x0
0a0a40  jmpr cc_EQ,0x0a0a6a
0a0a42  LAB_0a0a42: movb RL6,#0x12
0a0a46  mov r4,#0xfffd
0a0a4a  and 0xf85a,r4
0a0a4e  and 0xf85c,r4
0a0a52  jmpr cc_UC,0x0a0a6a
0a0a54  LAB_0a0a54: mov r4,#0xfffd
0a0a58  and 0xf858,r4
0a0a5c  and 0xf85a,r4
0a0a60  and 0xf85c,r4
0a0a64  movb RL6,#0x0
0a0a66  jmpr cc_UC,0x0a0a6a
0a0a68  LAB_0a0a68: movb RL6,#0x0
0a0a6a  LAB_0a0a6a: movbz r4,RL6
0a0a6c  and r4,#0x10
0a0a70  ashr r4,#0x4
0a0a72  mov r5,0x6736
0a0a76  and r4,#0x1
0a0a78  shl r4,#0x4
0a0a7a  mov r2,[r5]
0a0a7c  and r2,#0xffef
0a0a80  or r2,r4
0a0a82  shr r4,#0x4
0a0a84  mov [r5],r2
0a0a86  cmp r4,#0x0
0a0a88  jmpr cc_EQ,0x0a0aca
0a0a8a  jmpr cc_UC,0x0a0a8c
0a0a8c  LAB_0a0a8c: mov r4,0x6736
0a0a90  mov r5,[r4]
0a0a92  jnb r5.0x9,0x0a0aa8
0a0a96  jmpr cc_UC,0x0a0a98
0a0a98  LAB_0a0a98: movbz r4,RL6
0a0a9a  and r4,#0xf
0a0a9e  cmp r4,#0x0
0a0aa0  jmpr cc_NE,0x0a0aa8
0a0aa2  jmpr cc_UC,0x0a0aa4
0a0aa4  LAB_0a0aa4: movb RL4,#0x0
0a0aa6  jmpr cc_UC,0x0a0ac6
0a0aa8  LAB_0a0aa8: mov r4,#0x1
0a0aaa  mov [-r0],r4
0a0aac  mov r12,#0x69
0a0ab0  movbz r13,RL6
0a0ab2  movbz r14,0x1731
0a0ab6  movbz r15,0x1787
0a0aba  calls 0x0ae28c
0a0abe  add r0,#0x2
0a0ac0  movb RL4,#0x0
0a0ac2  bmov r4.0x0,0xff10.0x6
0a0ac6  LAB_0a0ac6: movbs r4,RL4
0a0ac8  jmpr cc_UC,0x0a0ad6
0a0aca  LAB_0a0aca: mov r4,0x6736
0a0ace  mov r5,[r4]
0a0ad0  shr r5,#0x8
0a0ad2  and r5,#0x1
0a0ad4  mov r4,r5
0a0ad6  LAB_0a0ad6: cmp r4,#0x0
0a0ad8  bmovn 0xff10.0x6,0xff10.0x3
0a0adc  bmov 0xfd20.0x0,0xff10.0x6
0a0ae0  mov r4,0x6736
0a0ae4  mov r5,[r4]
0a0ae6  and r5,#0xf
0a0aea  movb 0xe069,RL5
0a0aee  mov r6,[r0+]
0a0af0  rets
*/

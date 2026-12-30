// io_fpump_odrv_diag_cb @ 0acb7e  (268 bytes)

/* Output-driver diag table 0x91EDA[1]: fuel-pump relay stage diag (0xF858..60 bit 9) -> reports DTC
   0x5D (P0629/P0628/P0627) via 0ae28c */

ushort io_fpump_odrv_diag_cb(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  char cVar4;
  ushort uVar5;
  
  io_fpump_odrv_inh_clr();
  uVar5 = DAT_00f860;
  if ((uVar5 & 0x200) == 0) {
    uVar5 = v_thst_fpump_flags;
    if ((((uVar5 & 0x8000) == 0) && (uVar5 = DAT_00fdaa, (uVar5 & 0x4000) != 0)) &&
       ((uVar5 = v_thst_fpump_flags, (uVar5 & 0x200) != 0 ||
        (uVar5 = DAT_00f85e, (uVar5 & 0x200) != 0)))) {
      uVar5 = 0x10;
      uVar1 = DAT_00f85e;
      if ((uVar1 & 0x200) != 0) {
        uVar1 = DAT_00f858;
        if ((uVar1 & 0x200) == 0) {
          uVar1 = DAT_00f85a;
          if (((uVar1 & 0x200) != 0) || (uVar1 = DAT_00f85c, (uVar1 & 0x200) != 0)) {
            uVar5 = 0x12;
            uVar1 = DAT_00f85a;
            DAT_00f85a = uVar1 & 0xfdff;
            uVar1 = DAT_00f85c;
            DAT_00f85c = uVar1 & 0xfdff;
          }
        }
        else {
          uVar5 = 0x11;
          uVar1 = DAT_00f858;
          DAT_00f858 = uVar1 & 0xfdff;
        }
      }
    }
    else {
      uVar5 = DAT_00f858;
      DAT_00f858 = uVar5 & 0xfdff;
      uVar5 = DAT_00f85a;
      DAT_00f85a = uVar5 & 0xfdff;
      uVar5 = DAT_00f85c;
      DAT_00f85c = uVar5 & 0xfdff;
      uVar5 = 0;
    }
  }
  else {
    uVar5 = 0;
  }
  *(ushort *)((uint3)((ushort)PTR_DAT_0926be & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)((ushort)PTR_DAT_0926be & 0x3fff) + 0xf0000) & 0xffef | (uVar5 >> 4) << 4;
  if (uVar5 >> 4 == 0) {
    uVar5 = *(ushort *)((uint3)((ushort)PTR_DAT_0926be & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)((ushort)PTR_DAT_0926be & 0x3fff) + 0xf0000) & 0x200) == 0) ||
       ((uVar5 & 0xf) != 0)) {
      obd_fault_report_deb(0x5d,uVar5,DAT_0f1722,DAT_0f1778,1);
      uVar5 = PSW;
      cVar4 = (char)((uVar5 & 0x40) >> 6);
    }
    else {
      cVar4 = '\0';
    }
    uVar5 = (ushort)cVar4;
  }
  uVar2 = PSW;
  uVar1 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar1 & 8) >> 3 ^ 1) << 6;
  uVar2 = v_eng_state_flags;
  uVar3 = PSW;
  uVar1 = v_eng_state_flags;
  v_eng_state_flags = uVar1 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  return uVar5;
}


/* ---- disassembly ----
0acb7e  mov [-r0],r9
0acb80  calls 0x0aca68
0acb84  mov r4,0xf860
0acb88  and r4,#0x200
0acb8c  cmp r4,#0x0
0acb8e  jmpr cc_NE,0x0acc10
0acb90  jb 0xfd2e.0xf,0x0acbfc
0acb94  jnb 0xfdaa.0xe,0x0acbfc
0acb98  jb 0xfd2e.0x9,0x0acba8
0acb9c  mov r4,0xf85e
0acba0  and r4,#0x200
0acba4  cmp r4,#0x0
0acba6  jmpr cc_EQ,0x0acbfc
0acba8  LAB_0acba8: mov r9,#0x10
0acbac  mov r4,0xf85e
0acbb0  and r4,#0x200
0acbb4  cmp r4,#0x0
0acbb6  jmpr cc_EQ,0x0acc12
0acbb8  mov r4,0xf858
0acbbc  and r4,#0x200
0acbc0  cmp r4,#0x0
0acbc2  jmpr cc_EQ,0x0acbd2
0acbc4  mov r9,#0x11
0acbc8  mov r4,#0xfdff
0acbcc  and 0xf858,r4
0acbd0  jmpr cc_UC,0x0acc12
0acbd2  LAB_0acbd2: mov r4,0xf85a
0acbd6  and r4,#0x200
0acbda  cmp r4,#0x0
0acbdc  jmpr cc_NE,0x0acbea
0acbde  mov r4,0xf85c
0acbe2  and r4,#0x200
0acbe6  cmp r4,#0x0
0acbe8  jmpr cc_EQ,0x0acc12
0acbea  LAB_0acbea: mov r9,#0x12
0acbee  mov r4,#0xfdff
0acbf2  and 0xf85a,r4
0acbf6  and 0xf85c,r4
0acbfa  jmpr cc_UC,0x0acc12
0acbfc  LAB_0acbfc: mov r4,#0xfdff
0acc00  and 0xf858,r4
0acc04  and 0xf85a,r4
0acc08  and 0xf85c,r4
0acc0c  mov r9,#0x0
0acc0e  jmpr cc_UC,0x0acc12
0acc10  LAB_0acc10: mov r9,#0x0
0acc12  LAB_0acc12: mov r4,#0x10
0acc16  and r4,r9
0acc18  shr r4,#0x4
0acc1a  mov r5,0x66be
0acc1e  and r4,#0x1
0acc20  shl r4,#0x4
0acc22  mov r2,[r5]
0acc24  and r2,#0xffef
0acc28  or r2,r4
0acc2a  shr r4,#0x4
0acc2c  mov [r5],r2
0acc2e  cmp r4,#0x0
0acc30  jmpr cc_EQ,0x0acc70
0acc32  jmpr cc_UC,0x0acc34
0acc34  LAB_0acc34: mov r4,0x66be
0acc38  mov r5,[r4]
0acc3a  jnb r5.0x9,0x0acc4e
0acc3e  jmpr cc_UC,0x0acc40
0acc40  LAB_0acc40: mov r4,#0xf
0acc42  and r4,r9
0acc44  cmp r4,#0x0
0acc46  jmpr cc_NE,0x0acc4e
0acc48  jmpr cc_UC,0x0acc4a
0acc4a  LAB_0acc4a: movb RL4,#0x0
0acc4c  jmpr cc_UC,0x0acc6c
0acc4e  LAB_0acc4e: mov r4,#0x1
0acc50  mov [-r0],r4
0acc52  mov r12,#0x5d
0acc56  mov r13,r9
0acc58  movbz r14,0x1722
0acc5c  movbz r15,0x1778
0acc60  calls 0x0ae28c
0acc64  add r0,#0x2
0acc66  movb RL4,#0x0
0acc68  bmov r4.0x0,0xff10.0x6
0acc6c  LAB_0acc6c: movbs r4,RL4
0acc6e  jmpr cc_UC,0x0acc7c
0acc70  LAB_0acc70: mov r4,0x66be
0acc74  mov r5,[r4]
0acc76  shr r5,#0x8
0acc78  and r5,#0x1
0acc7a  mov r4,r5
0acc7c  LAB_0acc7c: cmp r4,#0x0
0acc7e  bmovn 0xff10.0x6,0xff10.0x3
0acc82  bmov 0xfd30.0x1,0xff10.0x6
0acc86  mov r9,[r0+]
0acc88  rets
*/

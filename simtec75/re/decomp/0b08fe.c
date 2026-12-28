// can_rx_150 @ 0b08fe  (496 bytes)

/* Receives CAN message 0x150, the torque wish of the ESP/traction control: reduction (0xD136),
   increase (0xD13A), rolling counter and checksum; several errors in a row (3 counter, 10 checksum)
   mark it faulty in 0xC77E */

void can_rx_150(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  ushort uVar4;
  
  if ((v_flt_active_50 & 0x10) != 0) {
    return;
  }
  uVar4 = (ushort)(v_can_tx_buf >> 7) << 0xc;
  uVar2 = DAT_00fd30 & 0xefff | uVar4;
  DAT_00d144 = CONCAT11(DAT_00d125,DAT_00d126);
  DAT_00d148 = DAT_00d144 & 0xfff;
  DAT_00fdb2 = (ushort)v_can_tx_buf;
  bVar3 = v_can_tx_buf & 3;
  if (DAT_00c782 == '\x03') {
    DAT_00c782 = 0;
  }
  else {
    DAT_00c782 = DAT_00c782 + 1;
  }
  if (bVar3 == DAT_00c782) {
    if ((DAT_00c784 != 0) && (DAT_00c784 = DAT_00c784 + 1, 9 < DAT_00c784)) {
      DAT_00c784 = 0;
      DAT_00c783 = 0;
    }
  }
  else {
    DAT_00c782 = bVar3;
    if ((v_can_flags & 0x2000) != 0) {
      DAT_00c783 = DAT_00c783 + 1;
      DAT_00c784 = DAT_00c784 + 1;
      if (2 < DAT_00c783) {
        DAT_00c783 = 0;
        DAT_00c784 = 0;
        DAT_00c77e = '\x01';
      }
    }
  }
  uVar1 = DAT_00fd2e & 0xff7f | ((v_can_tx_buf & 0x40) >> 6) << 7 | 0x1e00;
  if (DAT_00c77e == '\0') {
    if (-CONCAT11(DAT_00d127,DAT_00d128) != DAT_00c782 + DAT_00d144) {
      if ((v_can_flags & 0x2000) != 0) {
        DAT_00c785 = DAT_00c785 + 1;
      }
      if (9 < DAT_00c785) {
        DAT_00c77e = '\x02';
        DAT_00c785 = 0;
      }
      goto LAB_0b09f2;
    }
    if (v_can_tx_buf >> 7 != 0) goto LAB_0b09f2;
    DAT_00fdb2 = (ushort)DAT_00d125;
    if ((DAT_00d125 & 0x80) == 0) {
      DAT_00fd2e = uVar1 & 0xe7ff;
      if ((DAT_00d125 & 0x40) == 0) {
        DAT_00fd2e = uVar1 & 0xe3ff;
      }
      else if ((DAT_00d125 & 0x20) == 0) {
        if ((DAT_00d125 & 0x10) != 0) {
          DAT_00fd2e = uVar1 & 0xe3ff;
        }
        goto LAB_0b0a32;
      }
      DAT_00fd2e = DAT_00fd2e & 0xfdff;
      goto LAB_0b0a32;
    }
    DAT_00fd2e = uVar1 & 63999;
    if ((DAT_00d125 & 0x20) != 0) {
      DAT_00fd2e = uVar1 & 0xf1ff;
      goto LAB_0b0a32;
    }
    if ((DAT_00d125 & 0x10) == 0) goto LAB_0b0a32;
  }
  else {
LAB_0b09f2:
    DAT_00fd2e = uVar1 & 0xf1ff;
  }
  DAT_00fd2e = DAT_00fd2e & 0xefff;
LAB_0b0a32:
  if ((DAT_00fd2e & 0x200) == 0) {
    DAT_00d138 = 0x7fff;
  }
  else {
    DAT_00d138 = DAT_00d148 * 8 + -0x1900;
  }
  if ((DAT_00fd2e & 0x400) == 0) {
    DAT_00d136 = 0x7fff;
  }
  else {
    DAT_00d136 = DAT_00d148 * 8 + -0x1900;
  }
  if ((DAT_00fd2e & 0x800) == 0) {
    DAT_00d13c = 0;
  }
  else {
    DAT_00d13c = DAT_00d148 * 8 + -0x1900;
  }
  if ((DAT_00fd2e & 0x1000) == 0) {
    DAT_00d13a = 0;
  }
  else {
    DAT_00d13a = DAT_00d148 * 8 + -0x1900;
  }
  if (((DAT_00fd2e & 0x200) == 0) && ((DAT_00fd2e & 0x400) == 0)) {
    DAT_00fd30 = uVar2 | 1;
  }
  else {
    if ((DAT_00fd30 & 1) != 0) {
      DAT_00d13e = 0x7fff;
      uVar2 = DAT_00fd30 & 0xeffe | uVar4;
    }
    DAT_00fd30 = uVar2;
    if (DAT_00d138 < DAT_00d13e) {
      DAT_00d13e = DAT_00d138;
    }
    if (DAT_00d136 < DAT_00d13e) {
      DAT_00d13e = DAT_00d136;
    }
  }
  DAT_00d134 = CONCAT11(DAT_00d129,DAT_00d12a) >> 2;
  DAT_00d142 = CONCAT11(DAT_00d127,DAT_00d128);
  return;
}


/* ---- disassembly ----
0b08fe  sub r0,#0x2
0b0900  jnb 0xfda8.0x4,0x0b0908
0b0904  jmpa cc_UC,0x0b0aea
0b0908  LAB_0b0908: movbz r12,0xd124
0b090c  mov 0xfdb2,r12
0b0910  bmov 0xfd2e.0x7,0xfdb2.0x6
0b0914  bmov 0xfd30.0xc,0xfdb2.0x7
0b0918  movb RL1,0xd125
0b091c  movb 0xd145,RL1
0b0920  movb RL2,0xd126
0b0924  movb 0xd144,RL2
0b0928  mov r12,0xd144
0b092c  and r12,#0xfff
0b0930  mov 0xd148,r12
0b0934  movbz r13,0xd127
0b0938  shl r13,#0x8
0b093a  movbz r14,0xd128
0b093e  or r13,r14
0b0940  mov 0xd142,r13
0b0944  movbz r14,0xd124
0b0948  mov 0xfdb2,r14
0b094c  movb RL3,0xd124
0b0950  andb RL3,#0x3
0b0952  movb [r0],RL3
0b0954  movb RL4,0xc782
0b0958  cmpb RL4,#0x3
0b095a  jmpr cc_NE,0x0b0962
0b095c  movb 0xc782,0xff1c
0b0960  jmpr cc_UC,0x0b0966
0b0962  LAB_0b0962: subb 0xc782,0xff1e
0b0966  LAB_0b0966: movb RL1,[r0]
0b0968  cmpb RL1,0xc782
0b096c  jmpr cc_NE,0x0b098c
0b096e  movb RL2,0xc784
0b0972  jmpr cc_EQ,0x0b09b2
0b0974  subb 0xc784,0xff1e
0b0978  movb RL2,0xc784
0b097c  cmpb RL2,#0xa
0b0980  jmpr cc_C,0x0b09b2
0b0982  movb 0xc784,0xff1c
0b0986  movb 0xc783,0xff1c
0b098a  jmpr cc_UC,0x0b09b2
0b098c  LAB_0b098c: jnb 0xfd36.0xd,0x0b09ae
0b0990  subb 0xc783,0xff1e
0b0994  subb 0xc784,0xff1e
0b0998  movb RL1,0xc783
0b099c  cmpb RL1,#0x3
0b099e  jmpr cc_C,0x0b09ae
0b09a0  movb 0xc783,0xff1c
0b09a4  movb 0xc784,0xff1c
0b09a8  movb RL1,#0x1
0b09aa  movb 0xc77e,RL1
0b09ae  LAB_0b09ae: movb 0xc782,[r0]
0b09b2  LAB_0b09b2: bset 0xfd2e.0x9
0b09b4  bset 0xfd2e.0xa
0b09b6  bset 0xfd2e.0xb
0b09b8  bset 0xfd2e.0xc
0b09ba  movb RL1,0xc77e
0b09be  jmpr cc_NE,0x0b09f2
0b09c0  movbz r12,0xc782
0b09c4  add r12,0xd144
0b09c8  neg r12
0b09ca  cmp r12,0xd142
0b09ce  jmpr cc_EQ,0x0b09ee
0b09d0  jnb 0xfd36.0xd,0x0b09d8
0b09d4  subb 0xc785,0xff1e
0b09d8  LAB_0b09d8: movb RL1,0xc785
0b09dc  cmpb RL1,#0xa
0b09e0  jmpr cc_C,0x0b09f2
0b09e2  movb RL2,#0x2
0b09e4  movb 0xc77e,RL2
0b09e8  movb 0xc785,0xff1c
0b09ec  jmpr cc_UC,0x0b09f2
0b09ee  LAB_0b09ee: jnb 0xfd30.0xc,0x0b09fa
0b09f2  LAB_0b09f2: bclr 0xfd2e.0x9
0b09f4  bclr 0xfd2e.0xa
0b09f6  bclr 0xfd2e.0xb
0b09f8  jmpr cc_UC,0x0b0a16
0b09fa  LAB_0b09fa: movbz r12,0xd125
0b09fe  mov 0xfdb2,r12
0b0a02  jnb 0xfdb2.0x7,0x0b0a1a
0b0a06  bclr 0xfd2e.0xa
0b0a08  caseD_62: bclr 0xfd2e.0x9
0b0a0a  jnb 0xfdb2.0x5,0x0b0a12
0b0a0e  bclr 0xfd2e.0xb
0b0a10  jmpr cc_UC,0x0b0a32
0b0a12  LAB_0b0a12: jnb 0xfdb2.0x4,0x0b0a32
0b0a16  LAB_0b0a16: bclr 0xfd2e.0xc
0b0a18  caseD_5c: jmpr cc_UC,0x0b0a32
0b0a1a  LAB_0b0a1a: bclr 0xfd2e.0xb
0b0a1c  bclr 0xfd2e.0xc
0b0a1e  jnb 0xfdb2.0x6,0x0b0a2e
0b0a22  jb 0xfdb2.0x5,0x0b0a30
0b0a26  jnb 0xfdb2.0x4,0x0b0a32
0b0a2a  bclr 0xfd2e.0xa
0b0a2c  jmpr cc_UC,0x0b0a32
0b0a2e  LAB_0b0a2e: bclr 0xfd2e.0xa
0b0a30  LAB_0b0a30: bclr 0xfd2e.0x9
0b0a32  LAB_0b0a32: jnb 0xfd2e.0x9,0x0b0a46
0b0a36  mov r12,0xd148
0b0a3a  shl r12,#0x3
0b0a3c  sub r12,#0x1900
0b0a40  mov 0xd138,r12
0b0a44  jmpr cc_UC,0x0b0a4e
0b0a46  LAB_0b0a46: mov r12,#0x7fff
0b0a4a  mov 0xd138,r12
0b0a4e  LAB_0b0a4e: jnb 0xfd2e.0xa,0x0b0a62
0b0a52  mov r12,0xd148
0b0a56  shl r12,#0x3
0b0a58  sub r12,#0x1900
0b0a5c  caseD_60: mov 0xd136,r12
0b0a60  jmpr cc_UC,0x0b0a6a
0b0a62  LAB_0b0a62: mov r12,#0x7fff
0b0a66  mov 0xd136,r12
0b0a6a  LAB_0b0a6a: jnb 0xfd2e.0xb,0x0b0a7e
0b0a6e  caseD_4e: mov r12,0xd148
0b0a72  shl r12,#0x3
0b0a74  sub r12,#0x1900
0b0a78  caseD_48: mov 0xd13c,r12
0b0a7c  jmpr cc_UC,0x0b0a82
0b0a7e  LAB_0b0a7e: mov 0xd13c,0xff1c
0b0a82  caseD_42: jnb 0xfd2e.0xc,0x0b0a96
0b0a86  mov r12,0xd148
0b0a8a  shl r12,#0x3
0b0a8c  caseD_54: sub r12,#0x1900
0b0a90  mov 0xd13a,r12
0b0a94  jmpr cc_UC,0x0b0a9a
0b0a96  LAB_0b0a96: mov 0xd13a,0xff1c
0b0a9a  LAB_0b0a9a: movbz r12,0xd129
0b0a9e  shl r12,#0x8
0b0aa0  movbz r13,0xd12a
0b0aa4  or r12,r13
0b0aa6  shr r12,#0x2
0b0aa8  mov 0xd134,r12
0b0aac  jb 0xfd2e.0x9,0x0b0ab4
0b0ab0  jnb 0xfd2e.0xa,0x0b0ae8
0b0ab4  LAB_0b0ab4: jnb 0xfd30.0x0,0x0b0ac2
0b0ab8  mov r12,#0x7fff
0b0abc  mov 0xd13e,r12
0b0ac0  bclr 0xfd30.0x0
0b0ac2  LAB_0b0ac2: mov r12,0xd13e
0b0ac6  cmp r12,0xd138
0b0aca  jmpr cc_SLE,0x0b0ad4
0b0acc  mov r13,0xd138
0b0ad0  mov 0xd13e,r13
0b0ad4  LAB_0b0ad4: mov r12,0xd13e
0b0ad8  cmp r12,0xd136
0b0adc  jmpr cc_SLE,0x0b0aea
0b0ade  mov r13,0xd136
0b0ae2  mov 0xd13e,r13
0b0ae6  jmpr cc_UC,0x0b0aea
0b0ae8  LAB_0b0ae8: bset 0xfd30.0x0
0b0aea  LAB_0b0aea: add r0,#0x2
0b0aec  rets
*/

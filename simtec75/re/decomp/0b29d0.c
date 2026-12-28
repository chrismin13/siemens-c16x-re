// can_rx_wheel_pulses @ 0b29d0  (528 bytes)

/* Distance of the two rear wheels from CAN2 0x290. Each wheel has two 14-bit counters: left 0xCEF6
   or, if marked bad (bit 15), 0xCEF4; right 0xCEFA or 0xCEF8. Adds the count since the last frame x
   0xC8B4 / 128 to 0xD162 (left) and 0xD164 (right) (0b2b5c, 0b2bd0). Changing to the other counter
   adds nothing. Bit 14 = counter started again: distance set to 0 and 0xFD38.12/.14 on. No good
   counter: 0xFD38.13/.15 on. Left and right were measured, see 0xD162 */

void can_rx_wheel_pulses(void)

{
  short sVar1;
  int iVar2;
  bool bVar3;
  bool bVar4;
  byte bVar5;
  
  bVar5 = DAT_00c7b4;
  if ((v_flt_active_50 & 0x40) == 0) {
    DAT_00c7b4 = 0;
    v_can_rx_flags = v_can_rx_flags & 0x5fff;
    bVar3 = false;
    bVar4 = false;
    if ((DAT_00cef6 & 0x80) == 0) {
      DAT_00d16a = (ushort)DAT_00cef6 * 0x100 + (ushort)DAT_00cef7;
      DAT_00c7b4 = 1;
    }
    else if ((v_can2_rx4 & 0x80) == 0) {
      DAT_00d16a = (ushort)v_can2_rx4 * 0x100 + (ushort)DAT_00cef5;
      DAT_00c7b4 = 2;
    }
    else {
      DAT_00d16a = 0;
      DAT_00d16c = 0;
      v_can_rx_flags = v_can_rx_flags | 0x2000;
    }
    if (((DAT_00c7b4 ^ bVar5) & 3) == 0) {
      if ((DAT_00d16a & 0x4000) == 0) {
        DAT_00c7b6 = 0;
        bVar3 = false;
      }
      else if (DAT_00c7b6 < 2) {
        DAT_00c7b6 = DAT_00c7b6 + 1;
        DAT_00d16a = DAT_00d16a & 0xbfff;
      }
    }
    else {
      bVar3 = true;
      DAT_00d16a = DAT_00d16a | 0x4000;
    }
    if ((DAT_00cefa & 0x80) == 0) {
      DAT_00d16e = (ushort)DAT_00cefa * 0x100 + (ushort)DAT_00cefb;
      DAT_00c7b4 = DAT_00c7b4 | 4;
    }
    else if ((DAT_00cef8 & 0x80) == 0) {
      DAT_00d16e = (ushort)DAT_00cef8 * 0x100 + (ushort)DAT_00cef9;
      DAT_00c7b4 = DAT_00c7b4 | 8;
    }
    else {
      DAT_00d16e = 0;
      DAT_00d170 = 0;
      v_can_rx_flags = v_can_rx_flags | 0x8000;
    }
    if (((DAT_00c7b4 ^ bVar5) & 0xc) == 0) {
      if ((DAT_00d16e & 0x4000) == 0) {
        DAT_00c7b7 = 0;
      }
      else if (DAT_00c7b7 < 2) {
        DAT_00c7b7 = DAT_00c7b7 + 1;
        DAT_00d16e = DAT_00d16e & 0xbfff;
      }
    }
    else {
      bVar4 = true;
      DAT_00d16e = DAT_00d16e | 0x4000;
    }
    if ((DAT_00d16a & 0x4000) == 0) {
      v_drv_misc_flags = v_drv_misc_flags & 0xfff7;
      v_can_rx_flags = v_can_rx_flags & 0xefff;
    }
    else {
      DAT_00d16a = DAT_00d16a & 0xbfff;
      v_drv_misc_flags = v_drv_misc_flags | 8;
      DAT_00d16c = DAT_00d16a;
      if (!bVar3) {
        DAT_00d16a = 0;
        DAT_00d16c = 0;
        v_wheel_dist_a = 0;
        v_can_rx_flags = v_can_rx_flags | 0x1000;
      }
    }
    if (DAT_00d16a < DAT_00d16c) {
      sVar1 = 0x4000 - DAT_00d16c;
    }
    else {
      sVar1 = -DAT_00d16c;
    }
    iVar2 = (uint)(sVar1 + DAT_00d16a) * (uint)v_tyre_dist_scale;
    v_wheel_dist_a = v_wheel_dist_a + ((ushort)iVar2 >> 7 | (short)((uint)iVar2 >> 0x10) << 9);
    DAT_00d16c = DAT_00d16a;
    if ((DAT_00d16e & 0x4000) == 0) {
      v_drv_misc_flags = v_drv_misc_flags & 0xffef;
      v_can_rx_flags = v_can_rx_flags & 0xbfff;
    }
    else {
      DAT_00d16e = DAT_00d16e & 0xbfff;
      v_drv_misc_flags = v_drv_misc_flags | 0x10;
      DAT_00d170 = DAT_00d16e;
      if (!bVar4) {
        DAT_00d16e = 0;
        DAT_00d170 = 0;
        v_wheel_dist_b = 0;
        v_can_rx_flags = v_can_rx_flags | 0x4000;
      }
    }
    if (DAT_00d16e < DAT_00d170) {
      sVar1 = 0x4000 - DAT_00d170;
    }
    else {
      sVar1 = -DAT_00d170;
    }
    iVar2 = (uint)(sVar1 + DAT_00d16e) * (uint)v_tyre_dist_scale;
    v_wheel_dist_b = v_wheel_dist_b + ((ushort)iVar2 >> 7 | (short)((uint)iVar2 >> 0x10) << 9);
    DAT_00d170 = DAT_00d16e;
  }
  return;
}


/* ---- disassembly ----
0b29d0  mov [-r0],r6
0b29d2  jnb 0xfda8.0x6,0x0b29da
0b29d6  jmpa cc_UC,0x0b2bdc
0b29da  LAB_0b29da: movb RL1,0xc7b4
0b29de  movb 0xc7b4,0xff1c
0b29e2  bclr 0xfd38.0xd
0b29e4  bclr 0xfd38.0xf
0b29e6  movb RL2,#0x0
0b29e8  movb RL6,RL2
0b29ea  movb RL3,0xcef6
0b29ee  jnb r3.0x7,0x0b2a1e
0b29f2  movb RL4,0xcef4
0b29f6  jnb r4.0x7,0x0b2a06
0b29fa  mov 0xd16a,0xff1c
0b29fe  mov 0xd16c,0xff1c
0b2a02  bset 0xfd38.0xd
0b2a04  jmpr cc_UC,0x0b2a34
0b2a06  LAB_0b2a06: movbz r12,0xcef4
0b2a0a  shl r12,#0x8
0b2a0c  movbz r13,0xcef5
0b2a10  add r12,r13
0b2a12  mov 0xd16a,r12
0b2a16  movb RL3,#0x2
0b2a18  movb 0xc7b4,RL3
0b2a1c  jmpr cc_UC,0x0b2a34
0b2a1e  LAB_0b2a1e: movbz r12,0xcef6
0b2a22  shl r12,#0x8
0b2a24  movbz r13,0xcef7
0b2a28  add r12,r13
0b2a2a  mov 0xd16a,r12
0b2a2e  movb RL3,#0x1
0b2a30  movb 0xc7b4,RL3
0b2a34  LAB_0b2a34: movbz r12,0xc7b4
0b2a38  movbz r13,RL1
0b2a3a  xor r12,r13
0b2a3c  and r12,#0x3
0b2a3e  jmpr cc_EQ,0x0b2a4c
0b2a40  movb RL2,#0x1
0b2a42  mov r12,#0x4000
0b2a46  or 0xd16a,r12
0b2a4a  jmpr cc_UC,0x0b2a6e
0b2a4c  LAB_0b2a4c: mov r12,0xd16a
0b2a50  jnb r12.0xe,0x0b2a6a
0b2a54  movb RL3,0xc7b6
0b2a58  cmpb RL3,#0x2
0b2a5a  jmpr cc_NC,0x0b2a6e
0b2a5c  subb 0xc7b6,0xff1e
0b2a60  mov r13,#0xbfff
0b2a64  and 0xd16a,r13
0b2a68  jmpr cc_UC,0x0b2a6e
0b2a6a  LAB_0b2a6a: movb 0xc7b6,0xff1c
0b2a6e  LAB_0b2a6e: movb RL3,0xcefa
0b2a72  jnb r3.0x7,0x0b2aa2
0b2a76  movb RL4,0xcef8
0b2a7a  jnb r4.0x7,0x0b2a8a
0b2a7e  mov 0xd16e,0xff1c
0b2a82  mov 0xd170,0xff1c
0b2a86  bset 0xfd38.0xf
0b2a88  jmpr cc_UC,0x0b2ab8
0b2a8a  LAB_0b2a8a: movbz r12,0xcef8
0b2a8e  shl r12,#0x8
0b2a90  movbz r13,0xcef9
0b2a94  add r12,r13
0b2a96  mov 0xd16e,r12
0b2a9a  movb RL3,#0x8
0b2a9c  orb 0xc7b4,RL3
0b2aa0  jmpr cc_UC,0x0b2ab8
0b2aa2  LAB_0b2aa2: movbz r12,0xcefa
0b2aa6  shl r12,#0x8
0b2aa8  movbz r13,0xcefb
0b2aac  add r12,r13
0b2aae  mov 0xd16e,r12
0b2ab2  movb RL3,#0x4
0b2ab4  orb 0xc7b4,RL3
0b2ab8  LAB_0b2ab8: movbz r12,0xc7b4
0b2abc  movbz r13,RL1
0b2abe  xor r12,r13
0b2ac0  and r12,#0xc
0b2ac4  jmpr cc_EQ,0x0b2ad2
0b2ac6  movb RL6,#0x1
0b2ac8  mov r12,#0x4000
0b2acc  or 0xd16e,r12
0b2ad0  jmpr cc_UC,0x0b2af4
0b2ad2  LAB_0b2ad2: mov r12,0xd16e
0b2ad6  jnb r12.0xe,0x0b2af0
0b2ada  movb RL1,0xc7b7
0b2ade  cmpb RL1,#0x2
0b2ae0  jmpr cc_NC,0x0b2af4
0b2ae2  subb 0xc7b7,0xff1e
0b2ae6  mov r13,#0xbfff
0b2aea  and 0xd16e,r13
0b2aee  jmpr cc_UC,0x0b2af4
0b2af0  LAB_0b2af0: movb 0xc7b7,0xff1c
0b2af4  LAB_0b2af4: mov r12,0xd16a
0b2af8  jnb r12.0xe,0x0b2b24
0b2afc  mov r13,#0xbfff
0b2b00  and 0xd16a,r13
0b2b04  bset 0xfd3a.0x3
0b2b06  cmpb RL2,#0x0
0b2b08  jmpr cc_EQ,0x0b2b14
0b2b0a  mov r12,0xd16a
0b2b0e  mov 0xd16c,r12
0b2b12  jmpr cc_UC,0x0b2b28
0b2b14  LAB_0b2b14: mov 0xd16a,0xff1c
0b2b18  mov 0xd16c,0xff1c
0b2b1c  mov 0xd162,0xff1c
0b2b20  bset 0xfd38.0xc
0b2b22  jmpr cc_UC,0x0b2b28
0b2b24  LAB_0b2b24: bclr 0xfd3a.0x3
0b2b26  bclr 0xfd38.0xc
0b2b28  LAB_0b2b28: mov r12,0xd16a
0b2b2c  cmp r12,0xd16c
0b2b30  jmpr cc_C,0x0b2b38
0b2b32  sub r12,0xd16c
0b2b36  jmpr cc_UC,0x0b2b44
0b2b38  LAB_0b2b38: mov r12,#0x4000
0b2b3c  sub r12,0xd16c
0b2b40  add r12,0xd16a
0b2b44  LAB_0b2b44: movbz r14,0xc8b4
0b2b48  mulu r12,r14
0b2b4a  mov r13,0xfe0c
0b2b4e  mov r12,0xfe0e
0b2b52  mov r14,r13
0b2b54  shr r12,#0x7
0b2b56  shr r13,#0x7
0b2b58  shl r14,#0x9
0b2b5a  or r12,r14
0b2b5c  add 0xd162,r12
0b2b60  mov r12,0xd16a
0b2b64  mov 0xd16c,r12
0b2b68  mov r13,0xd16e
0b2b6c  jnb r13.0xe,0x0b2b98
0b2b70  mov r14,#0xbfff
0b2b74  and 0xd16e,r14
0b2b78  bset 0xfd3a.0x4
0b2b7a  cmpb RL6,#0x0
0b2b7c  jmpr cc_EQ,0x0b2b88
0b2b7e  mov r13,0xd16e
0b2b82  mov 0xd170,r13
0b2b86  jmpr cc_UC,0x0b2b9c
0b2b88  LAB_0b2b88: mov 0xd16e,0xff1c
0b2b8c  mov 0xd170,0xff1c
0b2b90  mov 0xd164,0xff1c
0b2b94  bset 0xfd38.0xe
0b2b96  jmpr cc_UC,0x0b2b9c
0b2b98  LAB_0b2b98: bclr 0xfd3a.0x4
0b2b9a  bclr 0xfd38.0xe
0b2b9c  LAB_0b2b9c: mov r12,0xd16e
0b2ba0  cmp r12,0xd170
0b2ba4  jmpr cc_C,0x0b2bac
0b2ba6  sub r12,0xd170
0b2baa  jmpr cc_UC,0x0b2bb8
0b2bac  LAB_0b2bac: mov r12,#0x4000
0b2bb0  sub r12,0xd170
0b2bb4  add r12,0xd16e
0b2bb8  LAB_0b2bb8: movbz r14,0xc8b4
0b2bbc  mulu r12,r14
0b2bbe  mov r13,0xfe0c
0b2bc2  mov r12,0xfe0e
0b2bc6  mov r14,r13
0b2bc8  shr r12,#0x7
0b2bca  shr r13,#0x7
0b2bcc  shl r14,#0x9
0b2bce  or r12,r14
0b2bd0  add 0xd164,r12
0b2bd4  mov r12,0xd16e
0b2bd8  mov 0xd170,r12
0b2bdc  LAB_0b2bdc: mov r6,[r0+]
0b2bde  rets
*/

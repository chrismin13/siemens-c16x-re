// obd_simcond_eval @ 0b1992  (656 bytes)

/* Evaluate OBD-II similar-conditions RPM/load/temp match for record R13 against bucket R14 and
   update MIL-off healing flags & counters */

void obd_simcond_eval(short param_1,ushort param_2,short param_3,undefined2 param_4,
                     char unaff_00000000)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  byte bVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  
  if ((char)param_4 == '\0') {
    uVar2 = param_2 + 7;
    if (((*(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) & 0x14) == 0) &&
       (((ushort)*(byte *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) & 1 << param_3) != 0)) {
      param_3 = param_3 * 0xc;
      if (((*(ushort *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) <=
            *(ushort *)((uint3)(param_3 - 0x964U & 0x3fff) + 0xf0000)) &&
          (((*(ushort *)((uint3)(param_3 - 0x966U & 0x3fff) + 0xf0000) <=
             *(ushort *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000) &&
            (*(byte *)((uint3)(param_2 + 1 & 0x3fff) + 0xf0000) <=
             *(byte *)((uint3)(param_3 - 0x967U & 0x3fff) + 0xf0000))) &&
           (*(byte *)((uint3)(param_3 - 0x968U & 0x3fff) + 0xf0000) <=
            *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000))))) &&
         (uVar1 = v_obd_dc_mil_flags,
         (char)((uVar1 & 2) >> 1) == *(char *)((uint3)(param_2 + 8 & 0x3fff) + 0xf0000))) {
        *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) =
             *(byte *)((uint3)(uVar2 & 0x3fff) + 0xf0000) | 4;
      }
    }
  }
  else if ((unaff_00000000 == '\0') &&
          ((*(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) & 0x10) == 0)) {
    sVar3 = param_3 * 0xc;
    if ((*(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) & 1) == 0) {
      uVar2 = *(ushort *)((uint3)(sVar3 - 0x95eU & 0x3fff) + 0xf0000);
      uVar1 = *(ushort *)((uint3)(sVar3 - 0x960U & 0x3fff) + 0xf0000);
      if (uVar2 < uVar1 || (ushort)(DAT_0f1d12 * 2) <= uVar2 - uVar1) {
        uVar6 = lib_sub_sat_u16(*(undefined2 *)((uint3)(sVar3 - 0x95eU & 0x3fff) + 0xf0000),
                                DAT_0f1d12);
        *(undefined2 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) = uVar6;
        uVar6 = lib_add_sat_u16(*(undefined2 *)((uint3)(sVar3 - 0x960U & 0x3fff) + 0xf0000),
                                DAT_0f1d12);
        *(undefined2 *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000) = uVar6;
      }
      else {
        uVar2 = *(ushort *)((uint3)(sVar3 - 0x95eU & 0x3fff) + 0xf0000);
        uVar1 = *(ushort *)((uint3)(sVar3 - 0x960U & 0x3fff) + 0xf0000);
        *(ushort *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) =
             uVar2 + uVar1 >> 1 | (ushort)CARRY2(uVar2,uVar1) << 0xf;
        *(undefined2 *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000) =
             *(undefined2 *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000);
      }
      if ((ushort)*(byte *)((uint3)((short)&m_mon_ign_opt_data + sVar3 & 0x3fff) + 0xf0000) -
          (ushort)*(byte *)((uint3)(sVar3 - 0x962U & 0x3fff) + 0xf0000) < (ushort)DAT_0f1b4c * 2) {
        *(char *)((uint3)(param_2 + 1 & 0x3fff) + 0xf0000) =
             (char)((ushort)*(byte *)((uint3)((short)&m_mon_ign_opt_data + sVar3 & 0x3fff) + 0xf0000
                                     ) +
                    (ushort)*(byte *)((uint3)(sVar3 - 0x962U & 0x3fff) + 0xf0000) >> 1);
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) =
             *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0xf0000);
      }
      else {
        uVar5 = lib_sub_sat_u8(*(undefined1 *)
                                ((uint3)((short)&m_mon_ign_opt_data + sVar3 & 0x3fff) + 0xf0000),
                               DAT_0f1b4c);
        *(undefined1 *)((uint3)(param_2 + 1 & 0x3fff) + 0xf0000) = uVar5;
        uVar5 = lib_add_sat_u8(*(undefined1 *)((uint3)(sVar3 - 0x962U & 0x3fff) + 0xf0000),
                               DAT_0f1b4c);
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = uVar5;
      }
      uVar2 = v_obd_dc_mil_flags;
      *(char *)((uint3)(param_2 + 8 & 0x3fff) + 0xf0000) = (char)((uVar2 & 2) >> 1);
      *(undefined1 *)((uint3)(param_2 + 6 & 0x3fff) + 0xf0000) = DAT_0f191b;
      *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) | 0x11;
      obd_simcond_confirm_dtc(param_1,param_4);
      *(char *)((uint3)(param_2 + 9 & 0x3fff) + 0xf0000) = (char)(1 << param_3);
    }
    else if ((*(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) & 8) == 0) {
      if ((*(ushort *)
            ((uint3)(*(ushort *)((uint3)(ushort)(param_1 * 10) + 0x9231c) & 0x3fff) + 0xf0000) &
          0x80) != 0) {
        bVar4 = obd_slot_find_by_id(param_1);
        if ((*(ushort *)((int3)&DAT_00c3ee + (uint3)((ushort)bVar4 * 10)) & 0x80) == 0) {
          if ((((*(ushort *)((uint3)(param_2 + 4 & 0x3fff) + 0xf0000) <=
                 *(ushort *)((uint3)(sVar3 - 0x95eU & 0x3fff) + 0xf0000)) &&
               (*(ushort *)((uint3)(sVar3 - 0x960U & 0x3fff) + 0xf0000) <=
                *(ushort *)((uint3)(param_2 + 2 & 0x3fff) + 0xf0000))) &&
              (*(byte *)((uint3)(param_2 + 1 & 0x3fff) + 0xf0000) <=
               *(byte *)((uint3)((short)&m_mon_ign_opt_data + sVar3 & 0x3fff) + 0xf0000))) &&
             ((*(byte *)((uint3)(sVar3 - 0x962U & 0x3fff) + 0xf0000) <=
               *(byte *)((uint3)(param_2 & 0x3fff) + 0xf0000) &&
              (uVar2 = v_obd_dc_mil_flags,
              *(char *)((uint3)(param_2 + 8 & 0x3fff) + 0xf0000) == (char)((uVar2 & 2) >> 1))))) {
            *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) =
                 *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) | 0x12;
            *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) =
                 *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) & 0xfb;
            obd_simcond_confirm_dtc(param_1,param_4);
          }
        }
        else {
          obd_simcond_confirm_dtc(param_1,param_4);
          *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) =
               *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) | 0x10;
        }
      }
    }
    else {
      obd_simcond_confirm_dtc(param_1,param_4);
      *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) =
           *(byte *)((uint3)(param_2 + 7 & 0x3fff) + 0xf0000) | 0x10;
    }
  }
  return;
}


/* ---- disassembly ----
0b1992  mov [-r0],r15
0b1994  mov [-r0],r14
0b1996  mov [-r0],r9
0b1998  mov [-r0],r8
0b199a  mov [-r0],r7
0b199c  mov [-r0],r6
0b199e  mov r7,r12
0b19a0  mov r8,r13
0b19a2  mov r4,r15
0b19a4  cmpb RL4,#0x0
0b19a6  jmpa cc_EQ,0x0b1ba6
0b19aa  movb RL4,[r0+#0xc]
0b19ae  cmpb RL4,#0x0
0b19b0  jmpa cc_NE,0x0b1c16
0b19b4  mov r4,r8
0b19b6  add r4,#0x7
0b19b8  movb RL5,[r4]
0b19ba  andb RL5,#0x10
0b19be  cmpb RL5,#0x0
0b19c0  jmpa cc_NE,0x0b1c16
0b19c4  mov r9,#0xf698
0b19c8  mov r4,r14
0b19ca  shl r4,#0x2
0b19cc  sub r4,r14
0b19ce  shl r4,#0x2
0b19d0  add r9,r4
0b19d2  movb RL4,[r8+#0x7]
0b19d6  movbz r4,RL4
0b19d8  and r4,#0x1
0b19da  cmp r4,#0x0
0b19dc  jmpr cc_EQ,0x0b1ab0
0b19de  movb RL4,[r8+#0x7]
0b19e2  movbz r4,RL4
0b19e4  and r4,#0x8
0b19e8  cmp r4,#0x0
0b19ea  jmpr cc_EQ,0x0b1a02
0b19ec  mov r12,r7
0b19ee  calls 0x0b076e
0b19f2  mov r4,r8
0b19f4  add r4,#0x7
0b19f6  movb RL5,[r4]
0b19f8  orb RL5,#0x10
0b19fc  movb [r4],RL5
0b19fe  jmpa cc_UC,0x0b1c16
0b1a02  LAB_0b1a02: mov r4,r7
0b1a04  shl r4,#0x2
0b1a06  add r4,r7
0b1a08  shl r4,#0x1
0b1a0a  mov r5,[r4+#0x631c]
0b1a0e  mov r4,[r5]
0b1a10  jb r4.0x7,0x0b1a18
0b1a14  jmpa cc_UC,0x0b1c16
0b1a18  LAB_0b1a18: mov r12,r7
0b1a1a  calls 0x0b04e2
0b1a1e  movb RL6,RL4
0b1a20  movbz r4,RL6
0b1a22  mov r5,r4
0b1a24  shl r5,#0x2
0b1a26  add r5,r4
0b1a28  shl r5,#0x1
0b1a2a  mov r4,[r5+#0xc3ee]
0b1a2e  jnb r4.0x7,0x0b1a48
0b1a32  mov r12,r7
0b1a34  calls 0x0b076e
0b1a38  mov r4,r8
0b1a3a  add r4,#0x7
0b1a3c  movb RL5,[r4]
0b1a3e  orb RL5,#0x10
0b1a42  movb [r4],RL5
0b1a44  jmpa cc_UC,0x0b1c16
0b1a48  LAB_0b1a48: mov r4,[r9+#0xa]
0b1a4c  mov r5,[r8+#0x4]
0b1a50  cmp r4,r5
0b1a52  jmpa cc_C,0x0b1c16
0b1a56  mov r4,[r9+#0x8]
0b1a5a  mov r5,[r8+#0x2]
0b1a5e  cmp r4,r5
0b1a60  jmpa cc_UGT,0x0b1c16
0b1a64  movb RL4,[r9+#0x7]
0b1a68  movb RL5,[r8+#0x1]
0b1a6c  cmpb RL4,RL5
0b1a6e  jmpa cc_C,0x0b1c16
0b1a72  movb RL4,[r9+#0x6]
0b1a76  movb RL5,[r8]
0b1a78  cmpb RL4,RL5
0b1a7a  jmpa cc_UGT,0x0b1c16
0b1a7e  movb RL4,[r8+#0x8]
0b1a82  movb RL5,#0x0
0b1a84  bmov r5.0x0,0xfd36.0x1
0b1a88  cmpb RL4,RL5
0b1a8a  jmpa cc_NE,0x0b1c16
0b1a8e  mov r4,r8
0b1a90  add r4,#0x7
0b1a92  movb RL5,[r4]
0b1a94  orb RL5,#0x12
0b1a98  movb [r4],RL5
0b1a9a  mov r4,r8
0b1a9c  add r4,#0x7
0b1a9e  movb RL5,[r4]
0b1aa0  andb RL5,#0xfb
0b1aa4  movb [r4],RL5
0b1aa6  mov r12,r7
0b1aa8  calls 0x0b076e
0b1aac  jmpa cc_UC,0x0b1c16
0b1ab0  LAB_0b1ab0: mov r4,r9
0b1ab2  add r4,#0xa
0b1ab6  mov r5,[r4]
0b1ab8  mov r10,r5
0b1aba  mov r11,#0x0
0b1abc  mov r4,r9
0b1abe  add r4,#0x8
0b1ac2  mov r5,[r4]
0b1ac4  mov r2,r5
0b1ac6  mov r3,#0x0
0b1ac8  sub r10,r2
0b1aca  subc r11,r3
0b1acc  mov r4,0x1d12
0b1ad0  shl r4,#0x1
0b1ad2  mov r5,#0x0
0b1ad4  sub r10,r4
0b1ad6  subc r11,r5
0b1ad8  jmpr cc_NC,0x0b1afc
0b1ada  mov r4,[r9+#0xa]
0b1ade  mov r2,[r9+#0x8]
0b1ae2  add r4,r2
0b1ae4  addc r5,r3
0b1ae6  shr r4,#0x1
0b1ae8  bmov r4.0xf,r5.0x0
0b1aec  shr r5,#0x1
0b1aee  mov r1,r8
0b1af0  add r1,#0x4
0b1af2  mov [r1],r4
0b1af4  mov r4,[r1]
0b1af6  mov [r8+#0x2],r4
0b1afa  jmpr cc_UC,0x0b1b1c
0b1afc  LAB_0b1afc: mov r12,[r9+#0xa]
0b1b00  mov r13,0x1d12
0b1b04  calls 0x09909e
0b1b08  mov [r8+#0x4],r4
0b1b0c  mov r12,[r9+#0x8]
0b1b10  mov r13,0x1d12
0b1b14  calls 0x09854e
0b1b18  mov [r8+#0x2],r4
0b1b1c  LAB_0b1b1c: mov r4,r9
0b1b1e  add r4,#0x7
0b1b20  movb RL5,[r4]
0b1b22  movbz r4,RL5
0b1b24  mov r2,r9
0b1b26  add r2,#0x6
0b1b28  movb RL5,[r2]
0b1b2a  movbz r5,RL5
0b1b2c  sub r4,r5
0b1b2e  movbz r5,0x1b4c
0b1b32  shl r5,#0x1
0b1b34  cmp r4,r5
0b1b36  jmpr cc_NC,0x0b1b52
0b1b38  movb RL4,[r9+#0x7]
0b1b3c  movbz r4,RL4
0b1b3e  movb RL5,[r9+#0x6]
0b1b42  movbz r5,RL5
0b1b44  add r4,r5
0b1b46  shr r4,#0x1
0b1b48  mov r1,r8
0b1b4a  add r1,#0x1
0b1b4c  movb [r1],RL4
0b1b4e  movb [r8],[r1]
0b1b50  jmpr cc_UC,0x0b1b74
0b1b52  LAB_0b1b52: movb RL4,[r9+#0x7]
0b1b56  movbz r12,RL4
0b1b58  movbz r13,0x1b4c
0b1b5c  calls 0x099064
0b1b60  movb [r8+#0x1],RL4
0b1b64  movb RL4,[r9+#0x6]
0b1b68  movbz r12,RL4
0b1b6a  movbz r13,0x1b4c
0b1b6e  calls 0x09853e
0b1b72  movb [r8],RL4
0b1b74  LAB_0b1b74: movb RL4,#0x0
0b1b76  bmov r4.0x0,0xfd36.0x1
0b1b7a  movb [r8+#0x8],RL4
0b1b7e  movb RL4,0x191b
0b1b82  movb [r8+#0x6],RL4
0b1b86  mov r4,r8
0b1b88  add r4,#0x7
0b1b8a  movb RL5,[r4]
0b1b8c  orb RL5,#0x11
0b1b90  movb [r4],RL5
0b1b92  mov r12,r7
0b1b94  calls 0x0b076e
0b1b98  mov r4,[r0+#0x8]
0b1b9c  mov r5,#0x1
0b1b9e  shl r5,r4
0b1ba0  movb [r8+#0x9],RL5
0b1ba4  jmpr cc_UC,0x0b1c16
0b1ba6  LAB_0b1ba6: mov r1,r8
0b1ba8  add r1,#0x7
0b1baa  movb RL4,[r1]
0b1bac  andb RL4,#0x14
0b1bb0  cmpb RL4,#0x0
0b1bb2  jmpr cc_NE,0x0b1c16
0b1bb4  movb RL4,[r8+#0x9]
0b1bb8  movbz r4,RL4
0b1bba  mov r5,[r0+#0x8]
0b1bbe  mov r2,#0x1
0b1bc0  shl r2,r5
0b1bc2  and r4,r2
0b1bc4  cmp r4,#0x0
0b1bc6  jmpr cc_EQ,0x0b1c16
0b1bc8  mov r9,#0xf698
0b1bcc  mov r4,r5
0b1bce  shl r4,#0x2
0b1bd0  sub r4,r5
0b1bd2  shl r4,#0x2
0b1bd4  add r9,r4
0b1bd6  mov r4,[r9+#0x4]
0b1bda  mov r2,[r8+#0x4]
0b1bde  cmp r4,r2
0b1be0  jmpr cc_C,0x0b1c16
0b1be2  mov r4,[r9+#0x2]
0b1be6  mov r2,[r8+#0x2]
0b1bea  cmp r4,r2
0b1bec  jmpr cc_UGT,0x0b1c16
0b1bee  movb RL4,[r9+#0x1]
0b1bf2  movb RL5,[r8+#0x1]
0b1bf6  cmpb RL4,RL5
0b1bf8  jmpr cc_C,0x0b1c16
0b1bfa  movb RL4,[r9]
0b1bfc  movb RL5,[r8]
0b1bfe  cmpb RL4,RL5
0b1c00  jmpr cc_UGT,0x0b1c16
0b1c02  movb RL4,[r8+#0x8]
0b1c06  movb RL5,#0x0
0b1c08  bmov r5.0x0,0xfd36.0x1
0b1c0c  cmpb RL5,RL4
0b1c0e  jmpr cc_NE,0x0b1c16
0b1c10  movb RL4,[r1]
0b1c12  orb RL4,#0x4
0b1c14  movb [r1],RL4
0b1c16  LAB_0b1c16: mov r6,[r0+]
0b1c18  mov r7,[r0+]
0b1c1a  mov r8,[r0+]
0b1c1c  mov r9,[r0+]
0b1c1e  add r0,#0x4
0b1c20  rets
*/

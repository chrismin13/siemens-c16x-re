// lam_htr1_diag_cb @ 0c6dfe  (328 bytes)

/* Upstream O2 heater 1 electrical/smart-driver diagnostic (table ref 0x91EFA); checks
   0xF860.0/0xF858.0, reports DTC 0x68 via 0ae28c */

ushort lam_htr1_diag_cb(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  char cVar5;
  ushort uVar6;
  ushort uVar7;
  
  uVar6 = DAT_00f860;
  if ((uVar6 & 1) == 0) {
    uVar6 = DAT_00f858;
    if ((uVar6 & 1) == 0) {
      uVar7 = v_lam_flags_b;
      v_lam_flags_b = uVar7 | 8;
    }
    else {
      sVar1 = v_lam_htr1_state;
      if (((sVar1 == 1) || (sVar1 == 2)) && (uVar7 = DAT_00d25c, uVar7 < DAT_0f1fa8)) {
        uVar7 = v_lam_flags_b;
        v_lam_flags_b = uVar7 & 0xfff7;
      }
      else {
        uVar7 = v_lam_flags_b;
        v_lam_flags_b = uVar7 | 8;
      }
    }
    uVar7 = v_sens_pwr_flags;
    if ((((uVar7 & 2) == 0) || (bVar2 = v_lam_htr1_pct, bVar2 < DAT_0f1d9b)) ||
       ((DAT_0f1d9a < bVar2 || (uVar7 = v_lam_flags_b, (uVar7 & 0x100) != 0)))) {
      uVar6 = DAT_00f858;
      DAT_00f858 = uVar6 & 0xfffe;
      uVar6 = DAT_00f85a;
      DAT_00f85a = uVar6 & 0xfffe;
      uVar6 = DAT_00f85c;
      DAT_00f85c = uVar6 & 0xfffe;
      uVar7 = 0;
    }
    else {
      uVar7 = v_lam_flags_b;
      if (((uVar7 & 1) == 0) &&
         ((uVar7 = v_eng_state_flags, (uVar7 & 0x8000) == 0 ||
          (uVar7 = v_lam_flags_b, (uVar7 & 8) == 0)))) {
        uVar6 = DAT_00f858;
        DAT_00f858 = uVar6 & 0xfffe;
        uVar6 = DAT_00f85a;
        DAT_00f85a = uVar6 & 0xfffe;
        uVar6 = DAT_00f85c;
        DAT_00f85c = uVar6 & 0xfffe;
        uVar7 = 0;
      }
      else {
        uVar7 = 0x10;
        uVar3 = DAT_00f85e;
        if ((uVar3 & 1) != 0) {
          if ((uVar6 & 1) == 0) {
            uVar6 = DAT_00f85a;
            if ((uVar6 & 1) == 0) {
              uVar7 = 0x14;
              uVar6 = DAT_00f85c;
              DAT_00f85c = uVar6 & 0xfffe;
            }
            else {
              uVar7 = 0x12;
              uVar6 = DAT_00f85a;
              DAT_00f85a = uVar6 & 0xfffe;
            }
          }
          else {
            uVar7 = 0x11;
            uVar6 = DAT_00f858;
            DAT_00f858 = uVar6 & 0xfffe;
          }
        }
      }
    }
  }
  else {
    uVar7 = 0;
    uVar6 = v_lam_flags_b;
    v_lam_flags_b = uVar6 & 0xfff7;
  }
  *(ushort *)((uint3)(DAT_09272c & 0x3fff) + 0xf0000) =
       *(ushort *)((uint3)(DAT_09272c & 0x3fff) + 0xf0000) & 0xffef | (uVar7 >> 4) << 4;
  if (uVar7 >> 4 == 0) {
    uVar6 = *(ushort *)((uint3)(DAT_09272c & 0x3fff) + 0xf0000) >> 8 & 1;
  }
  else {
    if (((*(ushort *)((uint3)(DAT_09272c & 0x3fff) + 0xf0000) & 0x200) == 0) || ((uVar7 & 0xf) != 0)
       ) {
      obd_fault_report_deb(0x68,uVar7,DAT_0f172b,DAT_0f1781,1);
      uVar6 = PSW;
      cVar5 = (char)((uVar6 & 0x40) >> 6);
    }
    else {
      cVar5 = '\0';
    }
    uVar6 = (ushort)cVar5;
  }
  uVar4 = PSW;
  uVar7 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar7 & 8) >> 3 ^ 1) << 6;
  uVar4 = v_ign_coil_fault_flags;
  uVar3 = PSW;
  uVar7 = v_ign_coil_fault_flags;
  v_ign_coil_fault_flags = uVar7 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  return uVar6;
}


/* ---- disassembly ----
0c6dfe  mov [-r0],r9
0c6e00  mov [-r0],r6
0c6e02  mov r4,0xf860
0c6e06  and r4,#0x1
0c6e08  cmp r4,#0x0
0c6e0a  jmpr cc_NE,0x0c6ec8
0c6e0c  mov r6,0xf858
0c6e10  and r6,#0x1
0c6e12  cmp r6,#0x0
0c6e14  jmpr cc_NE,0x0c6e1a
0c6e16  bset 0xfd4c.0x3
0c6e18  jmpr cc_UC,0x0c6e36
0c6e1a  LAB_0c6e1a: mov r4,0xd03a
0c6e1e  cmp r4,#0x1
0c6e20  jmpr cc_EQ,0x0c6e26
0c6e22  cmp r4,#0x2
0c6e24  jmpr cc_NE,0x0c6e30
0c6e26  LAB_0c6e26: mov r4,0xd25c
0c6e2a  cmp r4,0x1fa8
0c6e2e  jmpr cc_C,0x0c6e34
0c6e30  LAB_0c6e30: bset 0xfd4c.0x3
0c6e32  jmpr cc_UC,0x0c6e36
0c6e34  LAB_0c6e34: bclr 0xfd4c.0x3
0c6e36  LAB_0c6e36: jnb 0xfd86.0x1,0x0c6eb4
0c6e3a  movb RL4,0xd03c
0c6e3e  cmpb RL4,0x1d9b
0c6e42  jmpr cc_C,0x0c6eb4
0c6e44  cmpb RL4,0x1d9a
0c6e48  jmpr cc_UGT,0x0c6eb4
0c6e4a  jb 0xfd4c.0x8,0x0c6eb4
0c6e4e  jb 0xfd4c.0x0,0x0c6e5a
0c6e52  jnb 0xfd30.0xf,0x0c6ea0
0c6e56  jnb 0xfd4c.0x3,0x0c6ea0
0c6e5a  LAB_0c6e5a: mov r9,#0x10
0c6e5e  mov r4,0xf85e
0c6e62  and r4,#0x1
0c6e64  cmp r4,#0x0
0c6e66  jmpr cc_EQ,0x0c6ecc
0c6e68  cmp r6,#0x0
0c6e6a  jmpr cc_EQ,0x0c6e7a
0c6e6c  mov r9,#0x11
0c6e70  mov r4,#0xfffe
0c6e74  and 0xf858,r4
0c6e78  jmpr cc_UC,0x0c6ecc
0c6e7a  LAB_0c6e7a: mov r4,0xf85a
0c6e7e  and r4,#0x1
0c6e80  cmp r4,#0x0
0c6e82  jmpr cc_EQ,0x0c6e92
0c6e84  mov r9,#0x12
0c6e88  mov r4,#0xfffe
0c6e8c  and 0xf85a,r4
0c6e90  jmpr cc_UC,0x0c6ecc
0c6e92  LAB_0c6e92: mov r9,#0x14
0c6e96  mov r4,#0xfffe
0c6e9a  and 0xf85c,r4
0c6e9e  jmpr cc_UC,0x0c6ecc
0c6ea0  LAB_0c6ea0: mov r4,#0xfffe
0c6ea4  and 0xf858,r4
0c6ea8  and 0xf85a,r4
0c6eac  and 0xf85c,r4
0c6eb0  mov r9,#0x0
0c6eb2  jmpr cc_UC,0x0c6ecc
0c6eb4  LAB_0c6eb4: mov r4,#0xfffe
0c6eb8  and 0xf858,r4
0c6ebc  and 0xf85a,r4
0c6ec0  and 0xf85c,r4
0c6ec4  mov r9,#0x0
0c6ec6  jmpr cc_UC,0x0c6ecc
0c6ec8  LAB_0c6ec8: mov r9,#0x0
0c6eca  bclr 0xfd4c.0x3
0c6ecc  LAB_0c6ecc: mov r4,#0x10
0c6ed0  and r4,r9
0c6ed2  shr r4,#0x4
0c6ed4  mov r5,0x672c
0c6ed8  and r4,#0x1
0c6eda  shl r4,#0x4
0c6edc  mov r2,[r5]
0c6ede  and r2,#0xffef
0c6ee2  or r2,r4
0c6ee4  shr r4,#0x4
0c6ee6  mov [r5],r2
0c6ee8  cmp r4,#0x0
0c6eea  jmpr cc_EQ,0x0c6f2a
0c6eec  jmpr cc_UC,0x0c6eee
0c6eee  LAB_0c6eee: mov r4,0x672c
0c6ef2  mov r5,[r4]
0c6ef4  jnb r5.0x9,0x0c6f08
0c6ef8  jmpr cc_UC,0x0c6efa
0c6efa  LAB_0c6efa: mov r4,#0xf
0c6efc  and r4,r9
0c6efe  cmp r4,#0x0
0c6f00  jmpr cc_NE,0x0c6f08
0c6f02  jmpr cc_UC,0x0c6f04
0c6f04  LAB_0c6f04: movb RL4,#0x0
0c6f06  jmpr cc_UC,0x0c6f26
0c6f08  LAB_0c6f08: mov r4,#0x1
0c6f0a  mov [-r0],r4
0c6f0c  mov r12,#0x68
0c6f10  mov r13,r9
0c6f12  movbz r14,0x172b
0c6f16  movbz r15,0x1781
0c6f1a  calls 0x0ae28c
0c6f1e  add r0,#0x2
0c6f20  movb RL4,#0x0
0c6f22  bmov r4.0x0,0xff10.0x6
0c6f26  LAB_0c6f26: movbs r4,RL4
0c6f28  jmpr cc_UC,0x0c6f36
0c6f2a  LAB_0c6f2a: mov r4,0x672c
0c6f2e  mov r5,[r4]
0c6f30  shr r5,#0x8
0c6f32  and r5,#0x1
0c6f34  mov r4,r5
0c6f36  LAB_0c6f36: cmp r4,#0x0
0c6f38  bmovn 0xff10.0x6,0xff10.0x3
0c6f3c  bmov 0xfdf6.0xa,0xff10.0x6
0c6f40  mov r6,[r0+]
0c6f42  mov r9,[r0+]
0c6f44  rets
*/

// lam_o2_front_overrun_diag @ 0db956  (196 bytes)

/* 100 ms (via 0c4a30): upstream O2 sensor overrun-fuel-cut lean-drop plausibility check (0xFD30.13)
   reporting DTC 0x48 via 0ae28c */

void lam_o2_front_overrun_diag(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar5 = 0;
  sVar1 = v_lam_bank_ptr;
  uVar2 = v_o2_vss_flags;
  if ((((((uVar2 & 0x200) == 0) && (uVar2 = v_lam_sw_flags, (uVar2 & 0x100) != 0)) &&
       (uVar2 = v_lam_flags_a, (uVar2 & 8) == 0)) &&
      ((sVar3 = v_lam_htr1_state, sVar3 == 4 && (uVar2 = v_eng_state_flags, (uVar2 & 0x2000) != 0)))
      ) && ((uVar2 = v_lam_cat_o2_dfco_int, DAT_0f1b82 < uVar2 && (uVar2 < DAT_0f1b78)))) {
    if (DAT_0f21c8 < *(ushort *)((uint3)(sVar1 + 0x84U & 0x3fff) + 0xf0000)) {
      uVar5 = 0x18;
    }
    else {
      uVar5 = 0x10;
    }
  }
  uVar2 = v_lam_flags_a;
  if ((uVar2 & 8) == 0) {
    *(ushort *)((uint3)((ushort)PTR_DAT_0925ec & 0x3fff) + 0xf0000) =
         *(ushort *)((uint3)((ushort)PTR_DAT_0925ec & 0x3fff) + 0xf0000) & 0xffef |
         (uVar5 >> 4) << 4;
    if ((uVar5 >> 4 != 0) &&
       (((*(ushort *)((uint3)((ushort)PTR_DAT_0925ec & 0x3fff) + 0xf0000) & 0x200) == 0 ||
        ((uVar5 & 0xf) != 0)))) {
      obd_fault_report_deb(0x48,uVar5,DAT_0f1756,DAT_0f17ac,1);
      uVar4 = PSW;
    }
    uVar4 = PSW;
    uVar2 = PSW;
    uVar5 = PSW;
    PSW = uVar5 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
    uVar4 = DAT_00fdf8;
    uVar5 = PSW;
    uVar2 = DAT_00fdf8;
    DAT_00fdf8 = uVar2 & 0xffbf | uVar5 & 0x40;
  }
  return;
}


/* ---- disassembly ----
0db956  mov [-r0],r9
0db958  mov [-r0],r8
0db95a  mov r8,#0x0
0db95c  mov r9,0xd008
0db960  jb 0xfd8a.0x9,0x0db99c
0db964  jnb 0xfdb2.0x8,0x0db99c
0db968  jb 0xfd4a.0x3,0x0db99c
0db96c  mov r4,0xd03a
0db970  cmp r4,#0x4
0db972  jmpr cc_NE,0x0db99c
0db974  jnb 0xfd30.0xd,0x0db99c
0db978  mov r5,0xd034
0db97c  cmp r5,0x1b82
0db980  jmpr cc_ULE,0x0db99c
0db982  cmp r5,0x1b78
0db986  jmpr cc_NC,0x0db99c
0db988  mov r2,[r9+#0x84]
0db98c  cmp r2,0x21c8
0db990  jmpr cc_UGT,0x0db998
0db992  mov r8,#0x10
0db996  jmpr cc_UC,0x0db99c
0db998  LAB_0db998: mov r8,#0x18
0db99c  LAB_0db99c: jb 0xfd4a.0x3,0x0dba14
0db9a0  mov r4,#0x10
0db9a4  and r4,r8
0db9a6  shr r4,#0x4
0db9a8  mov r5,0x65ec
0db9ac  and r4,#0x1
0db9ae  shl r4,#0x4
0db9b0  mov r2,[r5]
0db9b2  and r2,#0xffef
0db9b6  or r2,r4
0db9b8  shr r4,#0x4
0db9ba  mov [r5],r2
0db9bc  cmp r4,#0x0
0db9be  jmpr cc_EQ,0x0db9fe
0db9c0  jmpr cc_UC,0x0db9c2
0db9c2  LAB_0db9c2: mov r4,0x65ec
0db9c6  mov r5,[r4]
0db9c8  jnb r5.0x9,0x0db9dc
0db9cc  jmpr cc_UC,0x0db9ce
0db9ce  LAB_0db9ce: mov r4,#0xf
0db9d0  and r4,r8
0db9d2  cmp r4,#0x0
0db9d4  jmpr cc_NE,0x0db9dc
0db9d6  jmpr cc_UC,0x0db9d8
0db9d8  LAB_0db9d8: movb RL4,#0x0
0db9da  jmpr cc_UC,0x0db9fa
0db9dc  LAB_0db9dc: mov r4,#0x1
0db9de  mov [-r0],r4
0db9e0  mov r12,#0x48
0db9e4  mov r13,r8
0db9e6  movbz r14,0x1756
0db9ea  movbz r15,0x17ac
0db9ee  calls 0x0ae28c
0db9f2  add r0,#0x2
0db9f4  movb RL4,#0x0
0db9f6  bmov r4.0x0,0xff10.0x6
0db9fa  LAB_0db9fa: movbs r4,RL4
0db9fc  jmpr cc_UC,0x0dba0a
0db9fe  LAB_0db9fe: mov r4,0x65ec
0dba02  mov r5,[r4]
0dba04  shr r5,#0x8
0dba06  and r5,#0x1
0dba08  mov r4,r5
0dba0a  LAB_0dba0a: cmp r4,#0x0
0dba0c  bmovn 0xff10.0x6,0xff10.0x3
0dba10  bmov 0xfdf8.0x6,0xff10.0x6
0dba14  LAB_0dba14: mov r8,[r0+]
0dba16  mov r9,[r0+]
0dba18  rets
*/

// lam_o2_dn_ready_task @ 0c6788  (108 bytes)

/* Task 0x41 (100 ms Q2 via timer 8 0c67f4): evaluates downstream O2 voltage/heater-state
   (0xCF52==4)/exh-temp readiness -> sets 0xFDB0.0 & 0xCEDE.0 */

void lam_o2_dn_ready_task(void)

{
  ushort uVar1;
  short sVar2;
  undefined2 uVar3;
  ushort uVar4;
  
  uVar1 = v_eng_state_flags;
  if (((uVar1 & 0x100) == 0) &&
     ((uVar1 = v_eng_state_flags, (uVar1 & 0x2000) == 0 ||
      (uVar1 = v_lam_cat_o2_dfco_int, uVar1 < DAT_0f1b86)))) {
    uVar1 = DAT_00fd74;
    if (((uVar1 & 2) == 0) && (uVar1 = v_lam_flags_a, (uVar1 & 0x800) != 0)) {
      uVar1 = v_lam_o2_flags;
      v_lam_o2_flags = uVar1 & 0xfffe;
      uVar1 = DAT_00cede;
      DAT_00cede = uVar1 & 0xfffe;
    }
    else {
      uVar1 = DAT_00cede;
      if (((uVar1 & 1) == 0) &&
         ((((uVar1 = DAT_00cee0, DAT_0f2198 < uVar1 || (uVar1 < DAT_0f2194)) &&
           (sVar2 = v_lam_htr2_state, sVar2 == 4)) || (uVar1 = DAT_00d262, DAT_0f1fc2 < uVar1)))) {
        uVar1 = v_lam_o2_flags;
        v_lam_o2_flags = uVar1 | 1;
        uVar1 = DAT_00cede;
        DAT_00cede = uVar1 | 1;
      }
    }
  }
  else {
    uVar1 = v_lam_o2_flags;
    v_lam_o2_flags = uVar1 & 0xfffe;
    uVar1 = DAT_00cede;
    DAT_00cede = uVar1 & 0xfffe;
  }
  uVar3 = v_lam_flags_a;
  uVar4 = DAT_00fd74;
  uVar1 = v_lam_flags_a;
  v_lam_flags_a = uVar1 & 0xf7ff | ((uVar4 & 2) >> 1) << 0xb;
  return;
}


/* ---- disassembly ----
0c6788  jb 0xfd30.0x8,0x0c679a
0c678c  jnb 0xfd30.0xd,0x0c67a6
0c6790  mov r4,0xd034
0c6794  cmp r4,0x1b86
0c6798  jmpr cc_C,0x0c67a6
0c679a  LAB_0c679a: bclr 0xfdb0.0x0
0c679c  mov r4,#0xfffe
0c67a0  and 0xcede,r4
0c67a4  jmpr cc_UC,0x0c67ee
0c67a6  LAB_0c67a6: jb 0xfd74.0x1,0x0c67ba
0c67aa  jnb 0xfd4a.0xb,0x0c67ba
0c67ae  bclr 0xfdb0.0x0
0c67b0  mov r4,#0xfffe
0c67b4  and 0xcede,r4
0c67b8  jmpr cc_UC,0x0c67ee
0c67ba  LAB_0c67ba: mov r4,0xcede
0c67be  and r4,#0x1
0c67c0  cmp r4,#0x0
0c67c2  jmpr cc_NE,0x0c67ee
0c67c4  mov r4,0xcee0
0c67c8  cmp r4,0x2198
0c67cc  jmpr cc_UGT,0x0c67d4
0c67ce  cmp r4,0x2194
0c67d2  jmpr cc_NC,0x0c67dc
0c67d4  LAB_0c67d4: mov r4,0xcf52
0c67d8  cmp r4,#0x4
0c67da  jmpr cc_EQ,0x0c67e6
0c67dc  LAB_0c67dc: mov r4,0xd262
0c67e0  cmp r4,0x1fc2
0c67e4  jmpr cc_ULE,0x0c67ee
0c67e6  LAB_0c67e6: bset 0xfdb0.0x0
0c67e8  mov r4,#0x1
0c67ea  or 0xcede,r4
0c67ee  LAB_0c67ee: bmov 0xfd4a.0xb,0xfd74.0x1
0c67f2  rets
*/

// diag_hist_slots_clear_all @ 09fc34  (76 bytes)

/* Helper (09f34a): zeroes all four 29-byte NVM history slots (0xC207..0xC27A), resets 0xC2AE=0 &
   valid bits, and updates 0xFDF2.2 from distance 0xC2B8:A>=400 */

undefined4 diag_hist_slots_clear_all(void)

{
  short sVar1;
  ushort uVar2;
  short sVar3;
  ushort uVar4;
  byte bVar5;
  
  v_nvm_hist_sm_state = 0;
  uVar2 = v_diag_hist_flags;
  v_diag_hist_flags = uVar2 & 0x7fff;
  uVar2 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar2 & 0xfffe;
  uVar2 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar2 & 0xfffd;
  uVar2 = v_sys_cfg_flags;
  v_sys_cfg_flags = uVar2 & 0xfffb;
  bVar5 = 0;
  do {
    (&v_nvm_hist_slot0)[bVar5] = 0;
    (&v_nvm_hist_slot1)[bVar5] = 0;
    (&v_nvm_hist_slot2)[bVar5] = 0;
    (&v_nvm_hist_slot3)[bVar5] = 0;
    bVar5 = bVar5 + 1;
  } while (bVar5 < 0x1d);
  uVar2 = v_odo_total_lo;
  sVar3 = v_odo_total_hi;
  sVar1 = sVar3 - (ushort)(uVar2 < 400);
  if (sVar1 == 0 && uVar2 - 400 == 0 || sVar3 == 0 && uVar2 < 400) {
    uVar4 = v_diag_hist_flags;
    v_diag_hist_flags = uVar4 & 0xfffb;
  }
  else {
    uVar4 = v_diag_hist_flags;
    v_diag_hist_flags = uVar4 | 4;
  }
  return CONCAT22(sVar1,uVar2 - 400);
}


/* ---- disassembly ----
09fc34  mov [-r0],r6
09fc36  mov 0xc2ae,0xff1c
09fc3a  bclr 0xfdf2.0xf
09fc3c  bclr 0xfdf4.0x0
09fc3e  bclr 0xfdf4.0x1
09fc40  bclr 0xfdf4.0x2
09fc42  movb RL6,#0x0
09fc44  LAB_09fc44: movb RL4,#0x0
09fc46  movbz r5,RL6
09fc48  movb [r5+#0xc207],RL4
09fc4c  movbz r5,RL6
09fc4e  movb [r5+#0xc224],RL4
09fc52  movbz r5,RL6
09fc54  movb [r5+#0xc241],RL4
09fc58  movbz r5,RL6
09fc5a  movb [r5+#0xc25e],RL4
09fc5e  addb RL6,#0x1
09fc60  cmpb RL6,#0x1d
09fc64  jmpr cc_C,0x09fc44
09fc66  mov r4,0xc2b8
09fc6a  mov r5,0xc2ba
09fc6e  sub r4,#0x190
09fc72  subc r5,#0x0
09fc74  jmpr cc_ULE,0x09fc7a
09fc76  bset 0xfdf2.0x2
09fc78  jmpr cc_UC,0x09fc7c
09fc7a  LAB_09fc7a: bclr 0xfdf2.0x2
09fc7c  LAB_09fc7c: mov r6,[r0+]
09fc7e  rets
*/

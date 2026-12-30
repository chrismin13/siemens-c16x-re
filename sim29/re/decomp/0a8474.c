// cool_fan_hot_ect_1s @ 0a8474  (116 bytes)

/* 1 s round-robin (0d394c slot 2): decrements fault-retry hold 0xE0DA; evaluates high-ECT flags
   0xFD26.4 (running >114.75 C) and 0xFD26.5 (off >114.75 C) with 5.25 C hyst (0xF1F40/5D/41) */

void cool_fan_hot_ect_1s(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  ushort uVar4;
  byte bVar5;
  
  bVar2 = v_fan_diag_stat;
  if ((bVar2 & 2) == 0) {
    cVar1 = DAT_00e0da;
    if (cVar1 != '\0') {
      DAT_00e0da = cVar1 + -1;
    }
  }
  else {
    DAT_00e0da = DAT_0f1e52;
  }
  uVar4 = DAT_00fdaa;
  if ((uVar4 & 0x4000) == 0) {
    uVar4 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar4 & 0xffef;
    uVar4 = v_fan_flags_fd26;
    if (((uVar4 & 8) == 0) || (bVar2 = v_ect, c_fan_ect_hot_off < bVar2)) {
      uVar4 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar4 | 0x20;
    }
    bVar5 = lib_sub_sat_u8(c_fan_ect_hot_off,DAT_0f1f41);
    bVar2 = v_ect;
    bVar3 = v_ect;
    if (bVar5 != bVar3 && bVar2 <= bVar5) {
      uVar4 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar4 & 0xffdf;
    }
  }
  else {
    uVar4 = v_fan_flags_fd26;
    v_fan_flags_fd26 = uVar4 & 0xffdf;
    bVar2 = v_ect;
    if (c_fan_ect_hot_run < bVar2) {
      uVar4 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar4 | 0x10;
      return;
    }
    bVar5 = lib_sub_sat_u8(c_fan_ect_hot_run,DAT_0f1f41);
    bVar2 = v_ect;
    bVar3 = v_ect;
    if (bVar5 != bVar3 && bVar2 <= bVar5) {
      uVar4 = v_fan_flags_fd26;
      v_fan_flags_fd26 = uVar4 & 0xffef;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0a8474  movbz r4,0xe0e1
0a8478  and r4,#0x2
0a847a  cmp r4,#0x0
0a847c  jmpr cc_EQ,0x0a8488
0a847e  movb RL4,0x1e52
0a8482  movb 0xe0da,RL4
0a8486  jmpr cc_UC,0x0a8496
0a8488  LAB_0a8488: movb RL4,0xe0da
0a848c  cmpb RL4,#0x0
0a848e  jmpr cc_EQ,0x0a8496
0a8490  subb RL4,#0x1
0a8492  movb 0xe0da,RL4
0a8496  LAB_0a8496: jnb 0xfdaa.0xe,0x0a84c0
0a849a  bclr 0xfd26.0x5
0a849c  movb RL4,0xe30e
0a84a0  cmpb RL4,0x1f40
0a84a4  jmpr cc_ULE,0x0a84aa
0a84a6  bset 0xfd26.0x4
0a84a8  rets
0a84aa  LAB_0a84aa: movbz r12,0x1f40
0a84ae  movbz r13,0x1f41
0a84b2  calls 0x099064
0a84b6  cmpb RL4,0xe30e
0a84ba  jmpr cc_ULE,0x0a84e6
0a84bc  bclr 0xfd26.0x4
0a84be  rets
0a84c0  LAB_0a84c0: bclr 0xfd26.0x4
0a84c2  jnb 0xfd26.0x3,0x0a84d0
0a84c6  movb RL4,0xe30e
0a84ca  cmpb RL4,0x1f5d
0a84ce  jmpr cc_ULE,0x0a84d2
0a84d0  LAB_0a84d0: bset 0xfd26.0x5
0a84d2  LAB_0a84d2: movbz r12,0x1f5d
0a84d6  movbz r13,0x1f41
0a84da  calls 0x099064
0a84de  cmpb RL4,0xe30e
0a84e2  jmpr cc_ULE,0x0a84e6
0a84e4  bclr 0xfd26.0x5
0a84e6  LAB_0a84e6: rets
*/

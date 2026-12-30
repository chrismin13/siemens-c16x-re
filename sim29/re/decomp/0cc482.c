// sys_task_1a_misf_blank_50ms @ 0cc482  (122 bytes)

/* Task 0x1A (50 ms): rising-edge detects 0xFD14.15, 0xFD30.15, 0xFD30.10 to load transient misfire
   blanking timer 0xE285 (0xF194E/6B/59) and set 0xFD56.12 */

void sys_task_1a_misf_blank_50ms(void)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 uVar4;
  ushort uVar5;
  
  uVar3 = v_mon_enable_flags;
  if (((uVar3 & 2) == 0) && (uVar3 = v_tq_revlim_ac_flags, (uVar3 & 0x8000) != 0)) {
    bVar1 = v_misf_blank_tmr;
    bVar2 = v_misf_blank_tmr;
    if (DAT_0f194e != bVar2 && bVar1 <= DAT_0f194e) {
      v_misf_blank_tmr = DAT_0f194e;
    }
    uVar3 = v_misf_flags_b;
    v_misf_flags_b = uVar3 | 0x1000;
  }
  else {
    uVar3 = v_mon_enable_flags;
    if (((uVar3 & 4) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x8000) != 0)) {
      bVar1 = v_misf_blank_tmr;
      bVar2 = v_misf_blank_tmr;
      if (DAT_0f196b != bVar2 && bVar1 <= DAT_0f196b) {
        v_misf_blank_tmr = DAT_0f196b;
      }
      uVar3 = v_misf_flags_b;
      v_misf_flags_b = uVar3 | 0x1000;
    }
    else {
      uVar3 = v_mon_enable_flags;
      if (((uVar3 & 8) == 0) && (uVar3 = v_eng_state_flags, (uVar3 & 0x400) != 0)) {
        bVar1 = v_misf_blank_tmr;
        bVar2 = v_misf_blank_tmr;
        if ((byte)PTR_DAT_0f1959 != bVar2 && bVar1 <= (byte)PTR_DAT_0f1959) {
          v_misf_blank_tmr = (byte)PTR_DAT_0f1959;
        }
        uVar3 = v_misf_flags_b;
        v_misf_flags_b = uVar3 | 0x1000;
      }
      else {
        v_misf_blank_tmr = 0;
        uVar3 = v_misf_flags_b;
        v_misf_flags_b = uVar3 & 0xefff;
      }
    }
  }
  uVar4 = v_mon_enable_flags;
  uVar3 = v_tq_revlim_ac_flags;
  uVar5 = v_mon_enable_flags;
  v_mon_enable_flags = uVar5 & 0xfffd | (uVar3 >> 0xf) << 1;
  uVar4 = v_mon_enable_flags;
  uVar3 = v_eng_state_flags;
  uVar5 = v_mon_enable_flags;
  v_mon_enable_flags = uVar5 & 0xfffb | (uVar3 >> 0xf) << 2;
  uVar4 = v_mon_enable_flags;
  uVar3 = v_eng_state_flags;
  uVar5 = v_mon_enable_flags;
  v_mon_enable_flags = uVar5 & 0xfff7 | ((uVar3 & 0x400) >> 10) << 3;
  return;
}


/* ---- disassembly ----
0cc482  jb 0xfd58.0x1,0x0cc4a4
0cc486  jnb 0xfd14.0xf,0x0cc4a4
0cc48a  movb RL4,0x194e
0cc48e  cmpb RL4,0xe285
0cc492  jmpr cc_ULE,0x0cc4a0
0cc494  jmpr cc_UC,0x0cc496
0cc496  LAB_0cc496: movb RL4,0x194e
0cc49a  movb 0xe285,RL4
0cc49e  jmpr cc_UC,0x0cc4a0
0cc4a0  LAB_0cc4a0: bset 0xfd56.0xc
0cc4a2  jmpr cc_UC,0x0cc4ee
0cc4a4  LAB_0cc4a4: jb 0xfd58.0x2,0x0cc4c6
0cc4a8  jnb 0xfd30.0xf,0x0cc4c6
0cc4ac  movb RL4,0x196b
0cc4b0  cmpb RL4,0xe285
0cc4b4  jmpr cc_ULE,0x0cc4c2
0cc4b6  jmpr cc_UC,0x0cc4b8
0cc4b8  LAB_0cc4b8: movb RL4,0x196b
0cc4bc  movb 0xe285,RL4
0cc4c0  jmpr cc_UC,0x0cc4c2
0cc4c2  LAB_0cc4c2: bset 0xfd56.0xc
0cc4c4  jmpr cc_UC,0x0cc4ee
0cc4c6  LAB_0cc4c6: jb 0xfd58.0x3,0x0cc4e8
0cc4ca  jnb 0xfd30.0xa,0x0cc4e8
0cc4ce  movb RL4,0x1959
0cc4d2  cmpb RL4,0xe285
0cc4d6  jmpr cc_ULE,0x0cc4e4
0cc4d8  jmpr cc_UC,0x0cc4da
0cc4da  LAB_0cc4da: movb RL4,0x1959
0cc4de  movb 0xe285,RL4
0cc4e2  jmpr cc_UC,0x0cc4e4
0cc4e4  LAB_0cc4e4: bset 0xfd56.0xc
0cc4e6  jmpr cc_UC,0x0cc4ee
0cc4e8  LAB_0cc4e8: movb 0xe285,0xff1c
0cc4ec  bclr 0xfd56.0xc
0cc4ee  LAB_0cc4ee: bmov 0xfd58.0x1,0xfd14.0xf
0cc4f2  bmov 0xfd58.0x2,0xfd30.0xf
0cc4f6  bmov 0xfd58.0x3,0xfd30.0xa
0cc4fa  rets
*/

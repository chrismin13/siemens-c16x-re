// cat_heat_timer_chk @ 0a7942  (38 bytes)

/* 100 ms timer task 0x28 (0acd66): compares engine run timer 0xC92A against cat-heat phase-1 limit
   0xC972 (-> 0xFD24.14) and max limit 0xC974 (-> 0xFD24.15) */

void cat_heat_timer_chk(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = v_can_cat_flags_fd24;
  if ((uVar1 & 0x2000) == 0) {
    uVar1 = v_eng_run_time_100ms;
    uVar2 = v_cat_heat_t_ph1;
    uVar3 = v_cat_heat_t_ph1;
    if (uVar1 == uVar3 || uVar1 < uVar2) {
      uVar1 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar1 & 0xbfff;
    }
    else {
      uVar1 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar1 | 0x4000;
    }
    uVar1 = v_eng_run_time_100ms;
    uVar2 = v_cat_heat_t_max;
    uVar3 = v_cat_heat_t_max;
    if (uVar1 != uVar3 && uVar2 <= uVar1) {
      uVar1 = v_can_cat_flags_fd24;
      v_can_cat_flags_fd24 = uVar1 | 0x8000;
      return;
    }
    uVar1 = v_can_cat_flags_fd24;
    v_can_cat_flags_fd24 = uVar1 & 0x7fff;
  }
  return;
}


/* ---- disassembly ----
0a7942  jb 0xfd24.0xd,0x0a7966
0a7946  mov r4,0xc92a
0a794a  cmp r4,0xc972
0a794e  jmpr cc_ULE,0x0a7954
0a7950  bset 0xfd24.0xe
0a7952  jmpr cc_UC,0x0a7956
0a7954  LAB_0a7954: bclr 0xfd24.0xe
0a7956  LAB_0a7956: mov r4,0xc92a
0a795a  cmp r4,0xc974
0a795e  jmpr cc_ULE,0x0a7964
0a7960  bset 0xfd24.0xf
0a7962  rets
0a7964  LAB_0a7964: bclr 0xfd24.0xf
0a7966  LAB_0a7966: rets
*/

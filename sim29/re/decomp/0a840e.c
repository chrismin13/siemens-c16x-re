// cool_fan_exercise_1min @ 0a840e  (102 bytes)

/* Task 0x45 (every 60 s): increments fan anti-seize idle-minutes counter 0xC2B4 (capped at
   0xF1E5C=45); if >0xF1E5A (65535=disabled in stock) sets exercise demand 0xE0CF=0xF1A22; resets
   after 0xF1E60=10 min run */

void cool_fan_exercise_1min(void)

{
  undefined1 uVar1;
  ushort uVar2;
  short sVar3;
  char cVar4;
  byte bVar5;
  
  uVar2 = DAT_00fdaa;
  if ((uVar2 & 0x4000) != 0) {
    uVar2 = v_fan_ex_idle_min;
    if (uVar2 < DAT_0f1e5c) {
      sVar3 = v_fan_ex_idle_min;
      v_fan_ex_idle_min = sVar3 + 1;
    }
    else {
      v_fan_ex_idle_min = DAT_0f1e5c;
    }
  }
  uVar2 = v_fan_ex_idle_min;
  if (c_fan_ex_intvl_min < uVar2) {
    v_fan_dem_exercise = DAT_0f1a22;
  }
  else {
    v_fan_dem_exercise = 0;
  }
  cVar4 = v_fan_stage_cmd;
  if (cVar4 == '\0') {
    bVar5 = v_fan_ex_run_min;
    if (DAT_0f1e60 < bVar5) {
      v_fan_ex_run_min = 0;
    }
  }
  else {
    uVar1 = v_fan_ex_run_min;
    bVar5 = lib_add_sat_u8(uVar1,1);
    v_fan_ex_run_min = bVar5;
    if (DAT_0f1e60 < bVar5) {
      v_fan_ex_idle_min = 0;
      return;
    }
  }
  return;
}


/* ---- disassembly ----
0a840e  jnb 0xfdaa.0xe,0x0a842a
0a8412  mov r4,0xc2b4
0a8416  cmp r4,0x1e5c
0a841a  jmpr cc_C,0x0a8426
0a841c  mov r5,0x1e5c
0a8420  mov 0xc2b4,r5
0a8424  jmpr cc_UC,0x0a842a
0a8426  LAB_0a8426: sub 0xc2b4,0xff1e
0a842a  LAB_0a842a: mov r4,0xc2b4
0a842e  cmp r4,0x1e5a
0a8432  jmpr cc_ULE,0x0a843e
0a8434  movb RL4,0x1a22
0a8438  movb 0xe0cf,RL4
0a843c  jmpr cc_UC,0x0a8442
0a843e  LAB_0a843e: movb 0xe0cf,0xff1c
0a8442  LAB_0a8442: movb RL4,0xe0d5
0a8446  cmpb RL4,#0x0
0a8448  jmpr cc_EQ,0x0a8464
0a844a  movbz r12,0xc27d
0a844e  mov r13,#0x1
0a8450  calls 0x09853e
0a8454  movb 0xc27d,RL4
0a8458  cmpb RL4,0x1e60
0a845c  jmpr cc_ULE,0x0a8472
0a845e  mov 0xc2b4,0xff1c
0a8462  rets
0a8464  LAB_0a8464: movb RL4,0xc27d
0a8468  cmpb RL4,0x1e60
0a846c  jmpr cc_ULE,0x0a8472
0a846e  movb 0xc27d,0xff1c
0a8472  LAB_0a8472: rets
*/

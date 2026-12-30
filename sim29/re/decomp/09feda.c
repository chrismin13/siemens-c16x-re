// eng_time_run_100ms @ 09feda  (20 bytes)

/* 100 ms Q2 (task 0x26 0d2992): increments saturating engine-run timer 0xC92A (0.1 s/LSB) while
   0xFD30.15 running */

void eng_time_run_100ms(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = v_eng_state_flags;
  if ((uVar1 & 0x8000) != 0) {
    uVar2 = v_eng_run_time_100ms;
    uVar2 = lib_add_sat_u16(uVar2,1);
    v_eng_run_time_100ms = uVar2;
  }
  return;
}


/* ---- disassembly ----
09feda  jnb 0xfd30.0xf,0x09feec
09fede  mov r12,0xc92a
09fee2  mov r13,#0x1
09fee4  calls 0x09854e
09fee8  mov 0xc92a,r4
09feec  LAB_09feec: rets
*/

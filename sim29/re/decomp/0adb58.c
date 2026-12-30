// fuel_cons_eng_stop @ 0adb58  (50 bytes)

/* Engine stop hook: clears fuel consumption integrators 0xCAEA..CAF8 & byte counters 0xE120..E123
    */

void fuel_cons_eng_stop(void)

{
  v_fuel_cons_acc_a = 0;
  DAT_00caec = 0;
  v_fuel_cons_roll_a = 0;
  v_fuel_cons_step_a = 0;
  DAT_00caee = 0;
  DAT_00caf0 = 0;
  v_fuel_cons_acc_b = 0;
  DAT_00caf4 = 0;
  DAT_00e121 = 0;
  DAT_00e123 = 0;
  DAT_00caf6 = 0;
  DAT_00caf8 = 0;
  return;
}


/* ---- disassembly ----
0adb58  mov 0xcaea,0xff1c
0adb5c  mov 0xcaec,0xff1c
0adb60  movb 0xe120,0xff1c
0adb64  movb 0xe122,0xff1c
0adb68  mov 0xcaee,0xff1c
0adb6c  mov 0xcaf0,0xff1c
0adb70  mov 0xcaf2,0xff1c
0adb74  mov 0xcaf4,0xff1c
0adb78  movb 0xe121,0xff1c
0adb7c  movb 0xe123,0xff1c
0adb80  mov 0xcaf6,0xff1c
0adb84  mov 0xcaf8,0xff1c
0adb88  rets
*/

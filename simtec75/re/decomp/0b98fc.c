// diag_ae_cpid41 @ 0b98fc  (10 bytes)

/* Tester $AE 41: shortens the run-on after ignition off to 1 s (FD16.1; 0dfaac, 0dfb6a, 0dfc46),
   and the throttle learning fault 0x3E is not reported as healed (0d019a). Engine stopped. Changes
   no stored value itself; FD16.1 is also set by every write to the ECU memory by a tester and is
   not cleared by any single instruction, so it lasts until the ECU restarts */

void diag_ae_cpid41(void)

{
  DAT_00fd16 = DAT_00fd16 | 2;
  v_diag_len = 2;
  return;
}


/* ---- disassembly ----
0b98fc  bset 0xfd16.0x1
0b98fe  mov r12,#0x2
0b9900  mov 0xf428,r12
0b9904  rets
*/

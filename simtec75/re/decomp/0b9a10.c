// diag_ae_cpid7b @ 0b9a10  (44 bytes)

/* Tester $AE 7B: sets the engine oil life to the given percent 0 to 100 (0xFF = 100 %, 0xFE =
   switch off; other values NRC 31), through C901 and FD4A.6, done in 0cba82. Engine stopped.
   Stored: kept in the ECU memory at the next save (+0xE4) */

void diag_ae_cpid7b(void)

{
  if ((100 < DAT_00c738) && (DAT_00c738 < 0xfe)) {
    v_diag_nrc = 0x31;
    return;
  }
  v_ols_cmd = DAT_00c738;
  v_diag_ign_flags = v_diag_ign_flags | 0x40;
  v_diag_len = 2;
  return;
}


/* ---- disassembly ----
0b9a10  movb RL1,0xc738
0b9a14  cmpb RL1,#0x64
0b9a18  jmpr cc_ULE,0x0b9a20
0b9a1a  cmpb RL1,#0xfe
0b9a1e  jmpr cc_C,0x0b9a32
0b9a20  LAB_0b9a20: movb RL1,0xc738
0b9a24  movb 0xc901,RL1
0b9a28  bset 0xfd4a.0x6
0b9a2a  mov r12,#0x2
0b9a2c  mov 0xf428,r12
0b9a30  rets
0b9a32  LAB_0b9a32: movb RL1,#0x31
0b9a36  movb 0xf435,RL1
0b9a3a  rets
*/

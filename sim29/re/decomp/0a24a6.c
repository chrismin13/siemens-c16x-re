// kwp_sec_seed_hook @ 0a24a6  (14 bytes)

/* Helper (0a17fc): invokes 0a8a7e when KWP $27 security level index 0xE075 != 0 */

void kwp_sec_seed_hook(void)

{
  char cVar1;
  
  cVar1 = DAT_00e075;
  if (cVar1 != '\0') {
    diag_sec_seed_key_gen();
  }
  return;
}


/* ---- disassembly ----
0a24a6  movb RL4,0xe075
0a24aa  cmpb RL4,#0x0
0a24ac  jmpr cc_EQ,0x0a24b2
0a24ae  calls 0x0a8a7e
0a24b2  LAB_0a24b2: rets
*/

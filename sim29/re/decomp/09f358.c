// diag_runtime_dtc_clear @ 09f358  (6 bytes)

/* NVM DTC-clear hook (0ddec8): forwards to diag_runtime_min_clear (09f4ec) */

void diag_runtime_dtc_clear(void)

{
  diag_runtime_min_clear();
  return;
}


/* ---- disassembly ----
09f358  calls 0x09f4ec
09f35c  rets
*/

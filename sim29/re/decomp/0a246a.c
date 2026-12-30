// kwp_did_d100_get @ 0a246a  (1 bytes)

/* *GAP* KWP $22 DID 0xD100 getter (table 0x91444[4], 1 B — active diagnostic session) */

undefined2 kwp_did_d100_get(undefined2 param_1)

{
  short sVar1;
  
  sVar1 = v_kwp_session_mask;
  if (sVar1 == 1) {
    param_1 = 0x81;
  }
  else if (sVar1 == 2) {
    param_1 = 0x85;
  }
  else if (sVar1 == 4) {
    param_1 = 0x87;
  }
  return param_1;
}


/* ---- disassembly ----
*/

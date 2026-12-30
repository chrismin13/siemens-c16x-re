// kwp_did_1672_get @ 0a2eec  (1 bytes)

/* *GAP* KWP $22 DID 0x1672 getter (table 0x91444[105], 2 B) */

undefined2 kwp_did_1672_get(void)

{
  ushort uVar1;
  undefined2 uVar2;
  
  uVar1 = v_thst_fpump_flags;
  if ((uVar1 & 0x200) == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = 0x7e02;
  }
  return uVar2;
}


/* ---- disassembly ----
*/

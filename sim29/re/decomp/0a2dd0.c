// kwp_did_6180_get @ 0a2dd0  (1 bytes)

/* *GAP* KWP $22 DID 0x6180 getter (table 0x91444[66], 3 B) */

undefined4 kwp_did_6180_get(void)

{
  short sVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  
  sVar1 = v_odo_total_lo;
  uVar2 = v_odo_total_hi;
  if (uVar2 < 0xff || uVar2 == 0xff && sVar1 != -1) {
    uVar3 = v_odo_total_lo;
    uVar4 = v_odo_total_hi;
  }
  else {
    uVar3 = 0xffff;
    uVar4 = 0xff;
  }
  return CONCAT22(uVar4,uVar3);
}


/* ---- disassembly ----
*/

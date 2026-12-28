// FUN_09daf2 @ 09daf2  (24 bytes)

undefined2 FUN_09daf2(void)

{
  ushort unaff_r6;
  
  CC24 = *(ushort *)((uint3)(unaff_r6 & 0x3fff) + 0x70000);
  if (CC24 <= T0) {
    S0EIC = S0EIC | 0x80;
  }
  return *(undefined2 *)((uint3)(unaff_r6 + 2 & 0x3fff) + 0x70000);
}


/* ---- disassembly ----
09daf2  mov r0,[r6+]
09daf4  mov 0xfe70,r0
09daf8  mov r4,[r6+]
09dafa  LAB_09dafa: extr #0x1
09dafc  caseD_7: cmp 0xfe50,0xfe70
09db00  jmpr cc_C,0x09db06
09db02  extr #0x1
09db04  bset 0xff70.0x7
09db06  LAB_09db06: pop 0xfe10
09db08  reti
*/

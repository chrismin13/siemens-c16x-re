// FUN_0ec264 @ 0ec264  (10 bytes)

void FUN_0ec264(void)

{
  ushort uVar1;
  ushort in_r3;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x7000;
                    /* WARNING: Could not recover jumptable at 0x0ec26c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)in_r3 | 0xe0000))();
  return;
}


/* ---- disassembly ----
0ec264  scxt 0xfe10,#0xfbea
0ec268  bfldh 0xff10,#0xf0,#0x70
0ec26c  jmpi cc_UC,[r3]
*/

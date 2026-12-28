// FUN_0ebbf6 @ 0ebbf6  (22 bytes)

void FUN_0ebbf6(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x7000;
  uVar1 = CCM0;
  CCM0 = uVar1 | 0xf0;
                    /* WARNING: Could not emulate address calculation at 0x0ebc06 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f559 + 0x4b5a) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0ebbf6  scxt 0xfe10,#0xfbea
0ebbfa  bfldh 0xff10,#0xf0,#0x70
0ebbfe  bfldl 0xff52,#0x0,#0xf0
0ebc02  movbz r2,0xf559
0ebc06  mov r2,[r2+#0x4b5a]
0ebc0a  jmpi cc_UC,[r2]
*/

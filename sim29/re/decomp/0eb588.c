// FUN_0eb588 @ 0eb588  (22 bytes)

void FUN_0eb588(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x7000;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf0;
                    /* WARNING: Could not emulate address calculation at 0x0eb598 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f557 + 0x4b26) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0eb588  scxt 0xfe10,#0xfbea
0eb58c  bfldh 0xff10,#0xf0,#0x70
0eb590  bfldl 0xff54,#0x0,#0xf0
0eb594  movbz r2,0xf557
0eb598  mov r2,[r2+#0x4b26]
0eb59c  jmpi cc_UC,[r2]
*/

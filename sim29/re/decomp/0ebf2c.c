// FUN_0ebf2c @ 0ebf2c  (22 bytes)

void FUN_0ebf2c(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x7000;
  uVar1 = CCM1;
  CCM1 = uVar1 | 0xf;
                    /* WARNING: Could not emulate address calculation at 0x0ebf3c */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f55a + 0x4b74) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0ebf2c  scxt 0xfe10,#0xfbea
0ebf30  bfldh 0xff10,#0xf0,#0x70
0ebf34  bfldl 0xff54,#0x0,#0xf
0ebf38  movbz r2,0xf55a
0ebf3c  mov r2,[r2+#0x4b74]
0ebf40  jmpi cc_UC,[r2]
*/

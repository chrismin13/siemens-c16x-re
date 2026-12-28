// FUN_0eb8c0 @ 0eb8c0  (22 bytes)

void FUN_0eb8c0(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x7000;
  uVar1 = CCM1;
  CCM1 = uVar1 & 0xf0ff;
                    /* WARNING: Could not emulate address calculation at 0x0eb8d0 */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(uint3)(DAT_00f558 + 0x4b40) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0eb8c0  scxt 0xfe10,#0xfbea
0eb8c4  bfldh 0xff10,#0xf0,#0x70
0eb8c8  bfldh 0xff54,#0xf,#0x0
0eb8cc  movbz r2,0xf558
0eb8d0  mov r2,[r2+#0x4b40]
0eb8d4  jmpi cc_UC,[r2]
*/

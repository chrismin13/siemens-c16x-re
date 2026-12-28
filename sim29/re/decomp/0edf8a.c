// FUN_0edf8a @ 0edf8a  (28 bytes)

void FUN_0edf8a(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x9000;
  uVar1 = CCM2;
  CCM2 = uVar1 | 0xf;
                    /* WARNING: Could not emulate address calculation at 0x0edf9c */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)(*(short *)((short)&DAT_00f8a4 + (ushort)DAT_00f540) + 0x4c2a) |
            0xe0000))();
  return;
}


/* ---- disassembly ----
0edf8a  bfldh 0xff10,#0xf0,#0x90
0edf8e  scxt 0xfe10,#0xfbfa
0edf92  nop
0edf94  bfldl 0xff56,#0x0,#0xf
0edf98  movbz r0,0xf540
0edf9c  mov r0,[r0+#0xf8a4]
0edfa0  mov r0,[r0+#0x4c2a]
0edfa4  jmpi cc_UC,[r0]
*/

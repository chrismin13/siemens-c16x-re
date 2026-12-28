// FUN_0edf5a @ 0edf5a  (24 bytes)

void FUN_0edf5a(void)

{
  ushort uVar1;
  
  uVar1 = PSW;
  PSW = uVar1 & 0xfff | 0x9000;
                    /* WARNING: Could not emulate address calculation at 0x0edf6c */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)((uint3)*(ushort *)((ushort)DAT_00f542 * 2 + 0x4c22) | 0xe0000))();
  return;
}


/* ---- disassembly ----
0edf5a  bfldh 0xff10,#0xf0,#0x90
0edf5e  scxt 0xfe10,#0xfbfa
0edf62  nop
0edf64  movbz r0,0xf542
0edf68  movb RL1,#0x0
0edf6a  shl r0,#0x1
0edf6c  mov r0,[r0+#0x4c22]
0edf70  jmpi cc_UC,[r0]
*/

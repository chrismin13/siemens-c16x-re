// nvm_vid_ram_clear @ 099a68  (34 bytes)

/* Boot init (0e9882): zeroes overlaid VID/adaptation RAM window 0x0FF800..0x0FFEE (word loop while
   <0x0FFFEF) */

undefined4 nvm_vid_ram_clear(void)

{
  ushort uVar1;
  short sVar2;
  ushort uVar3;
  ushort uVar4;
  
  uVar4 = 0xf;
  uVar3 = 0xf800;
  do {
    *(undefined2 *)((uint3)uVar3 + (uint3)uVar4 * 0x10000) = 0;
    uVar1 = uVar3 + 2;
    uVar4 = uVar4 + (0xfffd < uVar3);
    sVar2 = uVar3 + 0x13;
    uVar3 = uVar1;
  } while (uVar4 < 0xf || uVar4 == 0xf && uVar1 < 0xffef);
  return CONCAT22((uVar4 - 0xf) - (ushort)(uVar1 < 0xffef),sVar2);
}


/* ---- disassembly ----
099a68  mov r12,#0xf800
099a6c  mov r13,#0xf
099a6e  LAB_099a6e: mov r4,#0x0
099a70  exts r13, #0x1
099a72  mov [r12],r4
099a74  add r12,#0x2
099a76  addc r13,#0x0
099a78  mov r4,r12
099a7a  mov r5,r13
099a7c  mov r10,#0xffef
099a80  mov r11,#0xf
099a82  sub r4,r10
099a84  subc r5,r11
099a86  jmpr cc_C,0x099a6e
099a88  rets
*/

// FUN_0eb36a @ 0eb36a  (32 bytes)

void FUN_0eb36a(void)

{
  ushort uVar1;
  
  uVar1 = DAT_00fda6;
  if ((uVar1 & 0x200) != 0) {
    uVar1 = DAT_00fdd4;
    DAT_00fdd4 = uVar1 | 0x400;
    uVar1 = DAT_00fdd4;
    DAT_00fdd4 = uVar1 | 0x100;
  }
  return;
}


/* ---- disassembly ----
0eb36a  scxt 0xfe10,#0xfb88
0eb36e  nop
0eb370  jnb 0xfda6.0x9,0x0eb37e
0eb374  mov r8,#0x4a14
0eb378  bset 0xfdd4.0xa
0eb37a  bset 0xfdd4.0x8
0eb37c  jmpr cc_UC,0x0eb382
0eb37e  LAB_0eb37e: mov r8,#0x4a18
0eb382  LAB_0eb382: mov r0,[r8+]
0eb384  mov r1,[r8+]
0eb386  pop 0xfe10
0eb388  reti
*/

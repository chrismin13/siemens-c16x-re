// io_isr_ssc_err @ 0ee6a2  (48 bytes)

/* vec 0x2F SSCEIC (bank 0xFC0C): SPI/SSC error dispatcher (calls active ERR handler tbl
   0x90C4E[R3]), clears SSCCON error flags & re-enables TX */

void io_isr_ssc_err(void)

{
  ushort uVar1;
  short in_r3;
  
  (*(code *)((uint3)*(ushort *)(in_r3 * 2 + 0x4c4e) | 0xe0000))();
  uVar1 = SSCCON;
  if ((uVar1 & 0x4000) == 0) {
    uVar1 = SSCCON;
    SSCCON = uVar1 & 0xf0ff;
  }
  else {
    uVar1 = SSCCON;
    if (((uVar1 & 0x200) != 0) || (uVar1 = SSCCON, (uVar1 & 0x400) != 0)) {
      uVar1 = SSCCON;
      SSCCON = uVar1 & 0xfdff;
      uVar1 = SSCCON;
      SSCCON = uVar1 & 0xfbff;
      uVar1 = DAT_00fd98;
      DAT_00fd98 = uVar1 & 0xdfff;
      uVar1 = SSCTIC;
      SSCTIC = uVar1 | 0x40;
    }
  }
  return;
}


/* ---- disassembly ----
0ee6a2  scxt 0xfe10,#0xfc0c
0ee6a6  nop
0ee6a8  mov r0,r3
0ee6aa  shl r0,#0x1
0ee6ac  add r0,#0x4c4e
0ee6b0  mov r0,[r0]
0ee6b2  calli cc_UC,[r0]
0ee6b4  jnb 0xffb2.0xe,0x0ee6ca
0ee6b8  jb 0xffb2.0x9,0x0ee6c0
0ee6bc  jnb 0xffb2.0xa,0x0ee6ce
0ee6c0  LAB_0ee6c0: bclr 0xffb2.0x9
0ee6c2  bclr 0xffb2.0xa
0ee6c4  bclr 0xfd98.0xd
0ee6c6  bset 0xff72.0x6
0ee6c8  jmpr cc_UC,0x0ee6ce
0ee6ca  LAB_0ee6ca: bfldh 0xffb2,#0xf,#0x0
0ee6ce  LAB_0ee6ce: pop 0xfe10
0ee6d0  reti
*/

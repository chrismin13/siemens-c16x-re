// fuel_hotsoak_afterstart_end @ 0d419e  (16 bytes)

/* Segment (0d3ca2): clears hot-soak active flag 0xFDF8.4 on rising edge of afterstart-done
   0xFD74.12 (tracked in 0xFD76.5) */

void fuel_hotsoak_afterstart_end(void)

{
  ushort uVar1;
  undefined2 uVar2;
  ushort uVar3;
  
  uVar1 = DAT_00fd74;
  if (((uVar1 & 0x1000) != 0) && (uVar1 = DAT_00fd76, (uVar1 & 0x20) == 0)) {
    uVar1 = DAT_00fdf8;
    DAT_00fdf8 = uVar1 & 0xffef;
  }
  uVar2 = DAT_00fd76;
  uVar1 = DAT_00fd74;
  uVar3 = DAT_00fd76;
  DAT_00fd76 = uVar3 & 0xffdf | ((uVar1 & 0x1000) >> 0xc) << 5;
  return;
}


/* ---- disassembly ----
0d419e  jnb 0xfd74.0xc,0x0d41a8
0d41a2  jb 0xfd76.0x5,0x0d41a8
0d41a6  bclr 0xfdf8.0x4
0d41a8  LAB_0d41a8: bmov 0xfd76.0x5,0xfd74.0xc
0d41ac  rets
*/

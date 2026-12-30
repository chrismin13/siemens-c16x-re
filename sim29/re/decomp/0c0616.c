// obd_m09_infotype_00 @ 0c0616  (1 bytes)

/* GAP function (table 0x931B4[0]): OBD-II Mode $09 Infotype $00 supported infotypes bitmask */

void obd_m09_infotype_00(ushort param_1,ushort param_2,ushort param_3)

{
  char cVar1;
  ushort uVar2;
  
  if (8 < param_3) {
    cVar1 = DAT_00e1b6;
    if (cVar1 == '\0') {
      uVar2 = param_1 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0x49;
      DAT_00e1b6 = 1;
      DAT_00e1b5 = 1;
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 6;
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 5;
      uVar2 = param_1;
    }
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 0;
    *(byte *)((uint3)(uVar2 + 1 & 0x3fff) + 0xf0000) = bRam0f1c62 & 0x54;
    *(undefined1 *)((uint3)(uVar2 + 2 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(uVar2 + 3 & 0x3fff) + 0xf0000) = 0;
    *(undefined1 *)((uint3)(uVar2 + 4 & 0x3fff) + 0xf0000) = 0;
  }
  return;
}


/* ---- disassembly ----
*/

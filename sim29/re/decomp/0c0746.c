// obd_m09_infotype_04_calid @ 0c0746  (1 bytes)

/* GAP function (table 0x931B4[2]): OBD-II Mode $09 Infotype $04 CALID formatter (reads
   0xCDDC..0xCDEB) */

void obd_m09_infotype_04_calid(ushort param_1,ushort param_2,ushort param_3)

{
  undefined1 uVar1;
  char cVar2;
  ushort uVar3;
  
  if (((bRam0f1c62 & 0x10) != 0) && (0x21 < param_3)) {
    obd_m09_calid_init(param_3);
    cVar2 = DAT_00e1b6;
    if (cVar2 == '\0') {
      uVar3 = param_1 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0x49;
      DAT_00e1b6 = 1;
      DAT_00e1b5 = 1;
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x13;
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x12;
      uVar3 = param_1;
    }
    *(undefined1 *)((uint3)(uVar3 & 0x3fff) + 0xf0000) = 4;
    *(undefined1 *)((uint3)(uVar3 + 1 & 0x3fff) + 0xf0000) = 1;
    uVar1 = v_obd_calid_str;
    *(undefined1 *)((uint3)(uVar3 + 2 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cddd;
    *(undefined1 *)((uint3)(uVar3 + 3 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cdde;
    *(undefined1 *)((uint3)(uVar3 + 4 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cddf;
    *(undefined1 *)((uint3)(uVar3 + 5 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde0;
    *(undefined1 *)((uint3)(uVar3 + 6 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde1;
    *(undefined1 *)((uint3)(uVar3 + 7 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde2;
    *(undefined1 *)((uint3)(uVar3 + 8 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde3;
    *(undefined1 *)((uint3)(uVar3 + 9 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde4;
    *(undefined1 *)((uint3)(uVar3 + 10 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde5;
    *(undefined1 *)((uint3)(uVar3 + 0xb & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde6;
    *(undefined1 *)((uint3)(uVar3 + 0xc & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde7;
    *(undefined1 *)((uint3)(uVar3 + 0xd & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde8;
    *(undefined1 *)((uint3)(uVar3 + 0xe & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cde9;
    *(undefined1 *)((uint3)(uVar3 + 0xf & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cdea;
    *(undefined1 *)((uint3)(uVar3 + 0x10 & 0x3fff) + 0xf0000) = uVar1;
    uVar1 = DAT_00cdeb;
    *(undefined1 *)((uint3)(uVar3 + 0x11 & 0x3fff) + 0xf0000) = uVar1;
  }
  return;
}


/* ---- disassembly ----
*/

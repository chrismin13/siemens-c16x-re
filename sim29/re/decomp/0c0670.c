// obd_m09_infotype_02_vin @ 0c0670  (1 bytes)

/* GAP function (table 0x931B4[1]): OBD-II Mode $09 Infotype $02 VIN (Vehicle Identification Number)
   formatter */

void obd_m09_infotype_02_vin(ushort param_1,ushort param_2,ushort param_3)

{
  char cVar1;
  ushort uVar2;
  
  if (((bRam0f1c62 & 0x40) != 0) && (4 < param_3)) {
    cVar1 = DAT_00e1b6;
    if (cVar1 == '\0') {
      uVar2 = param_1 + 1;
      *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0x49;
      DAT_00e1b6 = 1;
      DAT_00e1b5 = 1;
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x14;
    }
    else {
      *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0x13;
      uVar2 = param_1;
    }
    *(undefined1 *)((uint3)(uVar2 & 0x3fff) + 0xf0000) = 2;
    *(undefined1 *)((uint3)(uVar2 + 1 & 0x3fff) + 0xf0000) = 1;
    *(undefined1 *)((uint3)(uVar2 + 2 & 0x3fff) + 0xf0000) = (undefined1)DAT_0f0050;
    *(undefined1 *)((uint3)(uVar2 + 3 & 0x3fff) + 0xf0000) = DAT_0f0050._1_1_;
    *(undefined1 *)((uint3)(uVar2 + 4 & 0x3fff) + 0xf0000) = (undefined1)DAT_0f0052;
    *(undefined1 *)((uint3)(uVar2 + 5 & 0x3fff) + 0xf0000) = DAT_0f0052._1_1_;
    *(undefined1 *)((uint3)(uVar2 + 6 & 0x3fff) + 0xf0000) = uRam0f0054;
    *(undefined1 *)((uint3)(uVar2 + 7 & 0x3fff) + 0xf0000) = uRam0f0055;
    *(undefined1 *)((uint3)(uVar2 + 8 & 0x3fff) + 0xf0000) = uRam0f0056;
    *(undefined1 *)((uint3)(uVar2 + 9 & 0x3fff) + 0xf0000) = uRam0f0057;
    *(undefined1 *)((uint3)(uVar2 + 10 & 0x3fff) + 0xf0000) = DAT_0f0058;
    *(undefined1 *)((uint3)(uVar2 + 0xb & 0x3fff) + 0xf0000) = uRam0f0059;
    *(undefined1 *)((uint3)(uVar2 + 0xc & 0x3fff) + 0xf0000) = DAT_0f005a;
    *(undefined1 *)((uint3)(uVar2 + 0xd & 0x3fff) + 0xf0000) = DAT_0f005b;
    *(undefined1 *)((uint3)(uVar2 + 0xe & 0x3fff) + 0xf0000) = DAT_0f005c;
    *(undefined1 *)((uint3)(uVar2 + 0xf & 0x3fff) + 0xf0000) = DAT_0f005d;
    *(undefined1 *)((uint3)(uVar2 + 0x10 & 0x3fff) + 0xf0000) = DAT_0f005e;
    *(undefined1 *)((uint3)(uVar2 + 0x11 & 0x3fff) + 0xf0000) = DAT_0f005f;
    *(undefined1 *)((uint3)(uVar2 + 0x12 & 0x3fff) + 0xf0000) = DAT_0f0060;
  }
  return;
}


/* ---- disassembly ----
*/

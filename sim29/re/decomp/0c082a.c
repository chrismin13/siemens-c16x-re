// obd_m09_infotype_06_cvn @ 0c082a  (1 bytes)

/* GAP function (table 0x931B4[3]): OBD-II Mode $09 Infotype $06 CVN (Calibration Verification
   Number) formatter */

void obd_m09_infotype_06_cvn(ushort param_1,ushort param_2,ushort param_3)

{
  ushort uVar1;
  undefined2 uVar2;
  char cVar3;
  undefined1 uStack_4;
  undefined1 uStack_3;
  
  if (((bRam0f1c62 & 4) != 0) && (0x11 < param_3)) {
    cVar3 = v_obd_pend_flag;
    if (cVar3 == '\x01') {
      uVar1 = v_crc_flags;
      if (((uVar1 & 0x100) != 0) && (uVar1 = v_crc_flags, (uVar1 & 8) != 0)) {
        v_obd_pend_flag = 0;
        DAT_00e1b6 = 1;
        DAT_00e1b5 = 1;
        *(undefined1 *)((uint3)(param_1 & 0x3fff) + 0xf0000) = 0x49;
        *(undefined1 *)((uint3)(param_1 + 1 & 0x3fff) + 0xf0000) = 6;
        *(undefined1 *)((uint3)(param_1 + 2 & 0x3fff) + 0xf0000) = 2;
        uVar2 = DAT_00c08a;
        *(undefined1 *)((uint3)(param_1 + 3 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(param_1 + 4 & 0x3fff) + 0xf0000) = 0;
        uStack_3 = (undefined1)((ushort)uVar2 >> 8);
        *(undefined1 *)((uint3)(param_1 + 5 & 0x3fff) + 0xf0000) = uStack_3;
        uStack_4 = (undefined1)uVar2;
        *(undefined1 *)((uint3)(param_1 + 6 & 0x3fff) + 0xf0000) = uStack_4;
        uVar2 = DAT_00c08e;
        *(undefined1 *)((uint3)(param_1 + 7 & 0x3fff) + 0xf0000) = 0;
        *(undefined1 *)((uint3)(param_1 + 8 & 0x3fff) + 0xf0000) = 0;
        uStack_3 = (undefined1)((ushort)uVar2 >> 8);
        *(undefined1 *)((uint3)(param_1 + 9 & 0x3fff) + 0xf0000) = uStack_3;
        uStack_4 = (undefined1)uVar2;
        *(undefined1 *)((uint3)(param_1 + 10 & 0x3fff) + 0xf0000) = uStack_4;
        *(undefined1 *)((uint3)(param_2 & 0x3fff) + 0xf0000) = 0xb;
      }
    }
    else {
      v_obd_pend_flag = 1;
      uVar1 = v_crc_flags;
      v_crc_flags = uVar1 | 0x84;
    }
  }
  return;
}


/* ---- disassembly ----
*/

// obd_ubatt_low_inhibit_10ms @ 09c07e  (122 bytes)

/* 10 ms (task 0x30 0d2940): debounces low battery voltage v_ubatt 0xE382 < c_obd_ubatt_lo_th
   (0xF188C=103 -> 10.3 V) for up to 0xF1EFC (3500=35 s, heal 0xF1E0A=1 s) -> sets 0xFD10.13 to
   inhibit OBD monitors (read by 0cd774) */

void obd_ubatt_low_inhibit_10ms(void)

{
  short sVar1;
  byte bVar2;
  ushort uVar3;
  
  uVar3 = DAT_00fdaa;
  if (((uVar3 & 0x1000) == 0) || (uVar3 = v_sens_pwr_flags, (uVar3 & 8) != 0)) {
    uVar3 = v_misf_ubatt_flags;
    v_misf_ubatt_flags = uVar3 & 0xdfff;
    DAT_00c8b0 = 0;
    DAT_00c8b2 = 0;
  }
  else {
    uVar3 = v_misf_ubatt_flags;
    if ((uVar3 & 0x2000) == 0) {
      bVar2 = v_ubatt;
      if ((bVar2 < c_obd_ubatt_lo_th) && (uVar3 = v_misf_ubatt_flags, (uVar3 & 0x4000) == 0)) {
        uVar3 = v_misf_ubatt_flags;
        v_misf_ubatt_flags = uVar3 | 0x2000;
        DAT_00c8b0 = c_obd_ubatt_lo_tmr;
        return;
      }
    }
    else {
      bVar2 = v_ubatt;
      if (bVar2 < c_obd_ubatt_lo_th) {
        uVar3 = v_misf_ubatt_flags;
        if ((uVar3 & 0x4000) == 0) {
          sVar1 = DAT_00c8b0;
          if (sVar1 != 0) {
            DAT_00c8b0 = sVar1 + -1;
            return;
          }
          uVar3 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar3 & 0xdfff;
          DAT_00c8b2 = 0;
          uVar3 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar3 | 0x4000;
          return;
        }
      }
      else {
        sVar1 = DAT_00c8b2;
        if (sVar1 == 0) {
          DAT_00c8b2 = DAT_0f1e0a;
          return;
        }
        DAT_00c8b2 = sVar1 + -1;
        if (sVar1 + -1 == 0) {
          uVar3 = v_misf_ubatt_flags;
          v_misf_ubatt_flags = uVar3 & 0xdfff;
          return;
        }
      }
    }
  }
  return;
}


/* ---- disassembly ----
09c07e  jnb 0xfdaa.0xc,0x09c0ec
09c082  jb 0xfd86.0x3,0x09c0ec
09c086  jnb 0xfd10.0xd,0x09c0d2
09c08a  movb RL4,0xe382
09c08e  cmpb RL4,0x188c
09c092  jmpr cc_NC,0x09c0b2
09c094  jb 0xfd10.0xe,0x09c0f6
09c098  mov r4,0xc8b0
09c09c  cmp r4,#0x0
09c09e  jmpr cc_ULE,0x09c0a8
09c0a0  sub r4,#0x1
09c0a2  mov 0xc8b0,r4
09c0a6  rets
09c0a8  LAB_09c0a8: bclr 0xfd10.0xd
09c0aa  mov 0xc8b2,0xff1c
09c0ae  bset 0xfd10.0xe
09c0b0  rets
09c0b2  LAB_09c0b2: mov r4,0xc8b2
09c0b6  cmp r4,#0x0
09c0b8  jmpr cc_ULE,0x09c0c8
09c0ba  sub r4,#0x1
09c0bc  mov 0xc8b2,r4
09c0c0  cmp r4,#0x0
09c0c2  jmpr cc_NE,0x09c0f6
09c0c4  bclr 0xfd10.0xd
09c0c6  rets
09c0c8  LAB_09c0c8: mov r4,0x1e0a
09c0cc  mov 0xc8b2,r4
09c0d0  rets
09c0d2  LAB_09c0d2: movb RL4,0xe382
09c0d6  cmpb RL4,0x188c
09c0da  jmpr cc_NC,0x09c0f6
09c0dc  jb 0xfd10.0xe,0x09c0f6
09c0e0  bset 0xfd10.0xd
09c0e2  mov r4,0x1efc
09c0e6  mov 0xc8b0,r4
09c0ea  rets
09c0ec  LAB_09c0ec: bclr 0xfd10.0xd
09c0ee  mov 0xc8b0,0xff1c
09c0f2  mov 0xc8b2,0xff1c
09c0f6  LAB_09c0f6: rets
*/

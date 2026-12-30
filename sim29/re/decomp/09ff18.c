// obd_inh_thst_diag @ 09ff18  (16 bytes)

/* Inhibit helper (0a07d2): sets mapped-thermostat diag inhibit 0xFD1E.15 if 0xFD5C.12 or 0xFD18.14
   set */

void obd_inh_thst_diag(void)

{
  ushort uVar1;
  
  uVar1 = v_mon_flags_fd5c;
  if (((uVar1 & 0x1000) == 0) && (uVar1 = v_mon_flags_fd18, (uVar1 & 0x4000) == 0)) {
    uVar1 = v_eng_thst_flags;
    v_eng_thst_flags = uVar1 & 0x7fff;
    return;
  }
  uVar1 = v_eng_thst_flags;
  v_eng_thst_flags = uVar1 | 0x8000;
  return;
}


/* ---- disassembly ----
09ff18  jb 0xfd5c.0xc,0x09ff24
09ff1c  jb 0xfd18.0xe,0x09ff24
09ff20  bclr 0xfd1e.0xf
09ff22  rets
09ff24  LAB_09ff24: bset 0xfd1e.0xf
09ff26  rets
*/

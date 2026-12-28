// diag_scale_load_obd @ 0cdd4e  (12 bytes)

/* scales load word to OBD % via lib_div_shl8_sat_u8(val, c_obd_load_scale << 8) (cal 0x70200 = 95)
    */

void diag_scale_load_obd(void)

{
  lib_div_shl8_sat_u8((ushort)c_obd_load_scale << 8);
  return;
}


/* ---- disassembly ----
0cdd4e  movbz r13,0x200
0cdd52  shl r13,#0x8
0cdd54  calls 0x0a44e6
0cdd58  rets
*/

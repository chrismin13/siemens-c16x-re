// obd_scale_load_unused @ 0cb70a  (12 bytes)

/* [unused] No caller and no pointer in the program. Scales a load value for OBD with 70200 * 256;
   the used twin is 0cdd4e */

void obd_scale_load_unused(void)

{
  lib_div_shl8_sat_u8((ushort)c_obd_load_scale << 8);
  return;
}


/* ---- disassembly ----
0cb70a  movbz r13,0x200
0cb70e  shl r13,#0x8
0cb710  calls 0x0a44e6
0cb714  rets
*/

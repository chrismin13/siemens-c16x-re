// air_mass_int_init @ 0c48ac  (14 bytes)

/* engine-stop init: zeros air-mass integrals 0xD6DA/0xD6DC, latches v_eng_flags.5 into 0xFD54.6 */

void air_mass_int_init(void)

{
  v_air_mass_int_b = 0;
  v_air_mass_int_a = 0;
  v_air_flags = v_air_flags & 0xffbf | ((v_eng_flags & 0x20) >> 5) << 6;
  return;
}


/* ---- disassembly ----
0c48ac  mov 0xd6dc,0xff1c
0c48b0  mov 0xd6da,0xff1c
0c48b4  bmov 0xfd54.0x6,0xfdbe.0x5
0c48b8  rets
*/

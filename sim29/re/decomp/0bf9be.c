// obd_resp_maxlen_set @ 0bf9be  (6 bytes)

/* Sets max OBD-II response buffer length 0xCDF0 = R12 */

void obd_resp_maxlen_set(undefined2 param_1)

{
  v_obd_resp_maxlen = param_1;
  return;
}


/* ---- disassembly ----
0bf9be  mov 0xcdf0,r12
0bf9c2  rets
*/

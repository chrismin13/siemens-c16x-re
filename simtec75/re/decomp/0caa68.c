// air_p0068_heal @ 0caa68  (14 bytes)

/* called by eng_stop_init: heals P0068 (fault 0x42) and updates 0xFDA6.2 */

void air_p0068_heal(void)

{
  obd_fault_heal(0x42);
  DAT_00fda6 = DAT_00fda6 & 0xfffb | ((v_flt_status_tmp & 2) >> 1) << 2;
  return;
}


/* ---- disassembly ----
0caa68  mov r12,#0x42
0caa6c  calls 0x0b7548
0caa70  bmov 0xfda6.0x2,0xfd9c.0x1
0caa74  rets
*/

// cam_sync_check_trigger @ 0b2fb4  (20 bytes)

/* After a stop or loss of sync: decides whether the next start must use the intake cam signal only.
   0xFD8C.15 = crank sensor fault active (0xFD9E.1) and intake cam sensor fine (0xFD9E.2 clear);
   crk_capture_init reads it at 09432e. Then calls cam_sync_lost_check 0b328e, which never finds
   anything */

void cam_sync_check_trigger(void)

{
  if (((v_flt_present_bits & 4) == 0) && ((v_flt_present_bits & 2) != 0)) {
    v_crk_flags = v_crk_flags | 0x8000;
  }
  else {
    v_crk_flags = v_crk_flags & 0x7fff;
  }
  cam_sync_lost_check();
  return;
}


/* ---- disassembly ----
0b2fb4  jb 0xfd9e.0x2,0x0b2fc0
0b2fb8  jnb 0xfd9e.0x1,0x0b2fc0
0b2fbc  bset 0xfd8c.0xf
0b2fbe  jmpr cc_UC,0x0b2fc2
0b2fc0  LAB_0b2fc0: bclr 0xfd8c.0xf
0b2fc2  LAB_0b2fc2: calls 0x0b328e
0b2fc6  rets
*/

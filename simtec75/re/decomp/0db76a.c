// obd_p0704_clear_cb @ 0db76a  (24 bytes)

/* Called by 0b75cc when code P0704 (0x0A, clutch switch) is cleared (pointer 90ee2): sets the
   counter 0xCC0E to 0 if the fault is active or the counter has reached the limit in the fault
   record (+3) */

void obd_p0704_clear_cb(void)

{
  if (((v_flt_present_bits & 0x400) != 0) ||
     (*(char *)((uint3)(USHORT_090ee0 + 3 & 0x3fff) + 0x70000) == v_p0704_cnt)) {
    v_p0704_cnt = '\0';
  }
  return;
}


/* ---- disassembly ----
0db76a  mov r12,0x8ee0
0db76e  movb RL1,[r12+#0x3]
0db772  jb 0xfd9e.0xa,0x0db77c
0db776  cmpb RL1,0xcc0e
0db77a  jmpr cc_NE,0x0db780
0db77c  LAB_0db77c: movb 0xcc0e,0xff1c
0db780  LAB_0db780: rets
*/

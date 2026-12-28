// eng_fc_reinhibit_dec @ 0da2ac  (12 bytes)

/* Counts 0xCC0A down to 0 every 10 ms (task 0x84, from 0ce7be). While it is above 0 the engine may
   not enter fuel cut again after a flare of the revs (0d9be0). It is loaded with cal 0x702F6 = 0
   (0d9dba), so there is no such pause on this car */

void eng_fc_reinhibit_dec(void)

{
  if (v_fc_reinhibit_cnt != '\0') {
    v_fc_reinhibit_cnt = v_fc_reinhibit_cnt + -1;
  }
  return;
}


/* ---- disassembly ----
0da2ac  movb RL1,0xcc0a
0da2b0  jmpr cc_EQ,0x0da2b6
0da2b2  addb 0xcc0a,0xff1e
0da2b6  LAB_0da2b6: rets
*/

// ign_intake_flap_corr_state @ 0ba17e  (130 bytes)

/* Follows the two intake flaps for the spark correction, every 10 ms while the engine runs. State
   0xC91C: 0 = none, 2 = flap A (FD56.4), 3 = flap B (FD56.7), 1 = both. When a flap switches on it
   starts the fade-in (FD4A.7, .9, .10), when one switches off the fade-out (FD4A.8, .11, .12), then
   runs ign_intake_flap_corr 0ba200. Called from ign_task_spark_eff 0dc494 */

void ign_intake_flap_corr_state(void)

{
  ushort uVar1;
  
  if (v_ign_flap_state == '\0') {
    if ((v_air_sens_flags & 0x80) == 0) {
      if ((v_air_sens_flags & 0x10) == 0) goto LAB_0ba1fa;
      v_ign_flap_state = '\x02';
    }
    else {
      v_ign_flap_state = '\x03';
    }
LAB_0ba1ee:
    v_diag_ign_flags = v_diag_ign_flags & 0xe6ff | 0x680;
  }
  else {
    if (v_ign_flap_state == '\x03') {
      if ((v_air_sens_flags & 0x80) != 0) {
        uVar1 = v_air_sens_flags & 0x10;
joined_r0x0ba1b8:
        if (uVar1 == 0) goto LAB_0ba1fa;
        v_ign_flap_state = '\x01';
        goto LAB_0ba1ee;
      }
LAB_0ba1b2:
      v_ign_flap_state = '\0';
    }
    else {
      if (v_ign_flap_state == '\x02') {
        if ((v_air_sens_flags & 0x10) != 0) {
          uVar1 = v_air_sens_flags & 0x80;
          goto joined_r0x0ba1b8;
        }
        goto LAB_0ba1b2;
      }
      if (v_ign_flap_state != '\x01') goto LAB_0ba1fa;
      if ((v_air_sens_flags & 0x10) == 0) {
        v_ign_flap_state = '\x03';
      }
      else {
        if ((v_air_sens_flags & 0x80) != 0) goto LAB_0ba1fa;
        v_ign_flap_state = '\x02';
      }
    }
    v_diag_ign_flags = v_diag_ign_flags & 0xf97f | 0x1900;
  }
LAB_0ba1fa:
  ign_intake_flap_corr();
  return;
}


/* ---- disassembly ----
0ba17e  movb RL1,0xc91c
0ba182  jmpr cc_EQ,0x0ba194
0ba184  cmpb RL1,#0x3
0ba186  jmpr cc_EQ,0x0ba1a4
0ba188  cmpb RL1,#0x2
0ba18a  jmpr cc_EQ,0x0ba1ae
0ba18c  cmpb RL1,#0x1
0ba18e  jmpr cc_EQ,0x0ba1c4
0ba190  jmpa cc_UC,0x0ba1fa
0ba194  LAB_0ba194: jb 0xfd56.0x7,0x0ba1e8
0ba198  jnb 0xfd56.0x4,0x0ba1fa
0ba19c  movb RL1,#0x2
0ba19e  movb 0xc91c,RL1
0ba1a2  jmpr cc_UC,0x0ba1ee
0ba1a4  LAB_0ba1a4: jnb 0xfd56.0x7,0x0ba1b2
0ba1a8  jnb 0xfd56.0x4,0x0ba1fa
0ba1ac  jmpr cc_UC,0x0ba1bc
0ba1ae  LAB_0ba1ae: jb 0xfd56.0x4,0x0ba1b8
0ba1b2  LAB_0ba1b2: movb 0xc91c,0xff1c
0ba1b6  jmpr cc_UC,0x0ba1da
0ba1b8  LAB_0ba1b8: jnb 0xfd56.0x7,0x0ba1fa
0ba1bc  LAB_0ba1bc: movb RL1,#0x1
0ba1be  movb 0xc91c,RL1
0ba1c2  jmpr cc_UC,0x0ba1ee
0ba1c4  LAB_0ba1c4: jb 0xfd56.0x4,0x0ba1d0
0ba1c8  movb RL1,#0x3
0ba1ca  movb 0xc91c,RL1
0ba1ce  jmpr cc_UC,0x0ba1da
0ba1d0  LAB_0ba1d0: jb 0xfd56.0x7,0x0ba1fa
0ba1d4  movb RL1,#0x2
0ba1d6  movb 0xc91c,RL1
0ba1da  LAB_0ba1da: bclr 0xfd4a.0x9
0ba1dc  bclr 0xfd4a.0xa
0ba1de  bset 0xfd4a.0xb
0ba1e0  bset 0xfd4a.0xc
0ba1e2  bclr 0xfd4a.0x7
0ba1e4  bset 0xfd4a.0x8
0ba1e6  jmpr cc_UC,0x0ba1fa
0ba1e8  LAB_0ba1e8: movb RL1,#0x3
0ba1ea  movb 0xc91c,RL1
0ba1ee  LAB_0ba1ee: bset 0xfd4a.0x9
0ba1f0  bset 0xfd4a.0xa
0ba1f2  bclr 0xfd4a.0xb
0ba1f4  bclr 0xfd4a.0xc
0ba1f6  bset 0xfd4a.0x7
0ba1f8  bclr 0xfd4a.0x8
0ba1fa  LAB_0ba1fa: calls 0x0ba200
0ba1fe  rets
*/

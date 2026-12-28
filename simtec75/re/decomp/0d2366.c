// ac_switch_on_reserve @ 0d2366  (136 bytes)

/* Torque held ready for the moment the compressor switches on, every 20 ms (from 0ce720). When all
   conditions are met (0xFD2A.3) and A/C is on (0xC741 = 1), for 100 passes = 2 s (cal 0x702D8):
   idle cal 0x7096A = 480 (15 Nm); full load (0xFDC2.10) cal 0x70968 = 0; else map 0x924D0 by rpm
   minus 0x8000. After that 0; the count 0xCBA3 restarts when the conditions drop. Another variant
   for cars whose A/C torque comes over CAN (0xFD74.12): cal 0x702D9, map 0x924D8 */

void ac_switch_on_reserve(void)

{
  short sVar1;
  
  if ((DAT_00fd74 & 0x1000) == 0) {
    if (((DAT_00fd2a & 8) != 0) && (v_ac_state == '\x01')) {
      if (c_ac_on_reserve_passes <= DAT_00cba3) {
        v_ac_reserve = 0;
        return;
      }
      DAT_00cba3 = DAT_00cba3 + 1;
      if ((v_eng_flags & 4) == 0) {
        if ((v_eng_flags2 & 0x400) == 0) {
          sVar1 = lib_map1d_u16_x8(0xa4d0,v_rpm32);
          v_ac_reserve = sVar1 + -0x8000;
          return;
        }
        v_ac_reserve = c_ac_on_reserve_wot;
        return;
      }
      v_ac_reserve = c_ac_on_reserve_idle;
      return;
    }
  }
  else if ((v_ac_flags & 1) != 0) {
    if (c_ac_on_reserve_passes_can <= DAT_00cba3) {
      v_ac_reserve = 0;
      return;
    }
    DAT_00cba3 = DAT_00cba3 + 1;
    sVar1 = lib_map1d_u16_x8(0xa4d8,v_rpm32);
    v_ac_reserve = sVar1 + -0x8000;
    return;
  }
  v_ac_reserve = 0;
  DAT_00cba3 = 0;
  return;
}


/* ---- disassembly ----
0d2366  jnb 0xfd74.0xc,0x0d2392
0d236a  jnb 0xfd9a.0x0,0x0d23e4
0d236e  movb RL1,0xcba3
0d2372  cmpb RL1,0x2d9
0d2376  jmpr cc_NC,0x0d23de
0d2378  subb 0xcba3,0xff1e
0d237c  mov r12,#0xa4d8
0d2380  movbz r13,0xcada
0d2384  calls 0x0a35ae
0d2388  sub r4,#0x8000
0d238c  mov 0xe5f4,r4
0d2390  rets
0d2392  LAB_0d2392: jnb 0xfd2a.0x3,0x0d23e4
0d2396  movb RL1,0xc741
0d239a  cmpb RL1,#0x1
0d239c  jmpr cc_NE,0x0d23e4
0d239e  movb RL2,0xcba3
0d23a2  cmpb RL2,0x2d8
0d23a6  jmpr cc_NC,0x0d23de
0d23a8  subb 0xcba3,0xff1e
0d23ac  jnb 0xfdbe.0x2,0x0d23ba
0d23b0  mov r12,0x96a
0d23b4  mov 0xe5f4,r12
0d23b8  rets
0d23ba  LAB_0d23ba: jnb 0xfdc2.0xa,0x0d23c8
0d23be  mov r12,0x968
0d23c2  mov 0xe5f4,r12
0d23c6  rets
0d23c8  LAB_0d23c8: mov r12,#0xa4d0
0d23cc  movbz r13,0xcada
0d23d0  calls 0x0a35ae
0d23d4  sub r4,#0x8000
0d23d8  mov 0xe5f4,r4
0d23dc  rets
0d23de  LAB_0d23de: mov 0xe5f4,0xff1c
0d23e2  rets
0d23e4  LAB_0d23e4: mov 0xe5f4,0xff1c
0d23e8  movb 0xcba3,0xff1c
0d23ec  rets
*/

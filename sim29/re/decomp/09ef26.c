// air_baro_eng_stop @ 09ef26  (30 bytes)

/* Engine-stop hook (0ddcb2): reloads baro timers 0xC8F2/0xF826 and clears flags 0xFD1C.1/.2 when
   model mode active (0xF2230==0) */

void air_baro_eng_stop(void)

{
  ushort uVar1;
  
  if (c_baro_sens_en == '\0') {
    v_air_baro_init_tmr = DAT_0f1e02;
    uVar1 = v_baro_hist_flags;
    v_baro_hist_flags = uVar1 & 0xfffb;
    DAT_00f826 = (ushort)DAT_0f1dff;
    uVar1 = v_baro_hist_flags;
    v_baro_hist_flags = uVar1 & 0xfffd;
  }
  return;
}


/* ---- disassembly ----
09ef26  movb RL4,0x2230
09ef2a  cmpb RL4,#0x0
09ef2c  jmpr cc_NE,0x09ef42
09ef2e  mov r4,0x1e02
09ef32  mov 0xc8f2,r4
09ef36  bclr 0xfd1c.0x2
09ef38  movbz r5,0x1dff
09ef3c  mov 0xf826,r5
09ef40  bclr 0xfd1c.0x1
09ef42  LAB_09ef42: rets
*/

// air_baro_boot_init @ 09eef6  (38 bytes)

/* Boot init (0dd90c): initializes baro update timers 0xC8F2=0xF1E02 & 100 ms timer 16
   0xF826=0xF1DFF, loads 0xC8EE/0xC8EA from NVM 0xC298 */

void air_baro_boot_init(void)

{
  undefined2 uVar1;
  
  if (c_baro_sens_en == '\0') {
    v_air_baro_init_tmr = DAT_0f1e02;
    DAT_00f826 = (ushort)DAT_0f1dff;
  }
  uVar1 = v_nvm_baro_pres;
  v_air_baro_raw = uVar1;
  v_air_baro_filt = uVar1;
  return;
}


/* ---- disassembly ----
09eef6  movb RL4,0x2230
09eefa  cmpb RL4,#0x0
09eefc  jmpr cc_NE,0x09ef0e
09eefe  mov r4,0x1e02
09ef02  mov 0xc8f2,r4
09ef06  movbz r5,0x1dff
09ef0a  mov 0xf826,r5
09ef0e  LAB_09ef0e: mov r4,0xc298
09ef12  mov 0xc8ee,r4
09ef16  mov 0xc8ea,r4
09ef1a  rets
*/

// drv_vmax_select @ 0b852e  (42 bytes)

/* Chooses the car's highest speed 0xC8B6: cal 0x70441 = 240 km/h, or when 0xFD48.8 is set the
   stored value 0xC8B7, raised to at least cal 0x70443 = 170. Runs after a write by the workshop
   tool (0b84a6, DID 0x26) and when the stored value is read (0b84d2). 0xC8B6 limits the cruise set
   speed (0b3ed4, 0b4602) and is also the working speed limiter of the engine: rpm limit in 0c885c
   when it is 253 or less (0c8886) */

void drv_vmax_select(void)

{
  if ((DAT_00fd48 & 0x100) == 0) {
    v_vmax_kmh = c_vmax_default;
    return;
  }
  if (v_vmax_nvm < c_vmax_min) {
    v_vmax_nvm = c_vmax_min;
  }
  v_vmax_kmh = v_vmax_nvm;
  return;
}


/* ---- disassembly ----
0b852e  jb 0xfd48.0x8,0x0b853c
0b8532  movb RL1,0x441
0b8536  movb 0xc8b6,RL1
0b853a  rets
0b853c  LAB_0b853c: movb RL1,0xc8b7
0b8540  cmpb RL1,0x443
0b8544  jmpr cc_NC,0x0b854e
0b8546  movb RL2,0x443
0b854a  movb 0xc8b7,RL2
0b854e  LAB_0b854e: movb RL1,0xc8b7
0b8552  movb 0xc8b6,RL1
0b8556  rets
*/
